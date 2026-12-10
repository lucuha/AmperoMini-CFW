/*
 * 分派 DSP 开机和正常工作状态的进入、退出及周期回调。
 * Dispatches entry, exit and periodic callbacks for the DSP startup and normal operating states.
 */

#include "app_state_machine.h"

const Task1ms_t Task1ms[MAX_STATE_NUM] = {
  PowerOn1ms,
  NULL,
};

const TaskInit_t TaskInit[MAX_STATE_NUM] = {
  PowerOnInit,
  NULL,
};

const TaskDeInit_t TaskDeInit[MAX_STATE_NUM] = {
  PowerOnDeInit,
  NULL,
};

const TaskProcess_t TaskProcess[MAX_STATE_NUM] = {
  PowerOnProcess,
  NULL,
};

static void SetState(uint32_t State);

void NOP(void)
{
	H_Delay(2);
	__NOP();
}

void ProcessInit(void)
{
	{
		SetState(MAX_STATE_NUM);

		StateSele(POWER_ON_STATE);

		if(TaskProcess[HardwareParamter.FunState] != NULL)
			TaskProcess[HardwareParamter.FunState]((void *)(NULL), 0);
	}
}

void GuiProc1ms(void)
{
	static uint32_t last_run_ms=0;
	uint32_t now_ms = GetSysTime();

	if((now_ms - last_run_ms)>=1)
	{
		last_run_ms = now_ms;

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
	{
		return HardwareParamter.PageUpFunState;
	}
}

uint32_t StateSele(uint32_t State)
{
	static int8_t has_entered_state=0;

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

			if((TaskDeInit[HardwareParamter.FunState] != NULL) && (has_entered_state != 0))
			{
				TaskDeInit[HardwareParamter.FunState]();
			}
			else
			{
				has_entered_state = -1;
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

static uint8_t Process(t_msg msg)
{
	if(TaskProcess[HardwareParamter.FunState] != NULL)
		return TaskProcess[HardwareParamter.FunState]((void *)(&msg), 0);
	else
		return 0;
}

int tuner_val,old_tuner_val;

void StateMsgProcess(void)
{
    t_msg msg;

	for(int i=0;i<5;i++)
	{
	}
}
