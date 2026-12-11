/*
 * 解析 MCU 通过 SPI 发送的控制消息并更新 DSP 的音频处理状态。
 * Parses control messages received from the MCU over SPI and updates the DSP audio processing state.
 */

#include "app.h"
#include "audio_profile.h"
#ifdef AMPERO_FLEX_CHAIN
#include "flexible_runtime.h"
#ifdef AMPERO_NAM_BANK
#include "nam_bank_wire.h"
#endif
#endif
#include "lpspi1_dma_slave.h"

sys_param_struct _param;

algorithm_list_struct algorithm_list[ALGOR_TYPE_NUM];

msg_struct msg_list[MSG_MAX];
msg_struct *read_msg;

AT_NONCACHEABLE_SECTION_INIT(MIDI_data_struct MIDI_rec);
AT_NONCACHEABLE_SECTION_INIT(MIDI_data_struct MIDI_send);

static volatile uint32_t MIDI_write_pos;
static volatile uint32_t MIDI_read_pos;

int32_t IR_wav_data[1024];
int32_t Clone_Nam_data[2048];
uint32_t Clone_Tick = 0;
uint32_t Clone_tmp_id = 0;
uint32_t Clone_id = 0;
uint32_t IR_Tick = 0;
uint32_t IR_tmp_id = 0;
uint32_t IR_id = 0;

extern uint8_t looper_track;
extern uint16_t looper_next_state;
extern uint16_t looper_next_play_order;

void MIDI_parse(void);
void MIDI_write_msg(uint32_t addr, __IO uint8_t *data, uint16_t size);

void SPI_Tx_Isr(int sig)
{
    MIDI_send.done = 1;   
    MIDI_send.timeout = 0;
}

void SPI_Rx_Isr(int sig)
{
    MIDI_parse();    
}

void init_param(void)
{
    _param.work_state = WORK_STATE_MUTE;
    _param.tmp_work_state = WORK_STATE_MUTE;
    _param.algorithm_init_flag = 0;
    _param.output_gradual_step = GRADUAL_STEP_NORMAL;
    _param.looper_gradual_step = 0;
    _param.global_vol = 0;
    _param.algorithm_vol = 0;
    _param.pal_vol = 0;
    _param.drum_vol = 0;
    _param.looper_play_vol = 0;
    _param.looper_rec_vol = 0;
    _param.looper_pre_post = LOOPER_PRE;
    _param.looper_state = LOOPER_STATE_OFF;
    _param.looper_play_speed = 0;
    _param.looper_play_order = LOOPER_REVERSE_OFF;
    _param.looper_rec_time = 0;
    _param.looper_progress_time = 0;
    _param.cab_state = 0;
    _param.trail_state = 0;
    _param.tap_tempo = 0;
    _param.usb_audio_rec_select[0] = 1;
    _param.usb_audio_rec_select[1] = 1;
    _param.audio_process_time = 0;
    _param.drum_bpm = DRUM_BPM_MIN;
    _param.drum_looper_sync = SYNC_OFF;
    _param.input_gain_db = 20;
    float gain_db = (float)_param.input_gain_db - 20.0f;
    _param.input_gain_mul = powf(10.0f, (gain_db / 20.0f));
    _param.global_eq_state = 0;
    _param.firmware_versions[0] = FIRMWARE_VERSION;
}

__IO uint16_t tmp_check;

void MIDI_write_data(uint32_t addr, __IO uint8_t *rec_data, __IO uint8_t *send_data, uint8_t ack)
{
    uint16_t algor_type = 0;
    uint16_t algor = 0;
    uint16_t para_num = 0;
    uint16_t param_val = 0;
    uint16_t off_on = 0;
    uint16_t count = MIDI_HEAD_SIZE;
    uint16_t check = 0;
    uint8_t tmp_id = 0;
    uint8_t tmp_io = 0;
    uint16_t tmp_state = 0;
    uint16_t pin_state = 0;
    tmp_check = 0;

    switch(addr)
    {
#ifdef AMPERO_FLEX_CHAIN
        case FLEX_WIRE_CACHE_QUERY:
            send_data[count] = flex_dsp_cache_hit(rec_data + count);
            break;
        case FLEX_WIRE_USAGE:
            flex_dsp_usage(send_data + count);
            break;
#ifdef AMPERO_AUDIO_PROFILE
        case FLEX_WIRE_TRIP:
            _Static_assert(FLEX_TRIP_TIMING_PAYLOAD <= MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                           "Trip reply does not fit in SPI payload");
            audio_trip_reply(send_data + count);
            break;
        case FLEX_WIRE_LEARN_WINDOW:
            _Static_assert(FLEX_LEARN_WINDOW_PAYLOAD <= MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                           "Learn window reply does not fit in SPI payload");
            audio_learn_reply(send_data + count);
            break;
        case FLEX_WIRE_LEARN_PEAK:
            _Static_assert(FLEX_LEARN_PEAK_PAYLOAD <= MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE &&
                           FLEX_LEARN_PEAK_CAP < MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                           "Learn peak or capability does not fit in SPI payload");
            audio_learn_peak_reply(send_data + count);
            break;
        case FLEX_WIRE_LEARN_CAPTURE:
            _Static_assert(FLEX_LEARN_CAPTURE_PAYLOAD <= MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE &&
                           FLEX_LEARN_CAPTURE_CAP < MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                           "Learn Capture or capability does not fit in SPI payload");
            audio_learn_capture_reply(send_data + count);
            break;
#else
        /* Old clients get an explicit unavailable version, never stale data. */
        case FLEX_WIRE_TRIP:
        case FLEX_WIRE_LEARN_WINDOW:
        case FLEX_WIRE_LEARN_PEAK:
        case FLEX_WIRE_LEARN_CAPTURE:
#endif
        case FLEX_WIRE_LEARN_DETAIL:
            send_data[count] = 0;
            break;
        case FLEX_WIRE_LEARN_STATUS:
            flex_dsp_learn_status(send_data + count);
            break;
        case FLEX_WIRE_STATUS:
            flex_dsp_reply(send_data + count);
            break;
        case FLEX_WIRE_LIVE:
        case FLEX_WIRE_SLOT:
        case FLEX_WIRE_SLOT_EXT:
        case FLEX_WIRE_CACHE_USE:
        case FLEX_WIRE_IR:
#ifdef AMPERO_NAM_BANK
        case NAM_SPI_DATA:
#endif
        case FLEX_WIRE_COMMIT:
            send_data[count++] = ack;
            break;
#endif
        case ADDR_SET_WORK_STATE :
        case ADDR_SET_ALGOR_PARAM :
        case ADDR_SET_ALGOR :
        case ADDR_LOAD_IR_DATA :
        case ADDR_LOAD_CLONE_DATA:
        case ADDR_SET_PRESET_PARA :
        case ADDR_SET_PARA :
        case ADDR_SET_TAMTEMPO:
        case ADDR_SET_PAL_VOL :
        case ADDR_SET_PATCH_VOL :
        case ADDR_SET_GLOBAL_VOL :
        case ADDR_SET_DRUM_VOL:
        case ADDR_SET_BYPASS_TYPE:
        case ADDR_SET_TRAIL_OFFON:
        case ADDR_SET_LOOP_PLAY_VOL :
        case ADDR_SET_LOOP_REC_VOL :
        case ADDR_SET_LOOP_PRE_POST :
        case ADDR_SET_LOOP_STATE :
        case ADDR_SET_LOOP_PLAY_SPEED :
        case ADDR_SET_LOOP_PLAY_ORDER :
        case ADDR_LOOP_UNDO:
        case ADDR_LOOP_REDO:
        case ADDR_CLEAR_LOOP_DATA :
        case ADDR_SET_CAB_STATE :            
        case ADDR_CHECK_RUN:
        case ADDR_SET_USB_REC_SELECT:
        case ADDR_SET_INPUT_GAIN:
        case ADDR_SET_ALGOR_SEQUENCE:
        case ADDR_SET_CAB_ISOLATE:
        case ADDR_SET_DRUM_BPM:
        case ADDR_SET_DRUMLOOP_SYNC:
        case ADDR_SET_GLOBAL_EQ:
        case ADDR_SET_PAL_POSITION:
            send_data[count++] = ack;
            break;
        case ADDR_CHECK_DRUM_PIN:            
            tmp_state = (uint16_t)rec_data[count++] & 0x0000000f;
            tmp_state |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            tmp_state |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            tmp_state |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;

            if(pin_state != tmp_state)
            {
                ack = 0;
            }
            count = MIDI_HEAD_SIZE;
            send_data[count++] = 1;
            break;
        case ADDR_GET_WORK_STATE:            
            send_data[count++] = (uint8_t)(_param.work_state & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.work_state>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.work_state>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.work_state>> 12) & 0x0000000f);
            break;
        case ADDR_GET_ALGOR_PARAM :
            algor_type = (uint16_t)rec_data[count++] & 0x0000000f;
            algor_type |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            algor = (uint16_t)rec_data[count++] & 0x0000000f;
            algor |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            count = MIDI_HEAD_SIZE;
            if(algor == algorithm_list[algor_type].tmp_algor)
            {
                send_data[count++] = (uint8_t)algorithm_list[algor_type].tmp_off_on & 0x0000000f;
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 12) & 0x0000000f);
                for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
                {
                    send_data[count++] = (uint8_t)(algorithm_list[algor_type].tmp_param_val[i] & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[i]>> 4) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[i]>> 8) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[i]>> 12) & 0x0000000f);
                }
            }
            else
            {
                send_data[count++] = 0;
                send_data[count++] = 0;
                send_data[count++] = 0;
                send_data[count++] = 0;
                for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
                {
                    send_data[count++] = 0;
                    send_data[count++] = 0;
                    send_data[count++] = 0;
                    send_data[count++] = 0;
                }
            }
            break;
        case ADDR_GET_ALGOR :
            algor_type = (uint16_t)rec_data[count++] & 0x0000000f;
            algor_type |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            algor = (uint16_t)rec_data[count++] & 0x0000000f;
            algor |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            count = MIDI_HEAD_SIZE;
            if(algor == algorithm_list[algor_type].tmp_algor)
            {
                send_data[count++] = (uint8_t)algorithm_list[algor_type].tmp_off_on & 0x0000000f;
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_off_on >> 12) & 0x0000000f);
            }
            else
            {
                send_data[count++] = 0;
                send_data[count++] = 0;
                send_data[count++] = 0;
                send_data[count++] = 0;
            }
            break;
        case ADDR_READ_IR_DATA:
            tmp_id = rec_data[count++] & 0x0000000f;
            tmp_id |= (uint8_t)(rec_data[count++] << 4) & 0x000000f0;
            count = MIDI_HEAD_SIZE;
            send_data[count++] = tmp_id & 0x0000000f;
            send_data[count++] = (uint8_t)(tmp_id >> 4) & 0x0000000f;
            tmp_id -= 1;
            for(int i= 0 ; i < 8 ; i++)
            {
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] & 0x0000000f);
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 4) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 8) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 12) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 16) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 20) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 24) & 0x0000000f;
                send_data[count++] = (uint8_t)(IR_wav_data[(tmp_id)*8+i] >> 28) & 0x0000000f;
            }
            break;
        case ADDR_READ_CLONE_DATA:
            tmp_id = rec_data[count++] & 0x0000000f;
            tmp_id |= (uint8_t)(rec_data[count++] << 4) & 0x000000f0;
            count = MIDI_HEAD_SIZE;
            send_data[count++] = tmp_id & 0x0000000f;
            send_data[count++] = (uint8_t)(tmp_id >> 4) & 0x0000000f;
            tmp_id -= 1;
            for(int i= 0 ; i < 8 ; i++)
            {
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] & 0x0000000f);
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 4) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 8) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 12) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 16) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 20) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 24) & 0x0000000f;
                send_data[count++] = (uint8_t)(Clone_Nam_data[(tmp_id)*8+i] >> 28) & 0x0000000f;
            }
            break;
        case ADDR_GET_ALGOR_OFFON :
            for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
            {
                send_data[count++] = (uint8_t)(algorithm_list[i].tmp_off_on & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 12) & 0x0000000f);
            }
            break;
        case ADDR_GET_PRESET_PARA :
            tmp_id = rec_data[MIDI_HEAD_SIZE];
            if(tmp_id == 1)
            {
                send_data[count++] = (uint8_t)(_param.algorithm_vol & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.algorithm_vol >> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.algorithm_vol >> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.algorithm_vol >> 12) & 0x0000000f);
                send_data[count++] = (uint8_t)(_param.global_vol & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.global_vol>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.global_vol>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.global_vol>> 12) & 0x0000000f);
                send_data[count++] = (uint8_t)(_param.looper_state & 0x0000000f); 
                send_data[count++] = (uint8_t)((_param.looper_state>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_state>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_state>> 12) & 0x0000000f);
                send_data[count++] = (uint8_t)(_param.looper_pre_post & 0x0000000f);  
                send_data[count++] = (uint8_t)((_param.looper_pre_post>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_pre_post>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_pre_post>> 12) & 0x0000000f);
                send_data[count++] = (uint8_t)(_param.looper_play_speed & 0x0000000f);     
                send_data[count++] = (uint8_t)((_param.looper_play_speed>> 4) & 0x0000000f);  
                send_data[count++] = (uint8_t)((_param.looper_play_speed>> 8) & 0x0000000f);  
                send_data[count++] = (uint8_t)((_param.looper_play_speed>> 12) & 0x0000000f);  
                send_data[count++] = (uint8_t)(_param.looper_play_order & 0x0000000f);           
                send_data[count++] = (uint8_t)((_param.looper_play_order>> 4) & 0x0000000f);  
                send_data[count++] = (uint8_t)((_param.looper_play_order>> 8) & 0x0000000f); 
                send_data[count++] = (uint8_t)((_param.looper_play_order>> 12) & 0x0000000f); 
                send_data[count++] = (uint8_t)(_param.looper_rec_time & 0x0000000f);         
                send_data[count++] = (uint8_t)((_param.looper_rec_time>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_rec_time>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.looper_rec_time>> 12) & 0x0000000f);
            }
            else if(tmp_id == 2)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    send_data[count++] = (uint8_t)(algorithm_list[i].tmp_off_on & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 4) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 8) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_off_on >> 12) & 0x0000000f);
                }   
            }
            else if(tmp_id == 3)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    send_data[count++] = (uint8_t)(algorithm_list[i].tmp_algor & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_algor >> 4) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_algor >> 8) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_algor >> 12) & 0x0000000f);
                }
            }
            else if(tmp_id == 4)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    send_data[count++] = (uint8_t)(algorithm_list[i].tmp_process_sequence & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence >> 4) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence >> 8) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence >> 12) & 0x0000000f);
                }
            }
            else if(tmp_id >= 5)
            {
                tmp_id -= 5;
                for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
                {
                    send_data[count++] = (uint8_t)(algorithm_list[tmp_id].tmp_param_val[i] & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[tmp_id].tmp_param_val[i]>> 4) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[tmp_id].tmp_param_val[i]>> 8) & 0x0000000f);
                    send_data[count++] = (uint8_t)((algorithm_list[tmp_id].tmp_param_val[i]>> 12) & 0x0000000f);
                }
            }
            break;
        case ADDR_GET_PARA :
            algor_type = (uint16_t)rec_data[count++] & 0x0000000f;
            algor_type |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            algor = (uint16_t)rec_data[count++] & 0x0000000f;
            algor |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            para_num = (uint16_t)rec_data[count++] & 0x0000000f;
            para_num |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            para_num |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            para_num |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            count = MIDI_HEAD_SIZE;
            send_data[count++] = (uint8_t)(algorithm_list[algor_type].tmp_param_val[para_num] & 0xff);
            send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[para_num] >> 4) & 0xff);
            send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[para_num] >> 8) & 0xff);
            send_data[count++] = (uint8_t)((algorithm_list[algor_type].tmp_param_val[para_num] >> 12) & 0xff);
            break;
        case ADDR_GET_TAMTEMPO:   
            send_data[count++] = (uint8_t)(_param.tap_tempo & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 12) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 16) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 20) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 24) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tap_tempo>> 28) & 0x0000000f);
            break;
        case ADDR_GET_PAL_VOL :
            send_data[count++] = (uint8_t)(_param.pal_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.pal_vol >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.pal_vol >> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.pal_vol >> 12) & 0x0000000f);
            break;
        case ADDR_GET_PATCH_VOL :
            send_data[count++] = (uint8_t)(_param.algorithm_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.algorithm_vol >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.algorithm_vol >> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.algorithm_vol >> 12) & 0x0000000f);
            break;
        case ADDR_GET_GLOBAL_VOL :
            send_data[count++] = (uint8_t)(_param.global_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.global_vol>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.global_vol>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.global_vol>> 12) & 0x0000000f);
            break;
        case ADDR_GET_DRUM_VOL:
            send_data[count++] = (uint8_t)(_param.drum_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_vol>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_vol>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_vol>> 12) & 0x0000000f);
            break;
        case ADDR_GET_BYPASS_TYPE:
            break;
        case ADDR_GET_TRAIL_OFFON:            
            send_data[count++] = (uint8_t)(_param.trail_state & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.trail_state>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.trail_state>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.trail_state>> 12) & 0x0000000f);
            break;
        case ADDR_GET_EXT_PARA:            
            algor_type = (uint16_t)rec_data[count++] & 0x0000000f;
            algor_type |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            algor = (uint16_t)rec_data[count++] & 0x0000000f;
            algor |= ((uint16_t)rec_data[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)rec_data[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)rec_data[count++] << 12) & 0x0000f000;
            count = MIDI_HEAD_SIZE;
            for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
            {
                send_data[count++] = (uint8_t)(algorithm_list[algor_type].ext_param_val[i] & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].ext_param_val[i] >> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].ext_param_val[i] >> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[algor_type].ext_param_val[i] >> 12) & 0x0000000f);
            }
            break;
        case ADDR_GET_USB_REC_SELECT:
            send_data[count++] = (uint8_t)(_param.usb_audio_rec_select[0] & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[0] >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[0] >> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[0] >> 12) & 0x0000000f);
            send_data[count++] = (uint8_t)(_param.usb_audio_rec_select[1] & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[1] >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[1] >> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.usb_audio_rec_select[1] >> 12) & 0x0000000f);
            break;
        case ADDR_GET_AUDIO_PROCESS_TIME: {
            uint8_t meter[3];
            audio_meter_read(meter);
            send_data[count++] = (uint8_t)(_param.audio_process_time & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 12) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 16) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 20) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 24) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.audio_process_time>> 28) & 0x0000000f);
            send_data[count++] = (uint8_t)(meter[0] & 0x0000000f);
            send_data[count++] = (uint8_t)((meter[0] >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)(meter[1] & 0x0000000f);
            send_data[count++] = (uint8_t)((meter[1] >> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)(meter[2] & 0x0000000f);
            send_data[count++] = (uint8_t)((meter[2] >> 4) & 0x0000000f);
            break;
        }
        case ADDR_GET_INPUT_GAIN:
            send_data[count++] = (uint8_t)(_param.input_gain_db & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.input_gain_db>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.input_gain_db>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.input_gain_db>> 12) & 0x0000000f);
            break;
        case ADDR_GET_ALGOR_SEQUENCE:
            for(int i = 0 ; i < ALGOR_MODULE_NUM ; i++)
            {                
                send_data[count++] = (uint8_t)(algorithm_list[i].tmp_process_sequence & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((algorithm_list[i].tmp_process_sequence>> 12) & 0x0000000f);
            }
            break;
        case ADDR_GET_CAB_ISOLATE:
            send_data[count++] = (uint8_t)(_param.cab_isolate & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_isolate>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_isolate>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_isolate>> 12) & 0x0000000f);
            break;
        case ADDR_GET_GLOBAL_EQ:
            send_data[count++] = (uint8_t)(_param.tmp_global_eq_state & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tmp_global_eq_state>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tmp_global_eq_state>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.tmp_global_eq_state>> 12) & 0x0000000f);
            for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
            {
                send_data[count++] = (uint8_t)(_param.tmp_global_eq_param[i] & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.tmp_global_eq_param[i]>> 4) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.tmp_global_eq_param[i]>> 8) & 0x0000000f);
                send_data[count++] = (uint8_t)((_param.tmp_global_eq_param[i]>> 12) & 0x0000000f);
            }
            break;
        case ADDR_GET_LOOP_PLAY_VOL :
            send_data[count++] = (uint8_t)(_param.looper_play_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_vol>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_vol>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_vol>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_REC_VOL :
            send_data[count++] = (uint8_t)(_param.looper_rec_vol & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_vol>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_vol>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_vol>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_PRE_POST :
            send_data[count++] = (uint8_t)(_param.looper_pre_post & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_pre_post>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_pre_post>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_pre_post>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_STATE :
            send_data[count++] = (uint8_t)(_param.looper_state & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_state>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_state>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_state>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_PLAY_SPEED :
            send_data[count++] = (uint8_t)(_param.looper_play_speed & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_speed>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_speed>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_speed>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_PLAY_ORDER :
            send_data[count++] = (uint8_t)(_param.looper_play_order & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_order>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_order>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_play_order>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_REC_TIME:
            send_data[count++] = (uint8_t)(_param.looper_rec_time & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_time>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_time>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_rec_time>> 12) & 0x0000000f);
            break;
        case ADDR_GET_LOOP_PLAY_PROGRESS :
            send_data[count++] = (uint8_t)(_param.looper_progress_time & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_progress_time>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_progress_time>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.looper_progress_time>> 12) & 0x0000000f);
            break;
        case ADDR_GET_DRUMLOOP_SYNC :
            send_data[count++] = (uint8_t)(_param.drum_looper_sync & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_looper_sync>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_looper_sync>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.drum_looper_sync>> 12) & 0x0000000f);
            break;
        case ADDR_GET_CAB_STATE :
            send_data[count++] = (uint8_t)(_param.cab_state & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_state>> 4) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_state>> 8) & 0x0000000f);
            send_data[count++] = (uint8_t)((_param.cab_state>> 12) & 0x0000000f);
            break;
        case ADDR_GET_VERSIONS :
            for(int i = 0 ; i < 32 ; i++)
            {
                send_data[count++] = i & 0x0000000f;
                send_data[count++] = (uint8_t)(i >> 4) & 0x0000000f;
            }
            break;
        default:
            break;
    }

    send_data[0] = 0xF0;
    send_data[1] = 0x21;
    send_data[2] = 0x25;
    send_data[3] = 0x00;
    send_data[4] = 0x4D;
    send_data[5] = 0x50;
    send_data[6] = 0x2D;
    send_data[7] = 0x64;
    send_data[8] = MIDI_REQUEST_DATA;
    send_data[9] = (uint8_t)addr & 0x000000ff; 
    send_data[10] = (uint8_t)(addr >> 8) & 0x000000ff; 
    send_data[11] = (uint8_t)(addr >> 16) & 0x000000ff; 
    send_data[12] = (uint8_t)(addr >> 24) & 0x000000ff;
    send_data[13] = (uint8_t)((MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) & 0x0000000f); 
    send_data[14] = (uint8_t)(((MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 4) & 0x0000000f);
    send_data[15] = (uint8_t)(((MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 8) & 0x0000000f);
    send_data[16] = (uint8_t)(((MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 12) & 0x0000000f);

    for(int i = 0 ; i < (MIDI_BUFF_MAX - MIDI_TAIL_SIZE) ; i++)
    {
        tmp_check = (tmp_check + (uint16_t)send_data[i]) & 0x0000ffff;
    }
    send_data[MIDI_BUFF_MAX - 5] = (uint8_t)(tmp_check & 0x0000000f);
    send_data[MIDI_BUFF_MAX - 4] = (uint8_t)(tmp_check >> 4) & 0x0000000f;
    send_data[MIDI_BUFF_MAX - 3] = (uint8_t)(tmp_check >> 8) & 0x0000000f;
    send_data[MIDI_BUFF_MAX - 2] = (uint8_t)(tmp_check >> 12) & 0x0000000f;
    send_data[MIDI_BUFF_MAX - 1] = 0xF7;

    MIDI_send.counter = MIDI_BUFF_MAX;
}

void MIDI_write_msg(uint32_t addr, __IO uint8_t *data, uint16_t size)
{
	DisableIRQ(TMR2_IRQn);
    WriteMsg(addr, data, size);  
	EnableIRQ(TMR2_IRQn);
}

void MIDI_parse(void)
{
    uint8_t cmd = 0;
    uint32_t addr = 0;
    uint16_t size = 0;
    uint16_t check = 0;
    uint16_t check_tmp = 0;
	uint8_t ret = 0;

	if(SlaveReceiveData((uint8_t *)MIDI_rec.buff, MIDI_BUFF_MAX))
    {
        return;
    }

    if(MIDI_rec.buff[0] != 0xF0)
    {
        goto _FAIL;
    }
    if(MIDI_rec.buff[1] != 0x21 || MIDI_rec.buff[2] != 0x25)
    {
        goto _FAIL;
    }
    if(MIDI_rec.buff[3] != 0x00)
    {
        goto _FAIL;
    }
    if(MIDI_rec.buff[4] != 0x4D || MIDI_rec.buff[5] != 0x50 || MIDI_rec.buff[6] != 0x2D || MIDI_rec.buff[7] != 0x64)
    {
        goto _FAIL;        
    }

    cmd = MIDI_rec.buff[8];

    addr =  (uint32_t)MIDI_rec.buff[9] & 0x000000ff;
    addr |=  ((uint32_t)MIDI_rec.buff[10] << 8) & 0x0000ff00;
    addr |=  ((uint32_t)MIDI_rec.buff[11] << 16) & 0x00ff0000;
    addr |=  ((uint32_t)MIDI_rec.buff[12] << 24) & 0xff000000;

    size = (uint16_t)MIDI_rec.buff[13] & 0x0000000f;   
    size |= ((uint16_t)MIDI_rec.buff[14] << 4) & 0x000000f0;   
    size |= ((uint16_t)MIDI_rec.buff[15] << 8) & 0x00000f00;   
    size |= ((uint16_t)MIDI_rec.buff[16] << 12) & 0x0000f000;   

    if (size > MIDI_BUFF_MAX - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE)
        goto _FAIL;
#ifdef AMPERO_FLEX_CHAIN
    if (addr == FLEX_WIRE_CACHE_QUERY && size < FLEX_CACHE_PAYLOAD)
        goto _FAIL;
#endif

    for(int i = 0 ; i < (MIDI_PACK_SIZE(size) - MIDI_TAIL_SIZE) ; i++)
    {
        check = (check + (uint16_t)MIDI_rec.buff[i]) & 0x0000ffff;
    }
    check_tmp = (uint16_t)MIDI_rec.buff[MIDI_PACK_SIZE(size) - 5] & 0x0000000f;
    check_tmp |= (uint16_t)(MIDI_rec.buff[MIDI_PACK_SIZE(size) - 4] << 4) & 0x000000f0;
    check_tmp |= (uint16_t)(MIDI_rec.buff[MIDI_PACK_SIZE(size) - 3] << 8) & 0x00000f00;
    check_tmp |= (uint16_t)(MIDI_rec.buff[MIDI_PACK_SIZE(size) - 2] << 12) & 0x0000f000;
    if(check_tmp != check)
    {
        goto _FAIL;
    }

    if(MIDI_rec.buff[MIDI_PACK_SIZE(size) - 1] != 0xF7)
    {
        goto _FAIL;
    }

    MIDI_rec.counter = 0;  
    MIDI_rec.timeout = 0;  

    memset((void*)MIDI_send.buff, 0, MIDI_BUFF_MAX);
    uint8_t ack = 1;
#ifdef AMPERO_FLEX_CHAIN
    if (addr == FLEX_WIRE_LIVE || addr == FLEX_WIRE_SLOT || addr == FLEX_WIRE_SLOT_EXT || addr == FLEX_WIRE_IR || addr == FLEX_WIRE_CACHE_USE || addr == FLEX_WIRE_COMMIT
#ifdef AMPERO_NAM_BANK
        || addr == NAM_SPI_DATA
#endif
    ) {
        uint32_t next = MIDI_write_pos + 1;
        if (next == MSG_MAX)
            next = 0;
        ack = (next != MIDI_read_pos);
    }
#endif
    MIDI_write_data(addr, MIDI_rec.buff, MIDI_send.buff, ack);

    MIDI_send.timeout= 500*100;

    ret = SlaveSendData((uint8_t *)MIDI_send.buff, MIDI_BUFF_MAX);
	if(ret == 1)
	{
		goto _FAIL;
	}

#ifdef AMPERO_FLEX_CHAIN
    if (addr != FLEX_WIRE_STATUS && addr != FLEX_WIRE_USAGE && addr != FLEX_WIRE_TRIP && addr != FLEX_WIRE_LEARN_WINDOW && addr != FLEX_WIRE_LEARN_PEAK && addr != FLEX_WIRE_LEARN_CAPTURE && addr != FLEX_WIRE_LEARN_DETAIL && addr != FLEX_WIRE_LEARN_STATUS && addr != FLEX_WIRE_CACHE_QUERY && ack)
#endif
        MIDI_write_msg(addr, &MIDI_rec.buff[MIDI_HEAD_SIZE], size); 
    return;

_FAIL:
    H_Delay(10);
    MP100LpspiSlaveReset();
    MIDI_rec.counter = 0;
    MIDI_rec.timeout = 2*100;
}

static int Process1(msg_struct *msg)
{
    uint16_t algor_type = 0;
    uint16_t algor = 0;
    uint16_t para_num = 0;
    uint16_t param_val = 0;
    uint16_t off_on = 0;
    uint16_t count = 0;
    uint8_t tmp_id = 0;
    float gain_db = 0.0f;

    switch(msg->addr)
    {
#ifdef AMPERO_FLEX_CHAIN
        case FLEX_WIRE_LIVE:
        case FLEX_WIRE_SLOT:
        case FLEX_WIRE_SLOT_EXT:
        case FLEX_WIRE_CACHE_USE:
        case FLEX_WIRE_IR:
#ifdef AMPERO_NAM_BANK
        case NAM_SPI_DATA:
#endif
        case FLEX_WIRE_COMMIT:
            flex_dsp_message(msg->addr, msg->msg_buff, msg->size);
            break;
#endif
        case ADDR_SET_WORK_STATE :
            _param.tmp_work_state = msg->msg_buff[count++];

            _param.algorithm_init_flag = 1;

            gradual_check();

            break;

        case ADDR_SET_ALGOR_PARAM :
            algor_type = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;

            algor = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            algorithm_list[algor_type].tmp_algor = algor;

            off_on = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            algorithm_list[algor_type].tmp_off_on = off_on;

            for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
            {
                algorithm_list[algor_type].tmp_param_val[i] = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                algorithm_list[algor_type].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 4) & 0x000000f0;
                algorithm_list[algor_type].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 8) & 0x00000f00;
                algorithm_list[algor_type].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 12) & 0x0000f000;
            }

            _param.algorithm_init_flag = 1;

            gradual_check();
            break;

        case ADDR_SET_ALGOR :
            algor_type = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;

            algor = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            algorithm_list[algor_type].tmp_algor = algor;

            off_on = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            off_on |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            algorithm_list[algor_type].tmp_off_on = off_on;

            _param.algorithm_init_flag = 1;

            gradual_check();
            break;

        case ADDR_LOAD_IR_DATA :
            tmp_id = msg->msg_buff[count++] & 0x0000000f;
            tmp_id |= (msg->msg_buff[count++] << 4) & 0x000000f0;
            IR_tmp_id = tmp_id;
            if(tmp_id == 128)
            {
                if(_param.work_state != WORK_STATE_ALG_RUNING)
                {
                    preset_cmd_flag = 0;
                }
            }

            tmp_id -= 1;
            IR_id ++ ;
            for(int i = 0 ; i < 8 ; i++)
            {
                IR_wav_data[tmp_id*8+i] = (uint32_t)msg->msg_buff[count++]  & 0x0000000f;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 4)   & 0x000000f0;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 8)   & 0x00000f00;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 12)  & 0x0000f000;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 16)  & 0x000f0000;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 20)  & 0x00f00000;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 24)  & 0x0f000000;
                IR_wav_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 28)  & 0xf0000000;
                IR_Tick++;
            }
            break;

        case ADDR_LOAD_CLONE_DATA :
            tmp_id = msg->msg_buff[count++] & 0x0000000f;
            tmp_id |= (msg->msg_buff[count++] << 4) & 0x000000f0;
            uint16_t actual_id = (tmp_id == 0) ? 256 : (tmp_id - 1); 
            Clone_tmp_id = actual_id;
            if(actual_id == 256)
            {
                if(_param.work_state != WORK_STATE_ALG_RUNING)
                {
                    preset_cmd_flag = 0;
                }
            }

            tmp_id -= 1;
            Clone_id ++ ;
            for(int i = 0 ; i < 8 ; i++)
            {
                Clone_Nam_data[tmp_id*8+i] = (uint32_t)msg->msg_buff[count++]  & 0x0000000f;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 4)   & 0x000000f0;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 8)   & 0x00000f00;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 12)  & 0x0000f000;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 16)  & 0x000f0000;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 20)  & 0x00f00000;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 24)  & 0x0f000000;
                Clone_Nam_data[tmp_id*8+i] |= ((uint32_t)msg->msg_buff[count++] << 28)  & 0xf0000000;
                Clone_Tick++;
            }
            break;
        case ADDR_SET_PRESET_PARA :
            tmp_id = msg->msg_buff[count++];
            if(tmp_id == 1)
            {
                _param.tmp_algorithm_vol = 0; 
                _param.tmp_algorithm_vol |= (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                _param.tmp_algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0; 
                _param.tmp_algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
                _param.tmp_algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
                _param.tmp_pal_vol = 0;
                _param.tmp_pal_vol |= (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                _param.tmp_pal_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;  
                _param.tmp_pal_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
                _param.tmp_pal_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            }
            else if(tmp_id == 2)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    algorithm_list[i].tmp_off_on = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                    algorithm_list[i].tmp_off_on |= (uint16_t)(msg->msg_buff[count++] << 4) & 0x000000f0;
                    algorithm_list[i].tmp_off_on |= (uint16_t)(msg->msg_buff[count++] << 8) & 0x00000f00;
                    algorithm_list[i].tmp_off_on |= (uint16_t)(msg->msg_buff[count++] << 12) & 0x0000f000;
                }
            }
            else if(tmp_id == 3)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    algorithm_list[i].tmp_algor = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                    algorithm_list[i].tmp_algor |= (uint16_t)(msg->msg_buff[count++] << 4) & 0x000000f0;
                    algorithm_list[i].tmp_algor |= (uint16_t)(msg->msg_buff[count++] << 8) & 0x00000f00;
                    algorithm_list[i].tmp_algor |= (uint16_t)(msg->msg_buff[count++] << 12) & 0x0000f000;
                }
            }
            else if(tmp_id == 4)
            {
                for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
                {
                    algorithm_list[i].tmp_process_sequence = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                    algorithm_list[i].tmp_process_sequence |= (uint16_t)(msg->msg_buff[count++] << 4) & 0x000000f0;
                    algorithm_list[i].tmp_process_sequence |= (uint16_t)(msg->msg_buff[count++] << 8) & 0x00000f00;
                    algorithm_list[i].tmp_process_sequence |= (uint16_t)(msg->msg_buff[count++] << 12) & 0x0000f000;
                }
            }
            else if(tmp_id >= 5)
            {
                tmp_id -= 5;
                for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
                {
                    algorithm_list[tmp_id].tmp_param_val[i] = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
                    algorithm_list[tmp_id].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 4) & 0x000000f0;
                    algorithm_list[tmp_id].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 8) & 0x00000f00;
                    algorithm_list[tmp_id].tmp_param_val[i] |= (uint16_t)(msg->msg_buff[count++] << 12) & 0x0000f000;
                }
                if(tmp_id == 8)
                {
                    _param.algorithm_init_flag = 1;

                    gradual_check();

                    preset_cmd_flag = 1;
                }
            }

            break;

        case ADDR_SET_PARA :            
            algor_type = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor_type |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            algor = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            algor |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            algor |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            algor |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            para_num = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            para_num |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            para_num |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            para_num |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            param_val = (uint16_t)msg->msg_buff[count++] & 0x0000000f;      
            param_val |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            param_val |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            param_val |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;      

            algorithm_list[algor_type].tmp_param_val[para_num] = param_val;

            if(algor_type == ALG_CAB && para_num == 0)
            {                
                _param.algorithm_init_flag = 1;

                gradual_check();
            }
            else
            {                
                algorithm_list[algor_type].param_val[para_num] = param_val;
            }
            break;
        case ADDR_SET_TAMTEMPO:
            _param.tap_tempo = (uint32_t)msg->msg_buff[count++]  & 0x0000000f;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 4)  & 0x000000f0;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 8)  & 0x00000f00;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 12)  & 0x0000f000;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 16)  & 0x000f0000;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 20)  & 0x00f00000;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 24)  & 0x0f000000;
            _param.tap_tempo |= ((uint32_t)msg->msg_buff[count++] << 28)  & 0xf0000000;
            break;            

        case ADDR_SET_PAL_VOL :
            _param.pal_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            _param.pal_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.pal_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.pal_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            _param.tmp_pal_vol = _param.pal_vol;

            break;

        case ADDR_SET_PATCH_VOL :
            _param.algorithm_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;
            _param.algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.algorithm_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            _param.tmp_algorithm_vol = _param.algorithm_vol;
            break;

        case ADDR_SET_GLOBAL_VOL :
            _param.global_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;        
            _param.global_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;    
            _param.global_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;    
            _param.global_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000; 

            break;
        case ADDR_SET_DRUM_VOL:
            _param.drum_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;     
            _param.drum_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.drum_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.drum_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;

            break;
        case ADDR_SET_BYPASS_TYPE:
            break;
        case ADDR_SET_TRAIL_OFFON:
            _param.trail_state = (uint16_t)msg->msg_buff[count++] & 0x0000000f;  
            _param.trail_state |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.trail_state |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.trail_state |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            break;
        case ADDR_SET_USB_REC_SELECT:
            _param.usb_audio_rec_select[0] = (uint16_t)msg->msg_buff[count++] & 0x0000000f;  
            _param.usb_audio_rec_select[0] |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.usb_audio_rec_select[0] |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.usb_audio_rec_select[0] |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            _param.usb_audio_rec_select[1] = (uint16_t)msg->msg_buff[count++] & 0x0000000f;  
            _param.usb_audio_rec_select[1] |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.usb_audio_rec_select[1] |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.usb_audio_rec_select[1] |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            break;
        case ADDR_SET_INPUT_GAIN:
            _param.input_gain_db = (uint16_t)msg->msg_buff[count++] & 0x0000000f;  
            _param.input_gain_db |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.input_gain_db |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.input_gain_db |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;

            gain_db = (float)_param.input_gain_db - 20.0f;
            _param.input_gain_mul = powf(10.0f, (gain_db / 20.0f));
            break;

        case ADDR_SET_ALGOR_SEQUENCE:
            for(int i = 0 ; i < ALGOR_MODULE_NUM ; i++)
            {
                algorithm_list[i].tmp_process_sequence = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
                algorithm_list[i].tmp_process_sequence |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
                algorithm_list[i].tmp_process_sequence |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
                algorithm_list[i].tmp_process_sequence |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;  
            }

            _param.algorithm_init_flag = 1;
            gradual_check();
            break;

        case ADDR_SET_CAB_ISOLATE:
            _param.cab_isolate = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
            _param.cab_isolate |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.cab_isolate |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            _param.cab_isolate |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;  
            break;

        case ADDR_SET_DRUM_BPM:
            _param.drum_bpm = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
            _param.drum_bpm |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.drum_bpm |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            _param.drum_bpm |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;  
            break;
        case ADDR_SET_GLOBAL_EQ:            
            _param.tmp_global_eq_state = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
            _param.tmp_global_eq_state |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.tmp_global_eq_state |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            _param.tmp_global_eq_state |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000; 
            for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
            {
                _param.tmp_global_eq_param[i] = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
                _param.tmp_global_eq_param[i] |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
                _param.tmp_global_eq_param[i] |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
                _param.tmp_global_eq_param[i] |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000; 
            }             
            if(_param.tmp_global_eq_state != _param.global_eq_state)
            {
                _param.algorithm_init_flag = 1;
                gradual_check();
            }
            else
            {
                for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
                {
                    _param.global_eq_param[i] = _param.tmp_global_eq_param[i];         
                }   
            }
            break;

        case ADDR_SET_PAL_POSITION:
            _param.pal_position = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
            _param.pal_position |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.pal_position |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            _param.pal_position |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;    
            break;
        case ADDR_SET_LOOP_PLAY_VOL :
            _param.looper_play_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;         
            _param.looper_play_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.looper_play_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            _param.looper_play_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;  

            break;
        case ADDR_SET_LOOP_REC_VOL :
            _param.looper_rec_vol = (uint16_t)msg->msg_buff[count++] & 0x0000000f;     
            _param.looper_rec_vol |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;  
            _param.looper_rec_vol |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;  
            _param.looper_rec_vol |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000; 

            break;

        case ADDR_SET_LOOP_PRE_POST :            
            looper_next_pre_post = (uint16_t)msg->msg_buff[count++] & 0x0000000f;   
            looper_next_pre_post |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            looper_next_pre_post |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;  
            looper_next_pre_post |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            break;

        case ADDR_SET_LOOP_STATE :
            looper_next_state = (uint16_t)msg->msg_buff[count++] & 0x0000000f;     
            looper_next_state |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            looper_next_state |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            looper_next_state |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;

            if(looper_next_state == _param.looper_state)
            {
                break;
            }

            _param.looper_gradual_step = 1;
            _param.looper_out_gradual_step = 1;

            if(_param.looper_pre_post == LOOPER_PRE)
            {
                looper_track = MONO_OUT; 
            }
            else
            {
                looper_track = STEREO_OUT; 
            }
            break;

        case ADDR_SET_LOOP_PLAY_SPEED :
            _param.looper_play_speed = (uint16_t)msg->msg_buff[count++] & 0x0000000f;        
            _param.looper_play_speed |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.looper_play_speed |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;  
            _param.looper_play_speed |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;      
            break;

        case ADDR_SET_LOOP_PLAY_ORDER :
            looper_next_play_order = (uint16_t)msg->msg_buff[count++] & 0x0000000f;  
            looper_next_play_order |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;    
            looper_next_play_order |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;   
            looper_next_play_order |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;  

            if(looper_next_play_order == _param.looper_play_order)
            {
                break;
            }

            if(looper_next_state == LOOPER_STATE_OFF ||looper_next_state == LOOPER_STATE_STOP ||
               looper_next_state == LOOPER_STATE_CLEAR)
            {
                 _param.looper_play_order = looper_next_play_order;          
            }
            else
            {   
                _param.looper_gradual_step = 1;
                _param.looper_out_gradual_step = 1;       
            }
            break;

        case ADDR_SET_DRUMLOOP_SYNC :
            _param.drum_looper_sync = (uint16_t)msg->msg_buff[count++] & 0x0000000f;        
            _param.drum_looper_sync |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;   
            _param.drum_looper_sync |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;  
            _param.drum_looper_sync |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;      
            break;

        case ADDR_LOOP_UNDO:
            break;
        case ADDR_LOOP_REDO:
            break;
        case ADDR_CLEAR_LOOP_DATA :
            break;

        case ADDR_SET_CAB_STATE :
            _param.cab_state = (uint16_t)msg->msg_buff[count++] & 0x0000000f; 
            _param.cab_state |= ((uint16_t)msg->msg_buff[count++] << 4) & 0x000000f0;
            _param.cab_state |= ((uint16_t)msg->msg_buff[count++] << 8) & 0x00000f00;
            _param.cab_state |= ((uint16_t)msg->msg_buff[count++] << 12) & 0x0000f000;
            break;

        default:
            break;
    }
    return 1;
}

void msg_process_task(void)
{
    while((read_msg = ReadMsg())  != 0)
    {
        Process1(read_msg);
    }
}

void init_msg(void)
{
    MIDI_write_pos = MIDI_read_pos = 0;
}

void WriteMsg(uint32_t addr, __IO uint8_t *data, uint16_t size)
{
    uint32_t next = MIDI_write_pos + 1;
    if (next == MSG_MAX)
        next = 0;
    if (size > MSGBUFF_SIZE || next == MIDI_read_pos)
        return;
    int i;
    msg_list[MIDI_write_pos].addr = addr;
    for(i = 0 ; i < size ; i++)
    {
         msg_list[MIDI_write_pos].msg_buff[i] = data[i];
    }
    msg_list[MIDI_write_pos].size = size;

    __DMB();
    MIDI_write_pos = next;
}

msg_struct* ReadMsg(void)
{
    msg_struct *msg = NULL;

    if(MIDI_write_pos!=MIDI_read_pos)
    {
        msg = &msg_list[MIDI_read_pos];
        MIDI_read_pos++;

        if(MIDI_read_pos>=MSG_MAX)

        {
            MIDI_read_pos=0;
        }
    }

    return msg;
}

void ClearMsg(void)
{
    MIDI_write_pos=0;
    MIDI_read_pos=0;
}
