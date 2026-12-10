/*
 * 切换 MCU 界面状态，并将定时、按键和触摸事件分派给当前页面。
 * Switches MCU screen states and dispatches timer, key and touch events to the active screen.
 */

#include "app_state_machine.h"

#include "config.h"
#include "app_message.h"
#include "adc_sampling.h"
#include "key.h"
#include "time.h"
#include "audio.h"
#include "GUI.h"

#include "power_on_screen.h"
#include "preset_edit_screen.h"
#include "preset_save_screen.h"
#include "tuner_screen.h"
#include "looper_screen.h"
#include "ctrl_exp_settings.h"
#include "global_settings.h"
#include "factory_reset_screen.h"
#include "exp_calibration.h"
#include "lock_screen.h"

const Task1ms_t Task1ms[MAX_STATE_NUM] = {
	PowerOn1ms,
	NormalWorking1ms,
	EdatWork1ms,
	SaveWork1ms,
	TunerWork1ms,
	DrumWork1ms,
	LoopWork1ms,
	CTRL_EXP_Set1ms,
	GlobalWork1ms,
	FactoryReset1ms,
	EXP_Calibration1ms,
	MP100Test1ms,
	NULL,
	Locked1ms,
};
const uint8_t TIMEBASE_SELECT[MAX_STATE_NUM] = 
{
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
	TIMEBASE_1MS,
};

const TaskInit_t TaskInit[MAX_STATE_NUM] = {
	PowerOnInit,
	NormalWorkingInit,
	EdatWorkInit,
	SaveWorkInit,
	TunerWorkInit,
	DrumWorkInit,
	LoopWorkInit,
	CTRL_EXP_SetInit,
	GlobalWorkInit,
	FactoryResetInit,
	EXP_CalibrationInit,
	MP100TestInit,
	NULL,
	LockedInit,
};

const TaskDeInit_t TaskDeInit[MAX_STATE_NUM] = {
	PowerOnDeInit,
	NormalWorkingDeInit,
	EdatWorkDeInit,
	SaveWorkDeInit,
	TunerWorkDeInit,
	DrumWorkDeInit,
	LoopWorkDeInit,
	CTRL_EXP_SetDeInit,
	GlobalWorkDeInit,
	FactoryResetDeInit,
	EXP_CalibrationDeInit,
	MP100TestDeInit,
	NULL,
	LockedDeInit,
};

const TaskProcess_t TaskProcess[MAX_STATE_NUM] = {
	PowerOnProcess,
	NormalWorkingProcess,
	EdatWorkProcess,
	SaveWorkProcess,
	TunerWorkProcess,
	DrumWorkProcess,
	LoopWorkProcess,
	CTRL_EXP_SetProcess,
	GlobalWorkProcess,
	FactoryResetProcess,
	EXP_CalibrationProcess,
	MP100TestProcess,
	NULL,
	LockedProcess,
};

static void SetState(uint32_t State);

void NOP(void)
{
	H_Delay(2);
	__NOP();
}

void ProcessInit(void)
{
	uint32_t state;

	if(GetKeyLevel(KEY_FS_ID_1) == get_key_pressed_level(KEY_FS_ID_1) && GetKeyLevel(KEY_FS_ID_2) == get_key_pressed_level(KEY_FS_ID_2))
	{
		state = MP100_TEST_STATE;
	}
	else
	{
		state = NORMAL_WORKING_STATE;
	}

	SetState(MAX_STATE_NUM);

	if (NORMAL_WORKING_STATE == state)
	{
		StateSele(POWER_ON_STATE);
	}

	MsgInit();
	TouchProcMsgInit();

	StateSele(state);
}

void GuiProc1ms(void)
{
	static uint32_t OldTime=0;
	uint8_t timebase = 0;
	uint32_t NewTime = GetSysTime();
	timebase = TIMEBASE_SELECT[HardwareParamter.FunState];

	if((NewTime - OldTime) >= timebase)
	{
		OldTime = NewTime;

		if(Task1ms[HardwareParamter.FunState] != NULL)
			Task1ms[HardwareParamter.FunState]();
	}
}

uint32_t GetState(void)
{
	return HardwareParamter.FunState;
}

static void SetState(uint32_t State)
{
	HardwareParamter.FunState = State;
}

uint32_t GetPageUpState(void)
{
	if(HardwareParamter.PageUpFunState == LOCKED_STATE)
	{
		return NORMAL_WORKING_STATE;
	}
	else
	{
		return HardwareParamter.PageUpFunState;
	}
}

uint32_t StateSele(uint32_t State)
{
	static int8_t flag=0;
	uint16_t PreBankVal;

	GetPreBankVal(&PreBankVal);	
	if(PreBankVal != GetBankNum())
	{
		PreBankVal  = GetBankNum();
		SetPreBankVal(PreBankVal);	
	}
	if(State<MAX_STATE_NUM)
	{
		if(State == GetState())
		{
			return 1;
		}
		else
		{
			if(TaskInit[State] == NULL ||
				Task1ms[State] == NULL ||
				TaskDeInit[State] == NULL ||
				TaskProcess[State] == NULL )
				return 1;

			if(flag != 0 && HardwareParamter.FunState < MAX_STATE_NUM && TaskDeInit[HardwareParamter.FunState] != NULL)
			{
				TaskDeInit[HardwareParamter.FunState]();
			}
			else
			{
				flag = -1;
			}

			if(TaskInit[State] != NULL)
				TaskInit[State]();

			HardwareParamter.PageUpFunState = GetState();

			SetState(State);

			return 0;
		}
	}
	else
	{
		return 1;
	}
}

uint16_t ADC_Val_temp1 = 0;
uint16_t ADC_Val_temp2 = 0;

uint8_t Process(t_msg msg)
{
	uint16_t Backlight;
	GetLCDBacklight(&Backlight);
	HardwareParamter.sleep_time_cnt = 0;
	if (Backlight == 0)
	{
		SetLCDBacklight(1);
		if (msg.u64.type == TOUCH_TYPE)
		{
			return 0;
		}
	}

	if (TaskProcess[HardwareParamter.FunState] != NULL)
		return TaskProcess[HardwareParamter.FunState]((void *)(&msg), 0);
	else
		return 0;
}

static uint16_t ADC_Pre[AD_CNT] = {
		0xffff,
		0xffff,
		0xffff,
};

void ADC_SendMsg(void)
{
	int i;
	uint16_t ADC_Val;
	uint64_t msg64 = 0;
	uint16_t external_device;
    uint8_t ADC_CNT_NUM;

	GetEXP2ConnectType(&external_device);

	if (GetState() == MP100_TEST_STATE)
	{
		ADC_CNT_NUM = AD_CNT;
	}
	else
	{
		ADC_CNT_NUM = (external_device == 0) ? AD_CNT : (AD_CNT - 1);
	}

	for (i = 1; i < ADC_CNT_NUM; i++)
	{
		ADC_Val = GetADVal(i);

		if (ADC_Pre[i] != ADC_Val)
		{
			ADC_Pre[i] = ADC_Val;
			msg64 = drv_packed(ADC_TYPE, i, 0, ADC_Val, 0);
			WriteMsg(msg64);
		}
	}
}

void ADC_Porcess_Data_Init(void)
{
	int i;
	uint16_t ADC_Val;

	for (i = 1; i < AD_CNT; i++)
	{
		ADC_Val = GetADVal(i);
		if (ADC_Pre[i] != ADC_Val)
		{
			ADC_Pre[i] = ADC_Val;
		}
	}
}

void StateMsgProcess(void)
{
    t_msg msg;
	uint8_t cnt1 = 32;
	uint8_t cnt2 = 32;

	while(cnt1--)
	{
		if((msg.msg64 = ReadMsg()) != 0)
		{
			Process(msg);
		}
		else
		{
			break;
		}
	}

	while(cnt2--)
	{
		if(((msg.msg64 = TouchProcReadMsg()) != 0) &&
			(GetTouchLockState() == 0))
		{
			Process(msg);
		}
		else
		{
			break;
		}
	}
}

void StateMsgProcess1(void)
{
	uint32_t State;
	uint64_t msg;

	State = GetState();
	State++;
	if (State > EXP_CALIBRATION_STATE)
	{
		State = 1;
	}

		StateSele(State);

	for (int i = 0; i < 2; i++)
	{
		if (TaskProcess[HardwareParamter.FunState] != NULL)
			TaskProcess[HardwareParamter.FunState]((void *)(&msg), 0);
		else
			;

		GUI_Exec();
		H_Delay(30);
	}
}

void StateMsgProcess2(uint32_t State)
{
	uint64_t msg;

	StateSele(State);

	if (TaskProcess[HardwareParamter.FunState] != NULL)
		TaskProcess[HardwareParamter.FunState]((void *)(&msg), 0);
	else
		;

	Task1ms[State]();

	GUI_Exec();
	H_Delay(1);
}

void StateMsgProcess3(uint32_t State)
{
	uint64_t msg;

	while (1)
	{
		TaskInit[State]();

		for (int i = 0; i < 2; i++)
		{
			TaskProcess[State]((void *)(&msg), 0);

			Task1ms[State]();

			GUI_Exec();
			H_Delay(1);
		}

		TaskDeInit[State]();
	}
}

uint8_t add_sub_cnt_value = 1;

uint8_t get_cnt_value(void)
{
	return add_sub_cnt_value;
}

void set_cnt_value(uint8_t value)
{
	add_sub_cnt_value = value;
}
