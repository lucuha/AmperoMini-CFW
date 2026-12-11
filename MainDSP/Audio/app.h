/*
 * 定义 DSP 音频应用的运行参数、缓冲区接口和任务入口。
 * Defines runtime parameters, buffer interfaces and task entry points for the DSP audio application.
 */

 #ifndef _APP_H_
#define _APP_H_

#include "audio_pre_post_processing.h"
#include "algorithm_struct.h"
#include "config.h"
#include <string.h>
#include "MemoryAllocationFunDeclar.h"

#include "fsl_gpio.h"
#include "fsl_iomuxc.h"

#define MP80_GAIN 0

#define DRUM_SYNC_PIN_MODE  IOMUXC_GPIO_SD_B0_05_GPIO3_IO17
#define DRUM_SYNC_PORT      GPIO3
#define DRUM_SYNC_PIN       17

#define AUDIO_FRAME_LEN (64*2)  

#define AUDIO_HALF_FRAME_LEN (AUDIO_FRAME_LEN/2)
#define LOOPER_MAX_RECORD_SAMPLES (AUDIO_FRAME_LEN * 689 * 50)
#define LOOPER_MAX_RECORD_BYTES (LOOPER_MAX_RECORD_SAMPLES * 4u)  

#define D255 0.003921568627451f

#define FIRMWARE_VERSION 0x01

#define MONO_IN     	0
#define STEREO_IN		1
#define MONO_OUT		0
#define STEREO_OUT		2

#define RCPUNIT     (3.2840720e-7f)
#define UNIT		(3045000.f)

#define ONE_FRAME_TIME 0.001451f
#define ONE_POINT_TIME 2.267574e-5f

#define MSGBUFF_SIZE 96
#define MSG_MAX      100

#define MIDI_BUFF_MAX  96
#define MIDI_HEAD_SIZE (17U)
#define MIDI_TAIL_SIZE (5U)
#define MIDI_PACK_SIZE(n) (MIDI_HEAD_SIZE + (n) + MIDI_TAIL_SIZE)

#define ALGOR_TYPE_NUM	12
#define ALGOR_PARA_NUM	15

#define INTERRUPT_REG interrupt

#define LOOPER_PRE  1
#define LOOPER_POST 0

#define LOOPER_REVERSE_OFF 0
#define LOOPER_REVERSE_ON  1

#define LOOPER_NORMAL_SPEED 0
#define LOOPER_HALF_SPEED   1

#define MIDI_REQUEST_DATA 0x11
#define MIDI_SEND_DATA    0x12
#define MIDI_ACK          0x13

#define DRUM_BPM_MAX 250
#define DRUM_BPM_MIN 40

#define SYNC_OFF  0
#define SYNC_ON   1

typedef struct _TASK_COMPONENTS
{
    uint32_t Run;
    uint32_t Timer;
    uint32_t ItvTime;
    void (*TaskHook)(void);
} TASK_COMPONENTS;

typedef enum _TASK_LIST  
{  
    TAST_DISP_CLOCK,
    TAST_KEY_SAN,
    TASK_DISP_WS,

    TASKS_MAX
} TASK_LIST;  

typedef enum _ALGORITHM_LIST_ORDER
{
    ALG_FX1 = 0,
    ALG_FX2,
    ALG_AMP,
    ALG_NR,
    ALG_CAB,
    ALG_EQ,
    ALG_FX3,
    ALG_DLY,
    ALG_RVB,

    ALGOR_MODULE_NUM
}ALGORITHM_LIST_ORDER;

typedef enum _LOOPER_STATE
{    
    LOOPER_STATE_OFF,
    LOOPER_STATE_REC,
    LOOPER_STATE_PLAY,
    LOOPER_STATE_SUP,
    LOOPER_STATE_STOP,
    LOOPER_STATE_CLEAR
}LOOPER_STATE;

typedef enum _SPI_CMD_ADDR
{
    ADDR_SET_WORK_STATE = 0x30010001,
    ADDR_GET_WORK_STATE,
    ADDR_SET_ALGOR,
    ADDR_GET_ALGOR,
    ADDR_LOAD_IR_DATA,
    ADDR_READ_IR_DATA,
    ADDR_LOAD_CLONE_DATA,
    ADDR_READ_CLONE_DATA,
    ADDR_GET_ALGOR_OFFON,
    ADDR_SET_PRESET_PARA,
    ADDR_GET_PRESET_PARA,
    ADDR_SET_PARA,
    ADDR_GET_PARA,
    ADDR_GET_TAMTEMPO,
    ADDR_SET_TAMTEMPO,
    ADDR_GET_PATCH_VOL,
    ADDR_SET_PATCH_VOL,
    ADDR_GET_GLOBAL_VOL,
    ADDR_SET_GLOBAL_VOL,
    ADDR_GET_DRUM_VOL,
    ADDR_SET_DRUM_VOL,
    ADDR_GET_BYPASS_TYPE,
    ADDR_SET_BYPASS_TYPE,
    ADDR_GET_TRAIL_OFFON,
    ADDR_SET_TRAIL_OFFON,
    ADDR_GET_EXT_PARA,
    ADDR_SET_ALGOR_PARAM,
    ADDR_GET_ALGOR_PARAM,
    ADDR_GET_PAL_VOL,
    ADDR_SET_PAL_VOL,
    ADDR_GET_USB_REC_SELECT,
    ADDR_SET_USB_REC_SELECT,
    ADDR_GET_AUDIO_PROCESS_TIME,
    ADDR_GET_INPUT_GAIN,
    ADDR_SET_INPUT_GAIN,
    ADDR_GET_ALGOR_SEQUENCE,
    ADDR_SET_ALGOR_SEQUENCE,
    ADDR_GET_CAB_ISOLATE,
    ADDR_SET_CAB_ISOLATE,
    ADDR_SET_DRUM_BPM,
    ADDR_SET_GLOBAL_EQ,
    ADDR_GET_GLOBAL_EQ,
    ADDR_SET_PAL_POSITION,

    ADDR_GET_LOOP_PLAY_VOL = 0x30020001,
    ADDR_SET_LOOP_PLAY_VOL,
    ADDR_GET_LOOP_REC_VOL,
    ADDR_SET_LOOP_REC_VOL,
    ADDR_GET_LOOP_PRE_POST,
    ADDR_SET_LOOP_PRE_POST,
    ADDR_GET_LOOP_STATE,
    ADDR_SET_LOOP_STATE,
    ADDR_GET_LOOP_PLAY_SPEED,
    ADDR_SET_LOOP_PLAY_SPEED,
    ADDR_GET_LOOP_PLAY_ORDER,
    ADDR_SET_LOOP_PLAY_ORDER,
    ADDR_GET_LOOP_REC_TIME,
    ADDR_GET_LOOP_PLAY_PROGRESS,
    ADDR_SET_DRUMLOOP_SYNC,
    ADDR_GET_DRUMLOOP_SYNC,
    ADDR_LOOP_UNDO,
    ADDR_LOOP_REDO,
    ADDR_CLEAR_LOOP_DATA,
    ADDR_GET_CAB_STATE,
    ADDR_SET_CAB_STATE,
    ADDR_GET_VERSIONS,

    ADDR_BOOT_SELECT = 0x30030001,
    ADDR_UPDATE_FW,
    ADDR_CHECK_RUN,
    ADDR_CHECK_DRUM_PIN,

    ADDR_MAX
}SPI_CMD_ADDR;

typedef enum
{
    GRADUAL_STEP_NORMAL = 0,
    GRADUAL_STEP_WEAKEN,
    GRADUAL_STEP_PRE_MUTE,
    GRADUAL_STEP_MUTE,
    GRADUAL_STEP_POST_MUTE,
    GRADUAL_STEP_LARGEN
}GRADUAL_STEP;

typedef enum _WORK_STATE_ENUM
{
    WORK_STATE_MUTE = 0,
    WORK_STATE_ALG_RUNING,
    WORK_STATE_BYPASS,
    WORK_STATE_PARALLEL,
    WORK_STATE_GAIN,
    WORK_STATE_CROSS
}WORK_STATE_ENMU;

typedef struct _msg_struct
{
    uint32_t addr;
    uint8_t msg_buff[MSGBUFF_SIZE];
    uint16_t size;
}msg_struct;

typedef struct _MIDI_data_struct
{
    __IO uint8_t buff[MIDI_BUFF_MAX];
    __IO uint16_t counter;
    __IO uint16_t timeout;
    __IO uint8_t done;
}MIDI_data_struct;

/* Stock NR models consume the chain input in the right channel. */
enum { STOCK_NR_SIDECHAIN_MODELS = 2 };

typedef struct _algorithm_list_struct
{
    uint32_t load_addr;
    uint32_t start_addr;
    uint32_t fun_init_addr;
    uint32_t fun_process_addr;
    uint16_t crc;
    uint8_t stereo_output;

    algorithmInit_t fun_init;
    algorithmProcess_t fun_process;

    uint16_t algor_type;
    uint16_t algor;
    uchar off_on;
    uint16_t process_sequence;
    uint16_t param_val[ALGOR_PARA_NUM];
    uint16_t tmp_algor;
    uint16_t tmp_off_on;
    uint16_t tmp_process_sequence;
    uint16_t tmp_param_val[ALGOR_PARA_NUM];
    uchar bypass_type;
    uint16_t ext_param_val[ALGOR_PARA_NUM];
}algorithm_list_struct; 

typedef struct _sys_param_struct
{
    uint8_t work_state;
    uint8_t tmp_work_state;
    uint8_t algorithm_init_flag;
    uint8_t output_gradual_step;
    uint8_t input_gradual_step;
    uint8_t looper_gradual_step;
    uint8_t looper_out_gradual_step;
    uint16_t global_vol;
    uint16_t algorithm_vol;
    uint16_t tmp_algorithm_vol;
    uint16_t pal_vol;
    uint16_t tmp_pal_vol;
    uint16_t drum_vol;
    uint16_t looper_play_vol;
    uint16_t looper_rec_vol;
    uint16_t looper_pre_post;
    uint16_t looper_state;
    uint16_t looper_play_speed;
    uint16_t looper_play_order;
    uint16_t looper_rec_time;
    uint16_t looper_progress_time;
    uint16_t cab_state;
    uint16_t cab_isolate;
    uint16_t trail_state;
	uint16_t tap_tempo;
    uint16_t usb_audio_rec_select[2];
    uint32_t audio_process_time;
    uint8_t  gainDetector[3];
    uint16_t input_gain_db;
    float    input_gain_mul;
    uint16_t drum_bpm;
	uint16_t drum_looper_sync;
    uint16_t global_eq_state;
    uint16_t global_eq_param[ALGOR_PARA_NUM];
    uint16_t tmp_global_eq_state;
    uint16_t tmp_global_eq_param[ALGOR_PARA_NUM];
    uint16_t pal_position;
    uint8_t firmware_versions[32];
}sys_param_struct;

extern MIDI_data_struct MIDI_rec;
extern MIDI_data_struct MIDI_send;
extern msg_struct msg_list[MSG_MAX];
extern sys_param_struct _param;
extern algorithm_list_struct algorithm_list[ALGOR_TYPE_NUM];

__IO extern int audio_ready_flag;

__IO extern int32_t audio_rec_buff1[AUDIO_FRAME_LEN];
__IO extern int32_t audio_rec_buff2[AUDIO_FRAME_LEN];
__IO extern int32_t audio_rec_buff3[AUDIO_FRAME_LEN];
extern int32_t audio_send_buff1[AUDIO_FRAME_LEN];
extern int32_t audio_send_buff2[AUDIO_FRAME_LEN];
extern int32_t audio_send_buff3[AUDIO_FRAME_LEN];

extern int32_t dry_audio_buff[AUDIO_FRAME_LEN];
extern int32_t wet_audio_buff[AUDIO_FRAME_LEN];
extern int32_t looper_audio_buff[AUDIO_FRAME_LEN];

extern int32_t usb_wet_audio_buff[AUDIO_FRAME_LEN];
extern float float_audio_buff[AUDIO_FRAME_LEN];  
extern float float_audio_buff_usb[AUDIO_FRAME_LEN];  
extern float gain_detector[3][AUDIO_FRAME_LEN/2];

__IO extern uint32_t timer_count;

extern uint32_t looper_record_len;
extern uint32_t looper_location;
extern uint16_t looper_next_state;
extern uint16_t looper_next_play_order;
extern uint16_t looper_next_pre_post;

extern uint8_t preset_cmd_flag;
extern uint8_t preset_force_flag;

extern float old_algor_vol;

extern uint8_t overload_cnt;
void remarks_task(void);

void init_param(void);
void MIDI_enable(void);
void MIDI_rec_timeout(void);
void MIDI_send_timeout(void);
void msg_process_task(void);
void init_msg(void);
void WriteMsg(uint32_t addr, __IO uint8_t *data, uint16_t size);
msg_struct* ReadMsg(void);
void ClearMsg(void);

void MIDI_parse(void);
void int_to_float(float *float_data, int32_t *int_data, int32_t len);
void flaot_to_int(int32_t *int_data, float *float_data, int32_t len);
void algorithm_all_load(void);
void init_algorithm(void);
void algorithm_refresh_sequence(void);
void algorithm_process(int32_t *data);

void init_codec(void);
void codec_enable(void);
void codec_disable(void);
void I2S1_receive_ISR(int sig_int);
void I2S2_receive_ISR(int sig_int);
void I2S3_receive_ISR(int sig_int);
void I2S1_send_ISR(int sig_int);
void I2S2_send_ISR(int sig_int);
void I2S3_send_ISR(int sig_int);
void limit_process(int32_t *data);
void GainDetectorInit(int32_t sampleRate);
void GainDetectorProcess(float *pData, float *gain, int16_t frameSize);
void gradual_check(void);
void volume_to_curve(uint16_t *vol);
void volume_control(int32_t *data, int32_t *old_vol, int32_t vol);
void volume_control_float(int32_t *data, float *old_vol, float vol);
void audio_process(void);
void audio_meter_read(uint8_t out[3]);
void audio_process_task(void);

void looper_process(void);
void looper_drum_sync(void);

void delay_ms(uint32_t ms);
void init_timer(void);
void deinit_timer(void);

void sys_init(void);

void ProcessmainInit(void);

void Processmain(void);

#endif
