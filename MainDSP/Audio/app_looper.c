/*
 * 处理循环录音的录制、回放、叠录以及与鼓机的节拍同步。
 * Handles looper recording, playback, overdubbing and synchronization with the drum machine.
 */

#include "app.h"

#define LOOPER_MIN_RECORD_SAMPLES (AUDIO_FRAME_LEN * 689)

#define LOOPER_MAX_SYNC_WINDOW_US 500000U
#define LOOPER_MIN_SYNC_WINDOW_US 100000U
#define LOOPER_SYNC_WINDOW_RATIO 0.7f

#define LOOPER_US_PER_SAMPLE 22.67573696f
#define LOOPER_SAMPLES_PER_US 0.0441f

uint32_t looper_record_len;
uint32_t looper_location;

uint8_t  looper_track = MONO_OUT;
uint16_t looper_next_state = LOOPER_STATE_OFF;
uint16_t looper_next_play_order = LOOPER_REVERSE_OFF;
uint16_t looper_next_pre_post = LOOPER_PRE;

int tmp_left_buff[AUDIO_HALF_FRAME_LEN];
int tmp_right_buff[AUDIO_HALF_FRAME_LEN];
int old_half_speed[2];

#define looper_record_buf ((int32_t *)(HardwareParamter.AlgorSDRAMMemoryStartAdder[LOOP_SDRAMMemory_NUM]))

static void looper_off(void);
static void looper_record(void);
static void looper_play(void);
static void looper_sup(void);
static void looper_stop(void);
static void looper_clear(void);

uint64_t emuclk(void)
{
	return (uint64_t)GetTimeCun_u64();
}

uint8_t sysreg_read(void)
{
	return GPIO_PinRead(DRUM_SYNC_PORT, DRUM_SYNC_PIN);
}

void looper_drum_sync(void)
{
    static uint8_t sync_pin_level = 0;
    static uint8_t previous_sync_pin_level = 0;
    static uint8_t  sync_active = 0;

    static uint64_t last_beat_us = 0;
    static uint32_t recording_duration_us = 0;
    static uint32_t playback_position_us = 0;
    static uint32_t padding_samples = 0;
    static uint32_t beat_period_us = 0;
    static uint32_t partial_beat_us = 0;
    static uint32_t time_since_beat_us = 0;
    static uint32_t sync_window_us = 0;
    static uint32_t initial_bpm = 0;
    static uint32_t initial_playback_speed = 0;

    if(!_param.drum_looper_sync)
    {
        if(sync_active)
        {
            sync_active = 0;
            looper_record_len -= padding_samples;
        }
        return;
    }

    sync_pin_level = sysreg_read();

    if(previous_sync_pin_level != sync_pin_level)
    {        
        last_beat_us =  emuclk();
    }

    if(_param.looper_state == LOOPER_STATE_PLAY || _param.looper_state == LOOPER_STATE_SUP)
    {              
        if(!recording_duration_us)
        {
            initial_playback_speed = _param.looper_play_speed;

            recording_duration_us = (uint32_t)((float)looper_record_len * LOOPER_US_PER_SAMPLE);
            if(looper_track == STEREO_OUT)
            {
                recording_duration_us /= 2;
            }

            initial_bpm = _param.drum_bpm;

            beat_period_us = 60000000 / initial_bpm;

            partial_beat_us = recording_duration_us % beat_period_us;

            time_since_beat_us = (uint32_t)(emuclk() - last_beat_us);

            sync_window_us = (uint32_t)((float)beat_period_us * LOOPER_SYNC_WINDOW_RATIO / 2);
            if(sync_window_us > LOOPER_MAX_SYNC_WINDOW_US)
            {
                sync_window_us = LOOPER_MAX_SYNC_WINDOW_US;
            }
            else if(sync_window_us < LOOPER_MIN_SYNC_WINDOW_US)
            {
                sync_window_us = LOOPER_MIN_SYNC_WINDOW_US;
            }
            if(sync_window_us % 2 != 0)
            {
                sync_window_us++;
            }

            if((partial_beat_us > (beat_period_us - sync_window_us)|| partial_beat_us < sync_window_us)
                && (time_since_beat_us > (beat_period_us - sync_window_us)|| time_since_beat_us < sync_window_us))
            {
                padding_samples = (uint32_t)((float)sync_window_us * LOOPER_SAMPLES_PER_US);
                if(looper_track == STEREO_OUT)
                {
                    padding_samples *= 2;
                }
                else
                {
                    padding_samples = padding_samples;
                }

                if((looper_record_len + padding_samples) < LOOPER_MAX_RECORD_SAMPLES && looper_record_len > LOOPER_MIN_RECORD_SAMPLES)
                {                    
                    looper_record_len += padding_samples;

                    for(int i = (looper_record_len - padding_samples) ; i < looper_record_len ; i++)
                    {
                        looper_record_buf[i] = 0;
                    }

                    recording_duration_us = (uint32_t)((float)looper_record_len * LOOPER_US_PER_SAMPLE);
                    if(looper_track == STEREO_OUT)
                    {
                        recording_duration_us /= 2;
                    }

                    sync_active = 1;
                }
            }
            else
            {
                sync_active = 0;
            }
        }
        else
        {            
            if(sync_active && (previous_sync_pin_level != sync_pin_level))
            {
                playback_position_us = (uint32_t)((float)looper_location * LOOPER_US_PER_SAMPLE);
                if(looper_track == STEREO_OUT)
                {
                    playback_position_us /= 2;
                }

                uint32_t remaining_playback_us = recording_duration_us - playback_position_us;                
                if((remaining_playback_us < beat_period_us) && (recording_duration_us > playback_position_us))
                {
                    looper_location = 0;
                }

                if(initial_bpm != _param.drum_bpm || initial_playback_speed != _param.looper_play_speed)  
                {
                    sync_active = 0;
                    looper_record_len -= padding_samples;
                }

                if(_param.looper_gradual_step == 3 && looper_next_play_order != _param.looper_play_order)
                {
                    recording_duration_us = 0;

                    if(sync_active)
                    {
                        sync_active = 0;
                        looper_record_len -= padding_samples;
                    }
                }
            }
        }
    }
    else if(_param.looper_state == LOOPER_STATE_STOP)
    {
        recording_duration_us = 0;

        if(sync_active)
        {
            sync_active = 0;
            looper_record_len -= padding_samples;
        }
    }
    else if(_param.looper_state == LOOPER_STATE_OFF)
    {
        recording_duration_us = 0;
    }        

    previous_sync_pin_level = sync_pin_level;  
}

/* OFF discards the input and outputs zeros. Advance the two ramps
 * without touching PCM, using the same per-word rounding as the active path. */
static float advance_muted_gain(float level, float target)
{
    if (level < target) {
        for (unsigned i = 0; i < AUDIO_FRAME_LEN; ++i) {
            level += 0.0001f;
            if (level >= target) return target;
        }
    } else if (level > target) {
        for (unsigned i = 0; i < AUDIO_FRAME_LEN; ++i) {
            level -= 0.0001f;
            if (level <= target) return target;
        }
    }
    return level;
}

void looper_process(void)
{
    static float old_rec_vol = 0.f;
    static float old_play_vol = 0.f;

    const float rec_target = (float)_param.looper_rec_vol * D255;
    if (_param.looper_state == LOOPER_STATE_OFF) {
        old_rec_vol = advance_muted_gain(old_rec_vol, rec_target);
        looper_off();
        old_play_vol = advance_muted_gain(old_play_vol, (float)_param.looper_play_vol * D255);
        _param.looper_rec_time = 0;
        _param.looper_progress_time = 0;
        return;
    }
    volume_control_float(looper_audio_buff, &old_rec_vol, rec_target);

    switch(_param.looper_state)
    {
        case LOOPER_STATE_REC:
            looper_record();
            break;
        case LOOPER_STATE_PLAY:
            looper_play();
            break;
        case LOOPER_STATE_SUP:
            looper_sup();
            break;
        case LOOPER_STATE_STOP:
            looper_stop();
            break;
        case LOOPER_STATE_CLEAR:
            looper_clear();
            break;
        default:

            break;            
    }

    volume_control_float(looper_audio_buff, &old_play_vol, (float)_param.looper_play_vol* D255);

    if(looper_track == MONO_OUT)
    {
        _param.looper_rec_time = (uint16_t)((float)looper_record_len * ONE_POINT_TIME * 10);

        _param.looper_progress_time = (uint16_t)((float)looper_location * ONE_POINT_TIME * 10); 
    }
    else
    {
        _param.looper_rec_time = (uint16_t)((float)looper_record_len * ONE_POINT_TIME * 5);

        _param.looper_progress_time = (uint16_t)((float)looper_location * ONE_POINT_TIME * 5);        
    }
}

static void looper_off(void)
{
    if(_param.looper_gradual_step == 3)
    {
        if(looper_next_state == LOOPER_STATE_REC)
        {
            _param.looper_state = LOOPER_STATE_REC;
        }
    }

    if(_param.looper_pre_post != looper_next_pre_post)
    {
        _param.looper_pre_post = looper_next_pre_post;
    }

    looper_location = 0;
    looper_record_len = 0;

    memset_words((void *)looper_audio_buff, 0, AUDIO_FRAME_LEN);  
}

static void looper_record(void)
{       
    if(looper_track == STEREO_OUT)
    {
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        {
            looper_record_buf[looper_record_len++] = looper_audio_buff[i];
        }

        if(looper_record_len >= (LOOPER_MAX_RECORD_SAMPLES - (4*AUDIO_FRAME_LEN)) && looper_next_state != LOOPER_STATE_PLAY)
        {
            _param.looper_gradual_step = 1;  
            looper_next_state = LOOPER_STATE_PLAY;
        }
    }
    else if(looper_track == MONO_OUT)
    {
        for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
        {
            looper_record_buf[looper_record_len++] = looper_audio_buff[i*2];
        }

        if(looper_record_len >= (LOOPER_MAX_RECORD_SAMPLES - (4*AUDIO_HALF_FRAME_LEN)) && looper_next_state != LOOPER_STATE_PLAY)
        {
            _param.looper_gradual_step = 1;  
            looper_next_state = LOOPER_STATE_PLAY;
        }
    }     

    if(_param.looper_gradual_step == 3)
    {
        if(looper_next_state == LOOPER_STATE_PLAY)
        {
            looper_location = 0;
            _param.looper_state = LOOPER_STATE_PLAY;
        }
        else if(looper_next_state == LOOPER_STATE_STOP) 
        {
            looper_location = 0;
            _param.looper_state = LOOPER_STATE_STOP;
        }
        else if(looper_next_state == LOOPER_STATE_OFF || looper_next_state == LOOPER_STATE_CLEAR)
        {
            looper_location = 0;
            looper_record_len = 0;
            _param.looper_state = LOOPER_STATE_OFF;
            _param.looper_pre_post = looper_next_pre_post;
        }      
    }

    memset_words((void *)looper_audio_buff, 0, AUDIO_FRAME_LEN);  
}

static void looper_play(void)
{
    if(looper_track == STEREO_OUT)
    {
        if(_param.looper_play_speed == LOOPER_NORMAL_SPEED && ((looper_location % AUDIO_FRAME_LEN) == 0))
        {        
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
                {
                    looper_audio_buff[i] = looper_record_buf[looper_location + i];
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
                {
                    looper_audio_buff[i] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                }        
            }
            looper_location += AUDIO_FRAME_LEN;  

            if(((looper_record_len - looper_location) <= (4*AUDIO_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }   
        }
        else
        { 
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {                
                    if((i%2) == 0)
                    {
                        tmp_left_buff[i+1] = looper_record_buf[looper_location + i];
                    }
                    else
                    {
                        tmp_right_buff[i] = looper_record_buf[looper_location + i];
                    }
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {          
                    if(i%2 == 0)
                    {
                        tmp_left_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    }
                }  
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {              
                    if(i%2 != 0)
                    {
                        tmp_right_buff[i] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    }
                }      
            }

            for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    if(i == 0)
                    {
                        tmp_left_buff[i] = (old_half_speed[0] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (old_half_speed[1] + tmp_right_buff[i+1])/2;
                    }
                    else
                    {
                        tmp_left_buff[i] = (tmp_left_buff[i-1] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (tmp_right_buff[i-1] + tmp_right_buff[i+1])/2;
                    }
                }
            }      

            if(looper_location == 0)
            {
                tmp_left_buff[0] = tmp_left_buff[1];
                tmp_right_buff[0] = tmp_right_buff[1];
            }
            else
            {
                old_half_speed[0] = tmp_left_buff[AUDIO_HALF_FRAME_LEN-1];
                old_half_speed[1] = tmp_right_buff[AUDIO_HALF_FRAME_LEN-1];
            }            

            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    looper_audio_buff[i] = tmp_left_buff[i/2];
                }
                else
                {
                    looper_audio_buff[i] = tmp_right_buff[(i-1)/2];
                }
            }

            looper_location += AUDIO_HALF_FRAME_LEN;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }     
    }
    else if(looper_track == MONO_OUT)
    {  
        if(_param.looper_play_speed == LOOPER_NORMAL_SPEED)
        {        
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    looper_audio_buff[i*2] = looper_record_buf[looper_location + i];
                    looper_audio_buff[i*2+1] = looper_record_buf[looper_location + i];
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    looper_audio_buff[i*2] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    looper_audio_buff[i*2+1] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                }        
            }
            looper_location += AUDIO_HALF_FRAME_LEN;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }
        else
        { 
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i+=2)
                {              
                    tmp_left_buff[i+1] = looper_record_buf[looper_location + (i/2)]; 
                    tmp_right_buff[i+1] = looper_record_buf[looper_location + (i/2)]; 
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i+=2)
                {   
                    tmp_left_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - (i/2)];
                    tmp_right_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - (i/2)];
                }     
            }

            for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    if(i == 0)
                    {
                        tmp_left_buff[i] = (old_half_speed[0] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (old_half_speed[1] + tmp_right_buff[i+1])/2;
                    }
                    else
                    {
                        tmp_left_buff[i] = (tmp_left_buff[i-1] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (tmp_right_buff[i-1] + tmp_right_buff[i+1])/2;
                    }
                }
            }       

            if(looper_location == 0)
            {
                tmp_left_buff[0] = tmp_left_buff[1];
                tmp_right_buff[0] = tmp_right_buff[1];
            }
            else
            {
                old_half_speed[0] = tmp_left_buff[AUDIO_HALF_FRAME_LEN-1];
                old_half_speed[1] = tmp_right_buff[AUDIO_HALF_FRAME_LEN-1];
            }        

            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    looper_audio_buff[i] = tmp_left_buff[i/2];
                }
                else
                {
                    looper_audio_buff[i] = tmp_right_buff[(i-1)/2];
                }
            }

            looper_location += AUDIO_HALF_FRAME_LEN/2;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN/2)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }  
    } 

    if(_param.looper_gradual_step == 3)
    {
        if(looper_next_state == LOOPER_STATE_SUP)
        {
            _param.looper_state = LOOPER_STATE_SUP;
        }
        else if(looper_next_state == LOOPER_STATE_STOP) 
        {
            looper_location = 0;
            _param.looper_state = LOOPER_STATE_STOP;
        }
        else if(looper_next_state == LOOPER_STATE_OFF || looper_next_state == LOOPER_STATE_CLEAR)
        {
            looper_location = 0;
            looper_record_len = 0;
            _param.looper_state = LOOPER_STATE_OFF;
            _param.looper_pre_post = looper_next_pre_post;
        }
        else if(looper_next_play_order != _param.looper_play_order)
        {
            looper_location = 0;
            _param.looper_play_order = looper_next_play_order;
        }
    }
}

static void looper_sup(void)
{    
    int32_t tmp= 0;

    if(looper_track == STEREO_OUT)
    {
        if(_param.looper_play_speed == LOOPER_NORMAL_SPEED && ((looper_location % AUDIO_FRAME_LEN) == 0))
        {        
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
                {
                    tmp = looper_audio_buff[i] + looper_record_buf[looper_location + i];
                    looper_audio_buff[i] = looper_record_buf[looper_location + i];
                    limit_process(&tmp);
                    looper_record_buf[looper_location + i] = tmp;
                }      
            }
            else
            {
                for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
                {
                    tmp = looper_audio_buff[i] + looper_record_buf[looper_record_len - looper_location - 1 - i];
                    looper_audio_buff[i] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    limit_process(&tmp);
                    looper_record_buf[looper_record_len - looper_location - 1 - i] = tmp;
                }    
            }

            looper_location += AUDIO_FRAME_LEN;

            if(((looper_record_len - looper_location) <= (4*AUDIO_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }
        else
        { 
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {                
                    if(i%2 == 0)
                    {
                        tmp_left_buff[i+1] = looper_record_buf[looper_location + i];
                    }
                    else
                    {
                        tmp_right_buff[i] = looper_record_buf[looper_location + i];
                    }
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {                
                    if(i%2 == 0)
                    {
                        tmp_left_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    }
                }   
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {                
                    if(i%2 != 0)
                    {
                        tmp_right_buff[i] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    }
                }    
            }

            for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    if(i == 0)
                    {
                        tmp_left_buff[i] = (old_half_speed[0] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (old_half_speed[1] + tmp_right_buff[i+1])/2;
                    }
                    else
                    {
                        tmp_left_buff[i] = (tmp_left_buff[i-1] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (tmp_right_buff[i-1] + tmp_right_buff[i+1])/2;
                    }
                }
            }    

            if(looper_location == 0)
            {
                tmp_left_buff[0] = tmp_left_buff[1];
                tmp_right_buff[0] = tmp_right_buff[1];
            }
            else
            {
                old_half_speed[0] = tmp_left_buff[AUDIO_HALF_FRAME_LEN-1];
                old_half_speed[1] = tmp_right_buff[AUDIO_HALF_FRAME_LEN-1];
            }     

            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    tmp = tmp_left_buff[i/2] + looper_audio_buff[i];
                    limit_process(&tmp);
                    looper_audio_buff[i] = tmp_left_buff[i/2];
                    tmp_left_buff[i/2] = tmp;
                }
                else
                {
                    tmp = tmp_right_buff[(i-1)/2] + looper_audio_buff[i];
                    limit_process(&tmp);
                    looper_audio_buff[i] = tmp_right_buff[(i-1)/2];
                    tmp_right_buff[(i-1)/2] = tmp;
                }
            } 

            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    if(i%2 == 0)
                    {
                        looper_record_buf[looper_location + i] = tmp_left_buff[i];
                    }
                    else
                    {
                        looper_record_buf[looper_location + i] = tmp_right_buff[i-1];
                    }
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    if(i%2 == 0)
                    {
                        looper_record_buf[looper_record_len - looper_location - 1 - i] = tmp_left_buff[i];
                    }
                    else
                    {
                        looper_record_buf[looper_record_len - looper_location - 1 - i] = tmp_right_buff[i-1];
                    }
                }
            }

            looper_location += AUDIO_HALF_FRAME_LEN;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }
    }
    else if(looper_track == MONO_OUT)
    {  
        if(_param.looper_play_speed == LOOPER_NORMAL_SPEED)
        {        
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    tmp = looper_audio_buff[i*2] + looper_record_buf[looper_location + i];
                    limit_process(&tmp);

                    looper_audio_buff[i*2] = looper_record_buf[looper_location + i];
                    looper_audio_buff[i*2+1] = looper_record_buf[looper_location + i];
                    looper_record_buf[looper_location + i] = tmp;
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
                {
                    tmp = looper_audio_buff[i*2] + looper_record_buf[looper_record_len - looper_location - 1 - i];
                    limit_process(&tmp);

                    looper_audio_buff[i*2] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    looper_audio_buff[i*2+1] = looper_record_buf[looper_record_len - looper_location - 1 - i];
                    looper_record_buf[looper_record_len - looper_location - 1 - i] = tmp;
                }    
            }

            looper_location += AUDIO_HALF_FRAME_LEN;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }
        else
        { 
            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i+=2)
                {              
                    tmp_left_buff[i+1] = looper_record_buf[looper_location + (i/2)]; 
                    tmp_right_buff[i+1] = looper_record_buf[looper_location + (i/2)]; 
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i+=2)
                {   
                    tmp_left_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - (i/2)];
                    tmp_right_buff[i+1] = looper_record_buf[looper_record_len - looper_location - 1 - (i/2)];
                }     
            }

            for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    if(i == 0)
                    {
                        tmp_left_buff[i] = (old_half_speed[0] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (old_half_speed[1] + tmp_right_buff[i+1])/2;
                    }
                    else
                    {
                        tmp_left_buff[i] = (tmp_left_buff[i-1] + tmp_left_buff[i+1])/2;
                        tmp_right_buff[i] = (tmp_right_buff[i-1] + tmp_right_buff[i+1])/2;
                    }
                }
            }    

            if(looper_location == 0)
            {
                tmp_left_buff[0] = tmp_left_buff[1];
                tmp_right_buff[0] = tmp_right_buff[1];
            }
            else
            {
                old_half_speed[0] = tmp_left_buff[AUDIO_HALF_FRAME_LEN-1];
                old_half_speed[1] = tmp_right_buff[AUDIO_HALF_FRAME_LEN-1];
            }     

            for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
            {
                if(i%2 == 0)
                {
                    tmp = tmp_left_buff[i/2] + looper_audio_buff[i];
                    limit_process(&tmp);
                    looper_audio_buff[i] = tmp_left_buff[i/2];
                    tmp_left_buff[i/2] = tmp;
                }
                else
                {
                    tmp = tmp_right_buff[(i-1)/2] + looper_audio_buff[i];
                    limit_process(&tmp);
                    looper_audio_buff[i] = tmp_right_buff[(i-1)/2];
                    tmp_right_buff[(i-1)/2] = tmp;
                }
            } 

            if(_param.looper_play_order == LOOPER_REVERSE_OFF)
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN/2 ; i++)
                {
                    looper_record_buf[looper_location + i] = tmp_left_buff[i*2];
                }
            }
            else
            {
                for(int i = 0 ; i < AUDIO_HALF_FRAME_LEN/2 ; i++)
                {
                    looper_record_buf[looper_record_len - looper_location - 1 - i] = tmp_left_buff[i*2];
                }
            }

            looper_location += AUDIO_HALF_FRAME_LEN/2;

            if(((looper_record_len - looper_location) <= (4*AUDIO_HALF_FRAME_LEN/2)) && _param.looper_gradual_step == 0)
            {
                _param.looper_gradual_step = 1;
            }
            else if(looper_location >= looper_record_len)
            {
                looper_location = 0;
            }
        }
    }

    if(_param.looper_gradual_step == 3)
    {
        if(looper_next_state == LOOPER_STATE_PLAY)
        {
            _param.looper_state = LOOPER_STATE_PLAY;
        }
        else if(looper_next_state == LOOPER_STATE_STOP) 
        {
            looper_location = 0;
            _param.looper_state = LOOPER_STATE_STOP;
        }
        else if(looper_next_state == LOOPER_STATE_OFF || looper_next_state == LOOPER_STATE_CLEAR)
        {
            looper_location = 0;
            looper_record_len = 0;
            _param.looper_state = LOOPER_STATE_OFF;
            _param.looper_pre_post = looper_next_pre_post;
        }          
    } 
}

static void looper_stop(void)
{    
    if(_param.looper_gradual_step == 3)
    {
        if(looper_next_state == LOOPER_STATE_PLAY)
        {
            looper_location = 0;
            _param.looper_state = LOOPER_STATE_PLAY;
        }
        else if(looper_next_state == LOOPER_STATE_OFF || looper_next_state == LOOPER_STATE_CLEAR)
        {
            looper_location = 0;
            looper_record_len = 0;
            _param.looper_state = LOOPER_STATE_OFF;
            _param.looper_pre_post = looper_next_pre_post;
        }
    }
    memset_words((void *)looper_audio_buff, 0, AUDIO_FRAME_LEN);  
}

static void looper_clear(void)
{
    memset_words((void *)looper_audio_buff, 0, AUDIO_FRAME_LEN);  
}
