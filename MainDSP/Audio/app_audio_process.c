/*
 * 按工作模式处理 DSP 音频帧，并将结果送往 USB 和编解码器输出。
 * Processes DSP audio frames for the active mode and routes them to USB and codec outputs.
 */

#include "app.h"

#include "audio_pendsv.h"
#include "audio_profile.h"
#include "flexible_runtime.h"
#include "spi_audio_master.h"

__IO int audio_ready_flag = 0;

__IO int32_t audio_rec_buff1[AUDIO_FRAME_LEN];
__IO int32_t audio_rec_buff3[AUDIO_FRAME_LEN];
int32_t audio_send_buff1[AUDIO_FRAME_LEN];
int32_t audio_send_buff3[AUDIO_FRAME_LEN];

int32_t intput_audio_buff[AUDIO_FRAME_LEN];
int32_t drum_audio_buff[AUDIO_FRAME_LEN];
int32_t dry_audio_buff[AUDIO_FRAME_LEN];
int32_t wet_audio_buff[AUDIO_FRAME_LEN];
int32_t usb_dry_audio_buff[AUDIO_FRAME_LEN];
int32_t usb_wet_audio_buff[AUDIO_FRAME_LEN];
int32_t looper_audio_buff[AUDIO_FRAME_LEN];

float gain_detector[3][AUDIO_FRAME_LEN/2];

uint8_t overload_cnt = 0;

void init_codec(void)
{   
}

void codec_enable(void)
{
    delay_ms(100);
}

void codec_disable(void)
{
}

static void audio_state_check(void)
{
    static int audio_flag = 0;

    if(audio_flag)
    {
        audio_flag = 0;
    }
    else
    {
        audio_flag = 1;
    }
}

static void input_gradual_process(void)
{    
    static int32_t gradual_vol = 0;
    static uint32_t mute_cnt = 0;

    if(_param.input_gradual_step == GRADUAL_STEP_WEAKEN)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            gradual_vol--;
            dry_audio_buff[i] = (dry_audio_buff[i] * gradual_vol) >> 8;
            dry_audio_buff[i+1] = (dry_audio_buff[i+1] * gradual_vol) >> 8;
        }

        if(gradual_vol <= 0)
        {
            _param.input_gradual_step = GRADUAL_STEP_PRE_MUTE;
        }
    } 
    else if(_param.input_gradual_step == GRADUAL_STEP_PRE_MUTE)
    {    
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            dry_audio_buff[i] = 0;
        }
        _param.input_gradual_step = GRADUAL_STEP_MUTE;
        _param.output_gradual_step = GRADUAL_STEP_MUTE;
    }
    else if(_param.input_gradual_step == GRADUAL_STEP_MUTE)
    {        
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            dry_audio_buff[i] = 0;
        }

        _param.input_gradual_step = GRADUAL_STEP_POST_MUTE;
        mute_cnt = 10;
    }
    else if(_param.input_gradual_step == GRADUAL_STEP_POST_MUTE)
    {    
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            dry_audio_buff[i] = 0;
        }
        if(--mute_cnt == 0)
        {
            _param.input_gradual_step = GRADUAL_STEP_LARGEN;
        }        
    }
    else if(_param.input_gradual_step == GRADUAL_STEP_LARGEN)
    {        
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            dry_audio_buff[i] = (dry_audio_buff[i] * gradual_vol) >> 8;
            dry_audio_buff[i+1] = (dry_audio_buff[i+1] * gradual_vol) >> 8;
            gradual_vol++;
        }
        if(gradual_vol >= 255)
        {
            gradual_vol = 255;            
            _param.input_gradual_step = GRADUAL_STEP_NORMAL;
        }
    }
}

static void output_gradual_process(void)
{    
    static int32_t gradual_vol = 0;
    static uint32_t mute_cnt = 0;

    if(_param.output_gradual_step == GRADUAL_STEP_WEAKEN)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            gradual_vol--;
            wet_audio_buff[i] = (wet_audio_buff[i] * gradual_vol) >> 8;
            wet_audio_buff[i+1] = (wet_audio_buff[i+1] * gradual_vol) >> 8;
        }

        if(gradual_vol <= 0)
        {
            _param.output_gradual_step = GRADUAL_STEP_PRE_MUTE;

            _param.input_gradual_step = GRADUAL_STEP_WEAKEN;
        }
    } 
    else if(_param.output_gradual_step == GRADUAL_STEP_PRE_MUTE)
    {    
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            wet_audio_buff[i] = 0;
        }
    }
    else if(_param.output_gradual_step == GRADUAL_STEP_MUTE)
    {        
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            wet_audio_buff[i] = 0;
        }

        _param.output_gradual_step = GRADUAL_STEP_POST_MUTE;
    }
    else if(_param.output_gradual_step == GRADUAL_STEP_POST_MUTE)
    {    
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {           
            wet_audio_buff[i] = 0;
        }

        if(_param.input_gradual_step == GRADUAL_STEP_NORMAL)
        {
            _param.output_gradual_step = GRADUAL_STEP_LARGEN;
        }
    }
    else if(_param.output_gradual_step == GRADUAL_STEP_LARGEN)
    {        
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            wet_audio_buff[i] = (wet_audio_buff[i] * gradual_vol) >> 8;
            wet_audio_buff[i+1] = (wet_audio_buff[i+1] * gradual_vol) >> 8;
            gradual_vol++;
        }
        if(gradual_vol >= 255)
        {
            gradual_vol = 255;
            _param.output_gradual_step = GRADUAL_STEP_NORMAL;
        }
    }
}

static void looper_gradual_process(void)
{    
    static int32_t gradual_vol = 0;

    if(_param.looper_gradual_step >= 1 && _param.looper_gradual_step <= 2)  
    {
        if(_param.looper_gradual_step == 1)
        {
            gradual_vol = 256;
        }

        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            gradual_vol -= 2;
            looper_audio_buff[i] = (looper_audio_buff[i] * gradual_vol) >> 8;
            looper_audio_buff[i+1] = (looper_audio_buff[i+1] * gradual_vol) >> 8;
        }

        _param.looper_gradual_step++;
    } 
    else if(_param.looper_gradual_step == 3)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {
            looper_audio_buff[i] = 0;
        }

        _param.looper_gradual_step++;
    }
    else if(_param.looper_gradual_step >= 4 && _param.looper_gradual_step <= 5)
    {
        if(_param.looper_gradual_step == 4)
        {
            gradual_vol = 0;
        }

        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            looper_audio_buff[i] = (looper_audio_buff[i] * gradual_vol) >> 8;
            looper_audio_buff[i+1] = (looper_audio_buff[i+1] * gradual_vol) >> 8;
            gradual_vol += 2;
        }

        if(++_param.looper_gradual_step > 5)
        {
            _param.looper_gradual_step = 0;
        }
    }
}

static void looper_out_gradual_process(void)
{    
    static int32_t gradual_vol = 0;

    if(_param.looper_out_gradual_step >= 1 && _param.looper_out_gradual_step <= 2)  
    {
        if(_param.looper_out_gradual_step == 1)
        {
            gradual_vol = 256;
        }

        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            gradual_vol -= 2;
            looper_audio_buff[i] = (looper_audio_buff[i] * gradual_vol) >> 8;
            looper_audio_buff[i+1] = (looper_audio_buff[i+1] * gradual_vol) >> 8;
            dry_audio_buff[i] = (dry_audio_buff[i] * gradual_vol) >> 8;
            dry_audio_buff[i+1] = (dry_audio_buff[i+1] * gradual_vol) >> 8;
            wet_audio_buff[i] = (wet_audio_buff[i] * gradual_vol) >> 8;
            wet_audio_buff[i+1] = (wet_audio_buff[i+1] * gradual_vol) >> 8;
        }

        _param.looper_out_gradual_step++;
    } 
    else if(_param.looper_out_gradual_step == 3)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {
            looper_audio_buff[i] = 0;
            dry_audio_buff[i] = 0;
            wet_audio_buff[i] = 0;
        }
        _param.looper_out_gradual_step++;
    }
    else if(_param.looper_out_gradual_step >= 4 && _param.looper_out_gradual_step <= 5)
    {
        if(_param.looper_out_gradual_step == 4)
        {
            gradual_vol = 0;
        }

        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            looper_audio_buff[i] = (looper_audio_buff[i] * gradual_vol) >> 8;
            looper_audio_buff[i+1] = (looper_audio_buff[i+1] * gradual_vol) >> 8;
            dry_audio_buff[i] = (dry_audio_buff[i] * gradual_vol) >> 8;
            dry_audio_buff[i+1] = (dry_audio_buff[i+1] * gradual_vol) >> 8;
            wet_audio_buff[i] = (wet_audio_buff[i] * gradual_vol) >> 8;
            wet_audio_buff[i+1] = (wet_audio_buff[i+1] * gradual_vol) >> 8;
            gradual_vol += 2;
        }

        if(++_param.looper_out_gradual_step > 5)
        {
            _param.looper_out_gradual_step = 0;
        }
    }
}

void gradual_check(void)
{
    {
        _param.output_gradual_step = GRADUAL_STEP_WEAKEN;
    }
}

static void audio_sup(int32_t *data1, int32_t *data2)
{  
    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
    {        
        data1[i] += data2[i];

        limit_process(&data1[i]);
    } 
}

static void drum_process(int32_t *data)
{   
    audio_sup(data, drum_audio_buff);
}

void limit_process(int32_t *data)
{   
    if(*data < -8388500)
    {
        *data = -8388500;
    }
    else if(*data > 8388500)
    {
        *data = 8388500;
    }
}

void volume_to_curve(uint16_t *vol)
{
    uint16_t linear_volume = *vol;
    float normalized_volume = 0.0f;

    normalized_volume = (float)linear_volume/255.0f;    
    normalized_volume *= normalized_volume;

    *vol = (uint16_t)(normalized_volume * 255.0f);
}

void volume_control(int32_t *data, int32_t *old_vol, int32_t vol)
{        
    if(*old_vol > vol)
    {
        (*old_vol)-=4;
        if((*old_vol)<vol)
        {
            (*old_vol) = vol;
        }
    }
    else if(*old_vol < vol)
    {
        (*old_vol)+=4;
        if((*old_vol) > vol)
        {
            (*old_vol) = vol;
        }
    }

    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)  
    {  
        data[i] = (data[i] * (*old_vol)) >> 8; 
    }
}

void volume_control_float(int32_t *data, float *old_vol, float vol)
{
    float level = *old_vol;
    if (level == vol) {
        /* Use level, not vol, so even an equal signed zero is retained. */
        for (int i=0;i<AUDIO_FRAME_LEN;++i) data[i] = data[i] * level;
        return;
    }
    for (int i=0;i<AUDIO_FRAME_LEN;++i) {
        if (level > vol) {
            level -= 0.0001f;
            if (level < vol) level = vol;
        } else if (level < vol) {
            level += 0.0001f;
            if (level > vol) level = vol;
        }
        data[i] = data[i] * level;
    }
    *old_vol = level;
}

void gain_control(int32_t *data, float *old_gain, float gain)
{          
    if(*old_gain > gain)
    {
        (*old_gain) -= 0.004f;
        if((*old_gain) < gain)
        {
            (*old_gain) = gain;
        }
    }
    else if(*old_gain < gain)
    {
        (*old_gain) += 0.004f;
        if((*old_gain) > gain)
        {
            (*old_gain) = gain;
        }
    }

    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)  
    {  
        data[i] = (int32_t)((float)data[i] * (*old_gain)); 
        limit_process(&data[i]);
    }
}

static void usb_audio_output(void)
{
    const unsigned dry_l = _param.usb_audio_rec_select[1] == 0;
    const unsigned dry_r = _param.usb_audio_rec_select[0] == 0;
    const int32_t *left = dry_l ? usb_dry_audio_buff : usb_wet_audio_buff;
    const int32_t *right = dry_r ? usb_dry_audio_buff : usb_wet_audio_buff + 1;
    for (int i=0;i<AUDIO_FRAME_LEN;i+=2) {
        usb_dry_audio_buff[i+1]=usb_dry_audio_buff[i];
        audio_send_buff3[i]=(int32_t)((uint32_t)left[i]<<8);
        audio_send_buff3[i+1]=(int32_t)((uint32_t)right[i]<<8);
    }
}

static void codec_audio_output(int32_t *data)
{
    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
    {  
        audio_send_buff1[i] = data[i];
    } 
}

__IO int32_t I2S_DMA_send_buff1a[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_rec_buff1a[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_send_buff1b[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_rec_buff1b[AUDIO_FRAME_LEN];

__IO int32_t I2S_DMA_send_buff3a[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_rec_buff3a[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_send_buff3b[AUDIO_FRAME_LEN];
__IO int32_t I2S_DMA_rec_buff3b[AUDIO_FRAME_LEN];

void I2S1_receive_ISR(int i2s_rec_cont)
{   
#if defined(AMPERO_AUDIO_PROFILE) || defined(FLEX_DENOISE_WORKER)
    const uint32_t irq_cycle = DWT->CYCCNT;
#endif
    static float old_global_vol = 0.0f;
    __IO int32_t *I2S_DMA_send_buff1 = NULL;
    __IO int32_t *I2S_DMA_rec_buff1 = NULL;
    __IO int32_t *I2S_DMA_send_buff3 = NULL;

    if(_param.output_gradual_step == GRADUAL_STEP_MUTE || _param.output_gradual_step == GRADUAL_STEP_POST_MUTE)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {             
            audio_send_buff1[i] = 0;
        }
    }
    drum_process(audio_send_buff1);

    volume_control_float(audio_send_buff1, &old_global_vol, pow2_5[_param.global_vol]);

    if(i2s_rec_cont==0)
    {   
        I2S_DMA_send_buff1 = I2S_DMA_send_buff1a;
        I2S_DMA_rec_buff1 = I2S_DMA_rec_buff1a;
        I2S_DMA_send_buff3 = I2S_DMA_send_buff3a;
    }
    else if(i2s_rec_cont==1)
    {  
        I2S_DMA_send_buff1 = I2S_DMA_send_buff1b;
        I2S_DMA_rec_buff1 = I2S_DMA_rec_buff1b;
        I2S_DMA_send_buff3 = I2S_DMA_send_buff3b;
    }

    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
    {             
        I2S_DMA_send_buff1[i] = audio_send_buff1[i];
    }

    memcpy_words((void *)I2S_DMA_send_buff3, (void *)audio_send_buff3, AUDIO_FRAME_LEN);

    memcpy_words((void *)audio_rec_buff1, (void *)I2S_DMA_rec_buff1, AUDIO_FRAME_LEN);

    SpiAudioTransferData(audio_send_buff3,drum_audio_buff,AUDIO_FRAME_LEN*4);

    if(_param.work_state == WORK_STATE_MUTE)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        { 
            drum_audio_buff[i] = 0;
        }
    }

    if(_param.output_gradual_step == GRADUAL_STEP_MUTE)
    {
        memset_words((void *)audio_rec_buff1, 0, AUDIO_FRAME_LEN);
        memset_words((void *)dry_audio_buff, 0, AUDIO_FRAME_LEN);
        memset_words((void *)wet_audio_buff, 0, AUDIO_FRAME_LEN);
        memset_words((void *)looper_audio_buff, 0, AUDIO_FRAME_LEN);
    }

    if(!audio_ready_flag)
    {
#if defined(AMPERO_AUDIO_PROFILE) || defined(FLEX_DENOISE_WORKER)
        audio_profile_ready_cycle = irq_cycle;
#endif
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_FLEX_CHAIN)
        audio_trip_count = 0;
#endif
        audio_ready_flag = 1;

        trigger_PendSV();
    }
    else
    {
#ifdef AMPERO_AUDIO_PROFILE
        if (audio_profile.enabled) {
            audio_profile_count(&audio_profile_overlapping_irqs);
            const uint32_t stage = audio_profile_stage;
            if (stage == AUDIO_STAGE_LOAD) audio_profile_count(&audio_profile_load_overlaps);
            if (stage == AUDIO_STAGE_NAM) audio_profile_count(&audio_profile_nam_overlaps);
        }
#endif
        if(!_param.input_gradual_step && !_param.output_gradual_step)
        {
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_FLEX_CHAIN)
            if (audio_learn_active && !audio_learn_trip_at_irq)
                audio_profile_count(&audio_learn_busy);
#endif
            if(++overload_cnt >= 5)
            {
                overload_cnt = 5;
#ifdef AMPERO_AUDIO_PROFILE
                const unsigned latch = audio_profile.enabled && _param.audio_process_time != 1500;
#endif
                _param.audio_process_time = 1500;
#ifdef AMPERO_AUDIO_PROFILE
                if (latch) {
#ifdef AMPERO_FLEX_CHAIN
                    audio_trip_capture(irq_cycle);
                    if (audio_learn_active)
                        audio_learn_trip_at_irq = 1;
#endif
                    audio_profile_trip = audio_profile_stage + 1u;
                }
#endif
            }
        }
    }
}

/* Publish raw envelope levels as one coherent frame.  The DSP callback is
 * the only writer; conversion is done only on a meter/status request. */
static float detector[3];
int32_t tmp_val1 = 0;
static volatile float meter_frames[2][3];
static uint32_t meter_generation;

void audio_meter_read(uint8_t out[3])
{
    float level[3];
    uint32_t generation;
    do {
        generation = __atomic_load_n(&meter_generation,__ATOMIC_ACQUIRE);
        for(unsigned i=0;i<3;++i) level[i] = meter_frames[generation&1u][i];
        /* Complete the slot reads before checking for a newer publication. */
        __atomic_thread_fence(__ATOMIC_ACQ_REL);
    } while (generation != __atomic_load_n(&meter_generation,__ATOMIC_RELAXED));
    for(unsigned i=0;i<3;++i) {
        float mapped = level[i] >= 0.0027401f
            ? powf((level[i]-0.0027401f)*0.326f,0.18f)*(1.03f*100.0f) : 0.0f;
        out[i] = mapped >= 100.0f ? 100u : (uint8_t)mapped;
    }
}

void audio_process(void)
{    
    static float old_gain = 0.0f;
    float gain = powf(10.0f, (10.0f / 20.0f));

    for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
    {
        intput_audio_buff[i] = audio_rec_buff1[i];
    }

    gain_control(intput_audio_buff, &old_gain, _param.input_gain_mul);

    memcpy_words((void *)dry_audio_buff, (void *)intput_audio_buff, AUDIO_FRAME_LEN);   
    memcpy_words((void *)wet_audio_buff, (void *)intput_audio_buff, AUDIO_FRAME_LEN);

    input_gradual_process();

    if(_param.output_gradual_step == GRADUAL_STEP_MUTE)
    {
        _param.work_state = _param.tmp_work_state;
        for(int i = 0 ; i < ALGOR_MODULE_NUM ; i++)
        {
            algorithm_list[i].process_sequence = algorithm_list[i].tmp_process_sequence;
        }
        algorithm_refresh_sequence();
    }

    switch(_param.work_state)
    {
        case WORK_STATE_MUTE:
            algorithm_process(dry_audio_buff);    
            memset_words((void *)wet_audio_buff, 0, AUDIO_FRAME_LEN); 
            memset_words((void *)usb_dry_audio_buff, 0, AUDIO_FRAME_LEN); 
            memset_words((void *)usb_wet_audio_buff, 0, AUDIO_FRAME_LEN); 
            break;

        case WORK_STATE_ALG_RUNING:
            int_to_float(float_audio_buff, dry_audio_buff, AUDIO_FRAME_LEN);
            int_to_float(float_audio_buff_usb, drum_audio_buff, AUDIO_FRAME_LEN);
            preProcess(float_audio_buff, AUDIO_FRAME_LEN, old_gain);
            preProcessUsb(float_audio_buff_usb, AUDIO_FRAME_LEN, old_gain);
            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
            {
                gain_detector[0][i/2] = float_audio_buff[i];
                gain_detector[1][i/2] = float_audio_buff_usb[i];
                gain_detector[2][i/2] = float_audio_buff_usb[i];
            }
            flaot_to_int(dry_audio_buff, float_audio_buff, AUDIO_FRAME_LEN);
            memcpy_words((void *)usb_dry_audio_buff, (void *)dry_audio_buff, AUDIO_FRAME_LEN);

            if(_param.looper_pre_post == LOOPER_PRE)
            {
                memcpy_words((void *)looper_audio_buff, (void *)dry_audio_buff, AUDIO_FRAME_LEN);

                looper_drum_sync();

                looper_gradual_process();  

                looper_process(); 

                looper_out_gradual_process();

                audio_sup(looper_audio_buff, dry_audio_buff);

                algorithm_process(looper_audio_buff);             
            }
            else
            {      
                algorithm_process(dry_audio_buff);
#ifdef AMPERO_AUDIO_PROFILE
                AUDIO_TRIP_MARK(FLEX_TIME_OUT);
#endif

                memcpy_words((void *)looper_audio_buff, (void *)wet_audio_buff, AUDIO_FRAME_LEN);                

                looper_drum_sync();

                looper_gradual_process(); 

                looper_process();    

                looper_out_gradual_process(); 

                audio_sup(wet_audio_buff, looper_audio_buff);
            }

            break;

        case WORK_STATE_BYPASS:
            int_to_float(float_audio_buff, dry_audio_buff, AUDIO_FRAME_LEN);
            preProcess(float_audio_buff, AUDIO_FRAME_LEN, old_gain);
            flaot_to_int(usb_dry_audio_buff, float_audio_buff, AUDIO_FRAME_LEN);
            algorithm_process(dry_audio_buff);    

            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
            {
                wet_audio_buff[i] = dry_audio_buff[i];
                wet_audio_buff[i+1] = dry_audio_buff[i];

                usb_wet_audio_buff[i] = usb_dry_audio_buff[i];
                usb_wet_audio_buff[i+1] = usb_dry_audio_buff[i];
            }
            break;

        case WORK_STATE_PARALLEL:
            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
            {
                wet_audio_buff[i] = dry_audio_buff[i];
                wet_audio_buff[i+1] = dry_audio_buff[i+1];
            }    
            break;

        case WORK_STATE_GAIN:
            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
            {
                wet_audio_buff[i] = (int32_t)((float)dry_audio_buff[i] * gain);
                limit_process(&wet_audio_buff[i]);
            }        
            break;

        case WORK_STATE_CROSS:
            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
            {
                wet_audio_buff[i] = dry_audio_buff[i+1];
                wet_audio_buff[i+1] = dry_audio_buff[i];
            }        
            break;
    }    

#ifdef AMPERO_AUDIO_PROFILE
    AUDIO_TRIP_MARK(FLEX_TIME_OUT);
#endif
    output_gradual_process();

    usb_audio_output();

    codec_audio_output(wet_audio_buff);

    GainDetectorProcess(gain_detector[0], &detector[0], 64);
    GainDetectorProcess(gain_detector[1], &detector[1], 64);
    GainDetectorProcess(gain_detector[2], &detector[2], 64);

    const uint32_t next = __atomic_load_n(&meter_generation,__ATOMIC_RELAXED)+1u;
    for(unsigned i=0;i<3;++i) meter_frames[next&1u][i] = detector[i];
    __atomic_store_n(&meter_generation,next,__ATOMIC_RELEASE);
}

#ifdef AMPERO_FLEX_CHAIN
/* One aligned publication per block, replacing the old SysTick timing below. */
volatile uint32_t flex_last_audio_cycles = UINT32_MAX;
#else
uint64_t tmp_process_time;
#endif

void audio_process_task(void)
{
    if(!audio_ready_flag)
    {    
        return;
    }

#ifndef AMPERO_FLEX_CHAIN
    const uint64_t process_start_us = GetTimeCun_u64();
#endif
#if defined(AMPERO_AUDIO_PROFILE) || defined(FLEX_DENOISE_WORKER)
    const uint32_t ready_cycle = audio_profile_ready_cycle;
#endif
#if defined(AMPERO_FLEX_CHAIN) || defined(AMPERO_AUDIO_PROFILE)
    const uint32_t start_cycle = DWT->CYCCNT;
#endif
#ifdef AMPERO_AUDIO_PROFILE
    audio_profile_stage = AUDIO_STAGE_PRE;
#ifdef AMPERO_FLEX_CHAIN
    audio_trip_mark(start_cycle, FLEX_TIME_OTHER);
#endif
#endif
    audio_process();

#if defined(AMPERO_FLEX_CHAIN) || defined(AMPERO_AUDIO_PROFILE)
    const uint32_t end_cycle = DWT->CYCCNT;
#endif
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_FLEX_CHAIN)
    /* Preserve this block's trace only at a new Learn maximum. The score
     * stops at end_cycle; checkpoint copying is a small diagnostic cost
     * after the measured audio, and completes before accepting new work. */
    if (audio_learn_active)
        (void)audio_learn_capture_peak(ready_cycle,end_cycle-ready_cycle);
#endif
    audio_ready_flag = 0;
#ifdef AMPERO_AUDIO_PROFILE
    audio_profile_stage = AUDIO_STAGE_OTHER;
    if (audio_profile.enabled) {
        const uint32_t work = end_cycle - start_cycle;
        const uint32_t response = end_cycle - ready_cycle;
        audio_profile.last_audio_cycles = work;
        audio_profile.last_response_cycles = response;
#ifdef AMPERO_FLEX_CHAIN
        if (audio_learn_active)
            audio_learn_update(response);
#endif
        audio_profile_max(&audio_profile.max_audio_cycles, work);
        audio_profile_max(&audio_profile.max_response_cycles, response);
        audio_profile_count(&audio_profile.blocks);
        if (response > audio_profile.period_cycles)
            audio_profile_count(&audio_profile.deadline_misses);
    }
#endif

#ifdef AMPERO_FLEX_CHAIN
    flex_last_audio_cycles = end_cycle - start_cycle;
#else
    tmp_process_time = GetTimeCun_u64() - process_start_us;
#endif
#ifdef FLEX_DENOISE_WORKER
    /* New codec work can now pend. No learn slice may start once audio_ready
     * is set or it is too late relative to this codec callback's timestamp. */
    if (audio_learn_period_cycles)
        flex_dsp_learn_worker(ready_cycle, audio_learn_period_cycles);
#endif
}
