/*
 * 装载效果算法，按预设顺序处理音频并应用全局均衡。
 * Loads effect algorithms, processes audio in preset order and applies global equalization.
 */

#include "app.h"
#include "audio_profile.h"
#ifdef AMPERO_FLEX_CHAIN
#include "flexible_runtime.h"
#endif
#include "cabinet_ir.h"
#include "namClo.c"

#define ALGOR_FUNC_LOADADDR1     0x000B2000
#define ALGOR_FUNC_LOADADDR2     0x000B3000
#define ALGOR_FUNC_LOADADDR3     0x000B4000
#define ALGOR_FUNC_LOADADDR4     0x000B6000
#define ALGOR_FUNC_LOADADDR5     0x000B7000
#define ALGOR_FUNC_LOADADDR6     0x000B8000
#define ALGOR_FUNC_LOADADDR7     0x000BA000
#define ALGOR_FUNC_LOADADDR8     0x000BC000
#define ALGOR_FUNC_LOADADDR9     0x000C0000

#define PACK_DATA_NUM 256
#define ALL_ALGOR_CODE_LEN (0x200000)

#define ALGORITHM_TEST 0

uint8_t preset_cmd_flag;
uint8_t preset_force_flag;

float old_algor_vol = 0.f;

static const uint32_t algor_load_addr[9] = { ALGOR_FUNC_LOADADDR1,
                                             ALGOR_FUNC_LOADADDR2,
                                             ALGOR_FUNC_LOADADDR3,
                                             ALGOR_FUNC_LOADADDR4,
                                             ALGOR_FUNC_LOADADDR5,
                                             ALGOR_FUNC_LOADADDR6,
                                             ALGOR_FUNC_LOADADDR7,
                                             ALGOR_FUNC_LOADADDR8,
                                             ALGOR_FUNC_LOADADDR9};

float float_audio_buff[AUDIO_FRAME_LEN];
float float_audio_buff_usb[AUDIO_FRAME_LEN];

static float NR_audio_buff[AUDIO_FRAME_LEN];
static float CAB_audio_buff[AUDIO_HALF_FRAME_LEN];

static uint8_t read_algor[PACK_DATA_NUM]; 
static uint8_t read_tmp[16];  

static uint32_t check_sum1 = 0;
static uint32_t check_sum2 = 0;

extern void GlobalEQInit(uint16_t *knob, uint16_t *tapTempo);
extern void GlobalEQProcess(float *data, uint16_t frameSize, uint16_t *knob, uchar *bypassType, uchar *moduleSwitch, uint16_t *tapTempo, uint16_t *extParam);

#if ALGORITHM_TEST == 1
extern void testAlgorithmInit(uint16_t *knob, uint16_t *tapTempo);
extern void testAlgorithmProcess(float *data, uint16_t frameSize, uint16_t *knob, uchar *bypassType, uchar *moduleSwitch, uint16_t *tapTempo, uint16_t *extParam);
#endif

typedef struct GainDetectorParam_
{
	float attackCoeff;
	float releaseCoeff;
} GainDetectorParam;

GainDetectorParam mGainDetector;

#define GAIN_DETECTOR_ATTACK_SECONDS				10e-3f
#define GAIN_DETECTOR_RELEASE_SECONDS			500e-3f

void GainDetectorInit( int32_t sampleRate )
{		
	mGainDetector.attackCoeff   = expf(-2.1972f / (sampleRate * GAIN_DETECTOR_ATTACK_SECONDS));
	mGainDetector.releaseCoeff  = expf(-2.1972f / (sampleRate * GAIN_DETECTOR_RELEASE_SECONDS));
}

void GainDetectorProcess(float *pData, float *gain, int16_t frameSize)
{
    if (frameSize <= 0) return;
    const float attack = mGainDetector.attackCoeff;
    const float release = mGainDetector.releaseCoeff;
    float envelope = *gain;
    for (int i = 0; i < frameSize; ++i) {
        const float magnitude = fabsf(pData[i]);
        const float coeff = envelope < magnitude ? attack : release;
        envelope = magnitude + coeff * (envelope - magnitude);
    }
    *gain = envelope;
}

void int_to_float(float *float_data, int32_t *int_data, int32_t len)
{    
    for(int i = 0 ; i < len ; i++)
    {
        float_data[i] = (float)int_data[i] * RCPUNIT;
    }
}

void flaot_to_int(int32_t *int_data, float *float_data, int32_t len)
{   
    for(int i = 0 ; i < len ; i++)
    {
        int_data[i] = (int32_t)(float_data[i] * UNIT);
    }    
}

void algorithmInit(uint16_t *knob, uint16_t *tapTempo) {
  knob[10] = 0;
}
void algorithmProcess(double *data, uint16_t frameSize, uint16_t *knob, uchar *bypassType, uchar *moduleSwitch, uint16_t *tapTempo, uint16_t *extParam) {
  int i = 0;

  for (i = 0; i < frameSize; i += 2) {
      data[i] = data[i];
      data[i + 1] = data[i + 1];
  }
}

void algorithm_list_load(void)
{    
    uint32_t load_flag = 0;

    for(int i = 0 ; i < ALGOR_MODULE_NUM ; i++)
    {   
        if(algorithm_list[i].algor == algorithm_list[i].tmp_algor)
        {
            load_flag = 1;
        }
        else
        {
            load_flag = 0;
        }

        if(preset_cmd_flag || preset_force_flag)
        {
            load_flag = 0;
        }

        algorithm_list[i].off_on = algorithm_list[i].tmp_off_on;
        algorithm_list[i].algor = algorithm_list[i].tmp_algor;
        algorithm_list[i].process_sequence = algorithm_list[i].tmp_process_sequence;
        for(int j = 0 ; j < ALGOR_PARA_NUM ; j++)
        {
            algorithm_list[i].param_val[j] = algorithm_list[i].tmp_param_val[j];
        }

				uint32_t AlgorType = i;
				uint32_t Algor = algorithm_list[i].algor;

        if(load_flag && (algorithm_list[i].fun_init_addr !=0) && (algorithm_list[i].fun_process_addr != 0))
        {
            if(!((i == ALG_FX1 && Algor >= 55)||(i == ALG_FX2 && Algor >= 55)||(i == ALG_AMP && Algor >= 55)))
            {
                continue;
            }
        }

        if(i == ALG_CAB)
        {
            algorithm_list[i].fun_init = IR_CAB_IR_init;
            algorithm_list[i].fun_process = IR_CAB_IR_process; 
        }
        else
        {    
            AlgorFunctionInit_t AlgorFunctionInit; 
            AlgorFunction_t AlgorFunction;
            AlgorBinCopy(AlgorType, Algor, &AlgorFunctionInit, &AlgorFunction);

            algorithm_list[i].fun_init_addr = (uint32_t)AlgorFunctionInit;
            algorithm_list[i].fun_process_addr = (uint32_t)AlgorFunction;

            if(!algorithm_list[i].fun_init_addr || !algorithm_list[i].fun_process_addr)
            {
                algorithm_list[i].fun_init = NULL;
                algorithm_list[i].fun_process = NULL;
                continue;
            }

            algorithm_list[i].fun_init = (algorithmInit_t)(algorithm_list[i].fun_init_addr);
            algorithm_list[i].fun_process = (algorithmProcess_t)(algorithm_list[i].fun_process_addr);
        }

        if((i == ALG_FX1 && Algor >= 55)||(i == ALG_FX2 && Algor >= 55)||(i == ALG_AMP && Algor >= 55))
        {
            extern uint32_t Clone_Nam_data[2048];
            (algorithm_list[i].fun_init)(algorithm_list[i].param_val, (uint16_t*)Clone_Nam_data); 
        }
        else
        {
            (algorithm_list[i].fun_init)(algorithm_list[i].param_val, (uint16_t*)&_param.tap_tempo); 
        }
    }  

#if ALGORITHM_TEST == 1		
		testAlgorithmInit(algorithm_list[0].param_val, (uint16_t*)&_param.tap_tempo);
#endif

    algorithm_refresh_sequence();
    preset_cmd_flag = 0;
    preset_force_flag = 0;
}

void global_eq_init(void)
{
    _param.global_eq_state = _param.tmp_global_eq_state;
    for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
    {
        _param.global_eq_param[i] = _param.tmp_global_eq_param[i];
    }
    GlobalEQInit(_param.global_eq_param, NULL);
}

void init_algorithm(void)
{
    preset_force_flag = 1;

    for(int i = 0 ; i < ALGOR_MODULE_NUM ; i++)
    {
        algorithm_list[i].algor_type = i;
        algorithm_list[i].algor = 0;
        algorithm_list[i].tmp_algor = 0;
        algorithm_list[i].off_on = 0;
        algorithm_list[i].tmp_off_on = 0;
        algorithm_list[i].process_sequence = i;
        algorithm_list[i].tmp_process_sequence = i;
        for(int j = 0 ; j < ALGOR_PARA_NUM ; j++)
        {
            algorithm_list[i].param_val[j] = 0;
            algorithm_list[i].tmp_param_val[j] = 0;
            algorithm_list[i].ext_param_val[j] = 0;
        }
        algorithm_list[i].bypass_type = 0;
    }

    algorithm_list_load();
    global_eq_init();
    preProcessInit();
    postProcessInit();

    preset_force_flag = 0;
}

/* Build position masks only when a preset or reorder changes. Masks also
 * preserve the legacy behavior for duplicate positions (module index order)
 * and ignore positions outside the chain. */
static uint16_t algorithm_position_mask[ALGOR_MODULE_NUM];

void algorithm_refresh_sequence(void)
{
    memset(algorithm_position_mask, 0, sizeof algorithm_position_mask);
    for (unsigned i = 0; i < ALGOR_MODULE_NUM; ++i) {
        unsigned position = algorithm_list[i].process_sequence;
        if (position < ALGOR_MODULE_NUM)
            algorithm_position_mask[position] |= (uint16_t)(1u << i);
    }
}

static int needs_dry_nr_sidechain(void)
{
    const algorithm_list_struct *nr = &algorithm_list[ALG_NR];
    return nr->off_on && nr->fun_process && nr->algor < STOCK_NR_SIDECHAIN_MODELS;
}

static void run_module(unsigned slot, float *data, uint16_t count)
{
    algorithm_list_struct *alg = &algorithm_list[slot];
    alg->fun_process(data, count, alg->param_val, &alg->bypass_type, &alg->off_on,
                     &_param.tap_tempo, alg->ext_param_val);
}

void algorithm_list_process(float *data, uint16_t frame_size)
{
    uint32_t mode = _param.cab_isolate;
    if (mode != 0 && mode != 1 && mode != 0x100 && mode != 0x101)
        return;

    const int dry_nr = needs_dry_nr_sidechain();
    if (dry_nr)
        for (unsigned i = 0; i < AUDIO_FRAME_LEN; i += 2)
            NR_audio_buff[i] = data[i];

    for (unsigned position = 0; position < ALGOR_MODULE_NUM; ++position) {
        uint32_t mask = algorithm_position_mask[position];
        while (mask) {
            unsigned slot = __builtin_ctz(mask);
            mask &= mask - 1u;
            if (!algorithm_list[slot].fun_process)
                continue;
            if (slot == ALG_NR && dry_nr) {
                for (unsigned i = 0; i < AUDIO_FRAME_LEN; i += 2)
                    data[i + 1] = NR_audio_buff[i];
            } else if (slot == ALG_CAB) {
                if (mode)
                    break;
                for (unsigned i = 0; i < AUDIO_FRAME_LEN; i += 2)
                    data[i] = data[i + 1];
            }
            run_module(slot, data, frame_size);
        }
    }

    if (mode == 1 || mode == 0x100) {
        unsigned dry_channel = (mode == 1);
        for (unsigned i = 0; i < AUDIO_FRAME_LEN; i += 2) {
            unsigned index = i + dry_channel;
            CAB_audio_buff[i / 2] = data[index];
            data[index] = data[i + (1u - dry_channel)];
        }
        if (algorithm_list[ALG_CAB].fun_process)
            run_module(ALG_CAB, data, frame_size);
        for (unsigned i = 0; i < AUDIO_FRAME_LEN; i += 2)
            data[i + dry_channel] = CAB_audio_buff[i / 2];
    }
}

uint32_t error_cnt = 0;

void algorithm_process(int32_t *data)
{
    static float old_pal_vol = 0.f;

    uchar tmp_onoff = 0;
#ifdef AMPERO_FLEX_CHAIN
#ifdef AMPERO_AUDIO_PROFILE
    audio_profile_stage = AUDIO_STAGE_MSG;
#endif
    flex_dsp_apply_live_controls();
#ifdef AMPERO_AUDIO_PROFILE
    audio_profile_stage = AUDIO_STAGE_PRE;
#endif
#endif

    if(_param.output_gradual_step == GRADUAL_STEP_MUTE)
    {
        _param.audio_process_time = 0;
        overload_cnt = 0;
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_trip = 0;
#endif

        if(_param.algorithm_init_flag != 1)
        {
            return;
        }

        _param.algorithm_vol = _param.tmp_algorithm_vol; 
        old_algor_vol = (float)_param.algorithm_vol * D255;
        _param.pal_vol = _param.tmp_pal_vol; 
        old_pal_vol = (float)_param.tmp_pal_vol * D255;

#ifndef AMPERO_FLEX_PRIMARY
        algorithm_list_load();
#endif
#ifdef AMPERO_FLEX_CHAIN
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_stage = AUDIO_STAGE_LOAD;
#endif
        flex_dsp_load_pending();
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_stage = AUDIO_STAGE_PRE;
#endif
#endif
        global_eq_init();
        preProcessInit();
        postProcessInit();

        _param.algorithm_init_flag = 0;
    }
    else
    {
        if (_param.pal_position == 1)
        {
            volume_control_float(data, &old_pal_vol, (float)_param.pal_vol * D255);  
            int_to_float(float_audio_buff, data, AUDIO_FRAME_LEN);
        }
        else
        {
            int_to_float(float_audio_buff, data, AUDIO_FRAME_LEN);
        }
        if(_param.audio_process_time != 1500 )
        {
#ifdef AMPERO_FLEX_PRIMARY
            flex_dsp_process(float_audio_buff, AUDIO_FRAME_LEN);
#else
#ifdef AMPERO_FLEX_CHAIN
            if (!flex_dsp_process(float_audio_buff, AUDIO_FRAME_LEN))
#endif
                algorithm_list_process(float_audio_buff, AUDIO_FRAME_LEN);
#endif
        }
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_stage = AUDIO_STAGE_POST;
        AUDIO_TRIP_MARK(FLEX_TIME_POST);
#endif

        tmp_onoff = (uchar)_param.global_eq_state;
        GlobalEQProcess(float_audio_buff, AUDIO_FRAME_LEN, _param.global_eq_param, NULL, &tmp_onoff, NULL, NULL);

        float data_l, data_r;
        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i+=2)
        {
            data_l = float_audio_buff[i] * old_algor_vol * old_pal_vol;
            data_r = float_audio_buff[i+1] * old_algor_vol * old_pal_vol;

            gain_detector[1][i/2] += data_l;
            gain_detector[2][i/2] += data_r;

            usb_wet_audio_buff[i] = (int32_t)(data_l * UNIT);
            usb_wet_audio_buff[i+1] = (int32_t)(data_r * UNIT);
        }

        postProcess(float_audio_buff,AUDIO_FRAME_LEN);

        for(int i = 0 ; i < AUDIO_FRAME_LEN ; i++)
        { 
            if(isnan(float_audio_buff[i]))
            {
                error_cnt++;

                break;
            }
        }

        flaot_to_int(wet_audio_buff, float_audio_buff, AUDIO_FRAME_LEN);

        volume_control_float(wet_audio_buff, &old_algor_vol, (float)_param.algorithm_vol * D255);

        if (_param.pal_position == 0)
        {
            volume_control_float(wet_audio_buff, &old_pal_vol, (float)_param.pal_vol * D255);  
        }
    }
}
