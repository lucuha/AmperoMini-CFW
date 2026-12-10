/*
 * 按效果类型查询参数属性，并将参数值转换为界面显示文本。
 * Looks up parameter metadata by effect type and formats parameter values for display.
 */

#define APP_ASSERT_FILE "..\\..\\Drivers\\audio\\algorithmParaNameConstData.c"
#include "algorithmParaNameConstData.h"
#include "custom_effects.h"
uint32_t a=0;
uint16_t b1 =0;
const uint16_t algorithmParaAlgorCun[MAX_ALGOR_NUM] ={
	FX1_ALGOR_AMOUNT,FX2_DRV_ALGOR_AMOUNT,AMP_ALGOR_AMOUNT,	
	NR_ALGOR_AMOUNT,IR_CAB_ALGOR_AMOUNT	,EQ_ALGOR_AMOUNT,		
	FX3_MOD_ALGOR_AMOUNT,DLY_ALGOR_AMOUNT,	REVB_ALGOR_AMOUNT,	
	DRUM_ALGOR_AMOUNT,	LOOP_ALGOR_AMOUNT,	Tuner_ALGOR_AMOUNT,	
};

static uint16_t MCUParaValToADSPParaVal_GetSync(uint16_t temp)
{
	switch(temp)
	{
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(0 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(1 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(2 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(3 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(4 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(5 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(6 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(7 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
			return (uint16_t)(4-1);
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(8&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(10&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(13&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
			return (uint16_t)(6-1);
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(11&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(12&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(14&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(15&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
			return (uint16_t)(7-1);
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(16&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
			return (uint16_t)(10-1);
		default:
			return 0;
	}
}
uint16_t MCUParaValToADSPParaVal(uint16_t algorType, 
								uint16_t algor, 
								uint8_t ParaNum, 
								uint16_t val)
{
	if (CustomEffectFind(algorType, algor) != NULL)
		return val;
#line 55
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
	_assert_(ParaNum <= GetPareNum(algorType, algor));
#line 55
	uint16_t temp = 0;	
	uint16_t para;

	uint16_t Flag = ((((uint16_t)(algorType&0x000F))<<12) | 
					 (((uint16_t)(algor&0x00FF))<<4) | 
					 ((uint16_t)(ParaNum&0x000F)));
	switch(Flag)
	{
		case ((((uint16_t)(EQ_ALGOR_NUM&0x000F))<<12) | 
			  (((uint16_t)(4&0x00FF))<<4) | 
			  ((uint16_t)(((1-1)&0x000F)))):
			para = ((400-50)*val)/35 + 50;
			break;
		case ((((uint16_t)(EQ_ALGOR_NUM&0x000F))<<12) | 
			  (((uint16_t)(4&0x00FF))<<4) | 
			  ((uint16_t)(((2-1)&0x000F)))):
			para = ((100-1)*val)/99 + 1;
			break;
		case ((((uint16_t)(EQ_ALGOR_NUM&0x000F))<<12) | 
			  (((uint16_t)(4&0x00FF))<<4) | 
			  ((uint16_t)(((4-1)&0x000F)))):
		    if(val <= 80)
				{
					if(val == 80)
					{
						para = 1000;
					}
				  else
					{
					para = ((990-200)/79)*val+200;
					}
			  }
				else if(val>=81 && val <= 100)
				{
				  para = 100*val+(2000-90*100);
				}
		  b1 = para;
			a= val;
			break;
		case ((((uint16_t)(EQ_ALGOR_NUM&0x000F))<<12) | 
			  (((uint16_t)(4&0x00FF))<<4) | 
			  ((uint16_t)(((7-1)&0x000F)))):
			para = ((10000-1000)*val)/90 + 1000;
			break;
		case ((((uint16_t)(EQ_ALGOR_NUM&0x000F))<<12) | 
			  (((uint16_t)(4&0x00FF))<<4) | 
			  ((uint16_t)(((10-1)&0x000F)))):
			para = ((16000-5000)*val)/110 + 5000;
			break;
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(0 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(1 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(2 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(3 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(4 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(5 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(6 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(7 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(8 &0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(10&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(11&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(12&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(14&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(15&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
		case ((((uint16_t)(DLY_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(16&0x00FF))<<4) | ((uint16_t)(((3-1)&0x000F)))):
			temp = MCUParaValToADSPParaVal_GetSync(Flag);
			GetPara(algorType, algor, temp, &para);
			if(para == 0)
				para = ((4000-20)*val)/3980 + 20;
			else
				para = val;
			break;
		case ((((uint16_t)(FX1_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(FX1_TYPE_Sweller&0x00FF))<<4) | ((uint16_t)(((1-1)&0x000F)))):
		case ((((uint16_t)(FX2_DRV_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(FX2_TYPE_Sweller&0x00FF))<<4) | ((uint16_t)(((1-1)&0x000F)))):
		case ((((uint16_t)(FX3_MOD_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(FX3_TYPE_Sweller&0x00FF))<<4) | ((uint16_t)(((1-1)&0x000F)))):
			para = ((4000-80)*val)/3920 + 80;
			break;
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(0&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(1&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(2&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(3&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(4&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(5&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(6&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(7&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(8&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(9&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(10&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(11&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(12&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(13&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(14&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(15&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(16&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(17&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(18&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(19&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(20&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(21&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(22&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(23&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(24&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(25&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(26&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(27&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(28&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(29&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(30&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(31&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(32&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(33&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(34&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(35&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(36&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(37&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(38&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(39&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(40&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(41&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(42&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(43&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(44&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(45&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(46&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(47&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(48&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(49&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(50&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(51&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(52&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(53&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(54&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(55&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(56&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(57&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(58&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(59&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(60&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(61&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(62&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(63&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(64&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(65&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(66&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(67&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(68&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(69&0x00FF))<<4) | ((uint16_t)(((6-1)&0x000F)))):
			para = ((2000-19)*val)/1981 + 19;
			break;
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(0&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(1&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(2&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(3&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(4&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(5&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(6&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(7&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(8&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(9&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(10&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(11&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(12&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(13&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(14&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(15&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(16&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(17&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(18&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(19&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(20&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(21&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(22&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(23&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(24&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(25&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(26&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(27&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(28&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(29&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(30&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(31&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(32&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(33&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(34&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(35&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(36&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(37&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(38&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(39&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(40&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(41&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(42&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(43&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(44&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(45&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(46&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(47&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(48&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(49&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(50&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(51&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(52&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(53&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(54&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(55&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(56&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(57&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(58&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(59&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(60&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(61&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(62&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(63&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(64&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(65&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(66&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(67&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(68&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		case ((((uint16_t)(IR_CAB_ALGOR_NUM&0x000F))<<12) | (((uint16_t)(69&0x00FF))<<4) | ((uint16_t)(((7-1)&0x000F)))):
		if(val==1801)
			{			
				para = 20001;
			}
		else  
			{
				para = val*10 + 2000;
			}

			break;		
		default:
			if(GetParaMaxVal(algorType, algor, ParaNum)==100)
			{
				para = (val*255)/100;
			}
			else
			{
				para = val;
			}
			break;
	}
	return para;
}

typedef const uint8_t *(*GetParaName_t)(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
const GetParaName_t GetParaNameTab[]={
	GetParaNameFX1,
	GetParaNameFX2,
	GetParaNameAMP,
	GetParaNameNR,
	GetParaNameIR_CAB,
	GetParaNameEQ,
	GetParaNameFX3_MOD,
	GetParaNameDLY,
	GetParaNameREVB,
};

const uint8_t *GetParaName(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return CustomEffectParamName(ce, ParaNum);
#line 335
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
	_assert_(ParaNum <= GetPareNum(algorType, algor));
#line 317

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetParaNameTab[algorType](algorType, algor, ParaNum);
	else
		return  (const uint8_t *)"NULL";
}

typedef uint8_t (*GetPareNum_t)(uint16_t algorType, uint16_t algor);
const GetPareNum_t GetPareNumTab[]={
	GetPareNumFX1,
	GetPareNumFX2,
	GetPareNumAMP,
	GetPareNumNR,
	GetPareNumIR_CAB,
	GetPareNumEQ,
	GetPareNumFX3_MOD,
	GetPareNumDLY,
	GetPareNumREVB,
};

uint8_t GetPareNum(uint16_t algorType, uint16_t algor)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return ce->paramCount;
#line 394
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
#line 343

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetPareNumTab[algorType](algorType, algor);
	else
		return 0;
}

typedef uint8_t *(*GetParaValDisplay_t)(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
const GetParaValDisplay_t GetParaValDisplayTab[]={
	GetParaValDisplayFX1,
	GetParaValDisplayFX2,
	GetParaValDisplayAMP,
	GetParaValDisplayNR,
	GetParaValDisplayIR_CAB,
	GetParaValDisplayEQ,
	GetParaValDisplayFX3_MOD,
	GetParaValDisplayDLY,
	GetParaValDisplayREVB,
};

uint8_t paraName[32];
const uint8_t *GetParaValDisplay(uint16_t algorType, 
								uint16_t algor, 
								uint8_t ParaNum, 
								uint32_t val)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return CustomEffectParamDisplay(ce, ParaNum, val);
#line 457
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
	_assert_(ParaNum <= GetPareNum(algorType, algor));
#line 374

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetParaValDisplayTab[algorType](algorType, algor, ParaNum, val);
	else
		return (const uint8_t *)"NULL";
}

typedef uint32_t (*GetParaMainVal_t)(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
const GetParaMainVal_t GetParaMainValTab[]={
	GetParaMainValFX1,
	GetParaMainValFX2,
	GetParaMainValAMP,
	GetParaMainValNR,
	GetParaMainValIR_CAB,
	GetParaMainValEQ,
	GetParaMainValFX3_MOD,
	GetParaMainValDLY,
	GetParaMainValREVB,
};

uint32_t GetParaMainVal(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if (CustomEffectFind(algorType, algor) != NULL)
		return 0;
#line 516
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
	_assert_(ParaNum <= GetPareNum(algorType, algor));
#line 401

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetParaMainValTab[algorType](algorType, algor, ParaNum);
	else
		return 0;
}

typedef uint32_t (*GetParaMaxVal_t)(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
const GetParaMaxVal_t GetParaMaxValTab[]={
	GetParaMaxValFX1,
	GetParaMaxValFX2,
	GetParaMaxValAMP,
	GetParaMaxValNR,
	GetParaMaxValIR_CAB,
	GetParaMaxValEQ,
	GetParaMaxValFX3_MOD,
	GetParaMaxValDLY,
	GetParaMaxValREVB,
};

uint32_t GetParaMaxVal(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return CustomEffectParamMax(ce, ParaNum);
#line 574
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
	_assert_(ParaNum <= GetPareNum(algorType, algor));
#line 428

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetParaMaxValTab[algorType](algorType, algor, ParaNum);
	else
		return 0;
}

typedef const uint8_t * (*GetAlgorName_t)(uint16_t algorType, uint16_t algor);
const GetAlgorName_t GetAlgorNameTab[]={
	GetAlgorNameFX1,
	GetAlgorNameFX2,
	GetAlgorNameAMP,
	GetAlgorNameNR,
	GetAlgorNameIR_CAB,
	GetAlgorNameEQ,
	GetAlgorNameFX3_MOD,
	GetAlgorNameDLY,
	GetAlgorNameREVB,
};

const uint8_t *GetAlgorName(uint16_t algorType, uint16_t algor)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return (const uint8_t *)ce->name;
#line 631
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun[algorType]);
#line 454

	if(algorType >= FX1_ALGOR_NUM&& algorType<=REVB_ALGOR_NUM)
		return GetAlgorNameTab[algorType](algorType, algor);
	else
		return  (const uint8_t *)(NULL);
}

const uint8_t * const DrumName[DRUM_MAX_NUM] = {
	(uint8_t *)"8-Beat 1",
	(uint8_t *)"8-Beat 2",
	(uint8_t *)"8-Beat 3",
	(uint8_t *)"8-Beat 4",
	(uint8_t *)"8-Beat 5",
	(uint8_t *)"8-Beat 6",
	(uint8_t *)"8-Beat 7",
	(uint8_t *)"8-Beat 8",
	(uint8_t *)"8-Beat 9",
	(uint8_t *)"8-Beat 10",
	(uint8_t *)"16-Beat 1",
	(uint8_t *)"16-Beat 2",
	(uint8_t *)"16-Beat 3",
	(uint8_t *)"16-Beat 4",
	(uint8_t *)"16-Beat 5",
	(uint8_t *)"16-Beat 6",
	(uint8_t *)"16-Beat 7",
	(uint8_t *)"16-Beat 8",
	(uint8_t *)"16-Beat 9",
	(uint8_t *)"16-Beat 10",
	(uint8_t *)"4-Beat 1",
	(uint8_t *)"4-Beat 2",
	(uint8_t *)"4-Beat 3",
	(uint8_t *)"4-Beat 4",
	(uint8_t *)"4-Beat 5",
	(uint8_t *)"4-Beat 6",
	(uint8_t *)"4-Beat 7",
	(uint8_t *)"4-Beat 8",
	(uint8_t *)"4-Beat 9",
	(uint8_t *)"4-Beat 10",
	(uint8_t *)"Roots",
	(uint8_t *)"Classic Rock",
	(uint8_t *)"Pop Rock",
	(uint8_t *)"Slow Rock",
	(uint8_t *)"Rock Shuffle",
	(uint8_t *)"Rock Ballad",
	(uint8_t *)"Punk",
	(uint8_t *)"New Wave",
	(uint8_t *)"Hard Rock",
	(uint8_t *)"Modern Metal",
	(uint8_t *)"Funk",
	(uint8_t *)"Funk Rock",
	(uint8_t *)"Electro Funk",
	(uint8_t *)"Soul",
	(uint8_t *)"R&B",
	(uint8_t *)"Jazz",
	(uint8_t *)"Big Band",
	(uint8_t *)"Fusion",
	(uint8_t *)"Swing",
	(uint8_t *)"Dixieland",
	(uint8_t *)"Blues",
	(uint8_t *)"Country",
	(uint8_t *)"Folk",
	(uint8_t *)"Rockabilly",
	(uint8_t *)"Bluegrass",
	(uint8_t *)"Bossa nova",
	(uint8_t *)"Rumba",
	(uint8_t *)"Samba",
	(uint8_t *)"Cha Cha",
	(uint8_t *)"Tango",
	(uint8_t *)"Reggae",
	(uint8_t *)"Beguine",
	(uint8_t *)"Latin Pop",
	(uint8_t *)"Latin Rock",
	(uint8_t *)"Latin Dance",
	(uint8_t *)"Hip Hop",
	(uint8_t *)"Trip Hop",
	(uint8_t *)"Techno",
	(uint8_t *)"Break Beat",
	(uint8_t *)"Drum n' Bass",
	(uint8_t *)"Waltz",
	(uint8_t *)"Polka",
	(uint8_t *)"March",
	(uint8_t *)"6/8 March",
	(uint8_t *)"Army March",
	(uint8_t *)"Mazurka",
	(uint8_t *)"Musette",
	(uint8_t *)"Ska",
	(uint8_t *)"New Age",
	(uint8_t *)"World",
	(uint8_t *)"3/4 Beat1",
	(uint8_t *)"3/4 Beat2",
	(uint8_t *)"6/8 Beat1",
	(uint8_t *)"6/8 Beat2",
	(uint8_t *)"5/4 Beat",
	(uint8_t *)"6/4 Beat",
	(uint8_t *)"7/4 Beat",
	(uint8_t *)"9/8 Beat",
	(uint8_t *)"10/8 Beat",
	(uint8_t *)"11/8 Beat",
	(uint8_t *)"Metronome 1/4",
	(uint8_t *)"Metronome 2/4",
	(uint8_t *)"Metronome 3/4",
	(uint8_t *)"Metronome 4/4",
	(uint8_t *)"Metronome 5/4",
	(uint8_t *)"Metronome 6/4",
	(uint8_t *)"Metronome 7/4",
	(uint8_t *)"Metronome 6/8",
	(uint8_t *)"Metronome 7/8",
	(uint8_t *)"Metronome 9/8",
};

const uint8_t *GetDrumName(uint16_t DrumType)
{
#line 806
	_assert_(DrumType < DRUM_MAX_NUM);
#line 569

	return DrumName[DrumType];
}
const uint16_t DefaultDrumBpm[DRUM_MAX_NUM] = {
	120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,
	120,120,120,120,120,140,120,120,120,120,120,120,120,120,210,120,
	120,72,120,66,180,120,135,120,108,114,108,105,100,75,180,120,
	144,240,80,114,138,180,132,120,114,108,126,120,90,120,108,120,
	126,84,84,132,128,174,174,120,120,180,120,150,192,144,90,108,
	120,120,120,120,156,125,144,120,120,120,120,120,120,120,120,120,
	120,120,120,120,
};

uint8_t GetDefaultDrumBpm(uint16_t DrumType)
{
#line 830
	_assert_(DrumType < DRUM_MAX_NUM);
#line 587

	return DefaultDrumBpm[DrumType];
}

uint8_t JudgeStr(uint8_t *Str1, uint8_t *str2);

uint8_t JudgeSync(uint16_t algorType, uint16_t algor)
{
	if (CustomEffectFind(algorType, algor) != NULL)
		return 0xff;
	const uint8_t *ParaName;
	uint32_t ParaNum = GetPareNum(algorType, algor);

	for(int i=0;i<ParaNum;i++)
	{
		ParaName = GetParaName(algorType, algor, i);

		if(JudgeStr((uint8_t *)"Sync", (uint8_t *)ParaName) == 1)
			return i;
	}

	return 0xff;
}

uint8_t JudgeStr(uint8_t *Str1, uint8_t *str2)
{
	uint8_t StrCun1=0;
	uint8_t StrCun2=0;

	while(Str1[StrCun1])
	{
		if(Str1[StrCun1] != str2[StrCun1])
			return 0;
		StrCun1++;
	}
	while(str2[StrCun2])
	{
		StrCun2++;
	}
	if(StrCun1 != StrCun2)
		return 0;

	return 1;
}

void StrCopy(uint8_t *TargetStr, uint8_t* sourceStr)
{
	uint32_t i = 0;

	while(sourceStr[i])
	{
		TargetStr[i] = sourceStr[i];
		i++;
		if(i>=32)
			break;
	}
	TargetStr[i] = sourceStr[i];
}

void ValToStr1(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	if(val != 0)
	{
		buff[inx] = '+';
		inx++;
	}
	if((val/10) == 0)
	{
		buff[inx] = '0' + (val%10);
		inx++;
	}
	else
	{
		buff[inx] = '0' + (val/10);
		inx++;	
		buff[inx] = '0' + (val%10);
		inx++;				
	}
	buff[inx] = '\0';	
}

void ValToStr2(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	if(val != 0)
	{
		buff[inx] = '-';
		inx++;
	}
	if((val/10) == 0)
	{
		buff[inx] = '0' + (val%10);
		inx++;
	}
	else
	{
		buff[inx] = '0' + (val/10);
		inx++;	
		buff[inx] = '0' + (val%10);
		inx++;				
	}
	buff[inx] = '\0';
}

void ValToStr3(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	if(val>=0 && val <=49)
	{
		buff[inx] = '-';
		inx++;
		val = 50-(val);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = '\0';
	}
	else if(val == 50)
	{
		StrCopy(buff, (uint8_t*)"0");
	}
	else if(val>=51 && val<=100)
	{
		buff[inx] = '+';
		inx++;
		val = (val - 50);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = '\0';
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");	
}

void ValToStr4(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val == 0)
	{
		StrCopy(buff, (uint8_t*)"Off");
	}
	else if(val>=1 && val<100)
	{
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = '\0';
	}
	else
	{
		StrCopy(buff, (uint8_t*)"100");	
	}
}

void ValToStr5(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	if(val>=0 && val <=49)
	{
		buff[inx] = '-';
		inx++;
		val = 50-(val+0);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = ' ';inx++;	
		buff[inx] = 'C';inx++;	
		buff[inx] = 'e';inx++;	
		buff[inx] = 'n';inx++;	
		buff[inx] = 't';inx++;	
		buff[inx] = 's';inx++;	
		buff[inx] = '\0';
	}
	else if(val == 50)
	{
		buff[inx] = '0';inx++;	
		buff[inx] = ' ';inx++;	
		buff[inx] = 'C';inx++;	
		buff[inx] = 'e';inx++;	
		buff[inx] = 'n';inx++;	
		buff[inx] = 't';inx++;	
		buff[inx] = 's';inx++;	
		buff[inx] = '\0';
	}
	else if(val>=51 && val<=100)
	{
		buff[inx] = '+';
		inx++;
		val = (val - 50);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = ' ';inx++;	
		buff[inx] = 'C';inx++;	
		buff[inx] = 'e';inx++;	
		buff[inx] = 'n';inx++;	
		buff[inx] = 't';inx++;	
		buff[inx] = 's';inx++;	
		buff[inx] = '\0';
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");	
}

void ValToStr6(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val == 0)
	{
		StrCopy(buff, (uint8_t*)"0");
	}
	else if(val>=1 && val<100)
	{
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);
			inx++;	
			buff[inx] = '0' + (val%10);
			inx++;				
		}
		buff[inx] = '\0';
	}
	else
	{
		StrCopy(buff, (uint8_t*)"100");	
	}
}

void ValtoStr7(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	val = (10*val+50);
	if(val<100)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;
		buff[inx] = '\0';inx++;
	}
	else if(val>=100 && val <= 400)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;
		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, "NUL");
}

void ValtoStr8(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val <= 80)
	{
		if(val == 80)
		{
			StrCopy(buff, "1kHz");
		}
		else
		{
			val = ((990-200)/79)*val+200;
			buff[inx] = (val/100) + '0';inx++;
			buff[inx] = ((val%100)/10) + '0';inx++;
			buff[inx] = (val%10) + '0';inx++;

			buff[inx] = 'H';inx++;
			buff[inx] = 'z';inx++;
			buff[inx] = '\0';inx++;
		}
	}
	else if(val>=81 && val <= 100)
	{
		val = (uint32_t)(((int32_t)(100*val))+((int32_t)(2000-90*100)));
		val /= 100;

		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = '.';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'k';inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;
		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, "NUL");
}

void ValtoStr9(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val <= 90)
	{
		val = ((10000-1000)/90)*val + 1000;
		val /= 100;

		if(val >= 100)
		{
			buff[inx] = (val/100) + '0';inx++;
			buff[inx] = ((val%100)/10) + '0';inx++;

			buff[inx] = '.';inx++;
			buff[inx] = (val%10) + '0';inx++;
		}
		else
		{
			buff[inx] = (val/10) + '0';inx++;

			buff[inx] = '.';inx++;
			buff[inx] = (val%10) + '0';inx++;
		}
		buff[inx] = 'k';inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;
		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, "NUL");
}

void ValtoStr10(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val <= 130)
	{
		val = ((16000-5000)/110)*val + 5000;
		val /= 100;

		if(val >= 100)
		{
			buff[inx] = (val/100) + '0';inx++;
			buff[inx] = ((val%100)/10) + '0';inx++;

			buff[inx] = '.';inx++;
			buff[inx] = (val%10) + '0';inx++;
		}
		else
		{
			buff[inx] = (val/10) + '0';inx++;

			buff[inx] = '.';inx++;
			buff[inx] = (val%10) + '0';inx++;
		}

		buff[inx] = 'k';inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;
		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, "NUL");
}

void ValtoStr11(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val>=0 && val <= 99)
	{
		val += 1;
		if(val >= 1 && val <= 9)
		{
			buff[inx] = '0';inx++;
			buff[inx] = '.';inx++;
			buff[inx] = '0' + val;inx++;
			buff[inx] = '\0';inx++;
		}
		else if(val >= 10 && val <= 99)
		{
			buff[inx] = '0' + (val/10);inx++;
			buff[inx] = '.';inx++;
			buff[inx] = '0' + (val%10);inx++;
			buff[inx] = '\0';inx++;
		}
		else if(val == 100)
		{
			StrCopy(buff, "10");
		}
		else
			StrCopy(buff, "NUL");
	}
	else
		StrCopy(buff, "NUL");
}

void ValtoStr12(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	if(val>=0 && val <=11)
	{
		buff[inx] = '-';inx++;
		val = 12-(val);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);inx++;	
			buff[inx] = '0' + (val%10);inx++;		
		}
		buff[inx] = ' '; inx++;
		buff[inx] = 'd'; inx++;
		buff[inx] = 'B'; inx++;

		buff[inx] = '\0';inx++;	
	}
	else if(val == 12)
	{
		StrCopy(buff, (uint8_t*)"0 dB");
	}
	else if(val>=13 && val<=24)
	{
		buff[inx] = '+';inx++;
		val = (val - 12);
		if((val/10) == 0)
		{
			buff[inx] = '0' + (val%10);inx++;
		}
		else
		{
			buff[inx] = '0' + (val/10);inx++;	
			buff[inx] = '0' + (val%10);inx++;				
		}
		buff[inx] = ' '; inx++;
		buff[inx] = 'd'; inx++;
		buff[inx] = 'B'; inx++;

		buff[inx] = '\0';inx++;	
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr13(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	val += 20;
	if(val>=20 && val <= 99)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=100 && val <=999)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=1000 && val <=4000)
	{
		buff[inx] = (val/1000) + '0';inx++;
		buff[inx] = ((val%1000)/100) + '0';inx++;
		buff[inx] = (((val%1000)%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr14(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	val += 20;
	if(val>=20 && val <= 99)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=100 && val <=300)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr15(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	if(val <= 9)
	{
		buff[inx] = val + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val>=10 && val <= 99)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val ==100)
	{
		StrCopy(buff, (uint8_t*)"100ms");
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr16(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	if(val == 200)
	{
		buff[inx] = 'O';inx++;
		buff[inx] = 'f';inx++;
		buff[inx] = 'f';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val < 200 && val >= 100)
	{
		buff[inx] = '0' + (val/10);inx++;
		buff[inx] = '0' + ((val%100)/10);inx++;
		buff[inx] = '.';inx++;
		buff[inx] = '0' + (val%10);inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val < 100)
	{
		buff[inx] = '0' + (val/10);inx++;
		buff[inx] = '.';inx++;
		buff[inx] = '0' + (val%10);inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr17(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	if(val == 0)
	{
		buff[inx] = 'O';inx++;
		buff[inx] = 'f';inx++;
		buff[inx] = 'f';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val < 100)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=100 && val < 1000)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val == 1000)
		StrCopy(buff, (uint8_t*)"1.0kHz");
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

uint8_t juntemp;

void ValtoStr18(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	if(val < 10)
	{
		buff[inx] = '0'+val;inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >= 10 && val<=99)
	{
		buff[inx] = '0'+val/10;inx++;
		buff[inx] = '0'+val%10;inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >= 100 && val<=999)
	{
		buff[inx] = '0'+val/100;inx++;
		buff[inx] = '0'+(val%100)/10;inx++;
		buff[inx] = '0'+val%10;inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >= 1000 && val<1090)
	{
		val = ((val-1000)*100+1000)/100;
		juntemp = val;
		buff[inx] = '0'+val/10;inx++;
		buff[inx] = '.';inx++;
		buff[inx] = '0'+val%10;inx++;
		buff[inx] = 'k';inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >= 1090 && val < 1190)
	{
		val = (val+10)%100;
		buff[inx] = '1';inx++;
		buff[inx] = '0'+val/10;inx++;
		buff[inx] = '.';inx++;
		buff[inx] = '0'+val%10;inx++;
		buff[inx] = 'k';inx++;
		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val == 1190)
		StrCopy(buff, (uint8_t*)"20.0kHz");
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr19(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	val += 80;
	if(val>=80 && val <= 99)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=100 && val <=999)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=1000 && val <=4000)
	{
		buff[inx] = (val/1000) + '0';inx++;
		buff[inx] = ((val%1000)/100) + '0';inx++;
		buff[inx] = (((val%1000)%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr20(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	val += 19;
	if(val == 19)
	{
		buff[inx] = 'O';inx++;
		buff[inx] = 'f';inx++;
		buff[inx] = 'f';inx++;

		buff[inx] = '\0';inx++;
	}
		else if(val < 100)
	{
		buff[inx] = '0' + (val/10);inx++;
		buff[inx] = '0' + (val%10);inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val <= 999 && val >=100)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=1000 && val <=2000)
	{
		buff[inx] = (val/1000) + '0';inx++;
		buff[inx] = ((val%1000)/100) + '0';inx++;
		buff[inx] = (((val%1000)%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'H';inx++;
		buff[inx] = 'z';inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr21(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	if(val <= 1801)
	{
		if(val == 1801)
		{
	    	buff[inx] = 'O';inx++;
	    	buff[inx] = 'f';inx++;
	    	buff[inx] = 'f';inx++;
	    	buff[inx] = '\0';inx++;
		}
		else
		{
			val = 10*val+2000;
			if (val<10000)
			{
				buff[inx] = ((val%10000)/1000) + '0';inx++;
				buff[inx] = (((val%10000)%1000)/100) + '0';inx++;
				buff[inx] = ((val%100)/10) + '0';inx++;
				buff[inx] = (val%10) + '0';inx++;
				buff[inx] = 'H';inx++;
				buff[inx] = 'z';inx++;
				buff[inx] = '\0';inx++;
			}
			else
			{
				buff[inx] = (val/10000) + '0';inx++;
				buff[inx] = ((val%10000)/1000) + '0';inx++;
				buff[inx] = (((val%10000)%1000)/100) + '0';inx++;
				buff[inx] = ((val%100)/10) + '0';inx++;
				buff[inx] = (val%10) + '0';inx++;

				buff[inx] = 'H';inx++;
				buff[inx] = 'z';inx++;
				buff[inx] = '\0';inx++;
			}
		}
	}
	else
	{
		StrCopy(buff, "NULL");
	}
}

void ValToStr22(uint32_t val, uint8_t *buff)
{
	uint8_t inx = 0;
	uint8_t value = 0;

	if (val <= 48)
	{
		if (val < 24)
		{
			buff[inx] = '-';
			inx++;
			value = 24 - val;
		}
		else if (val == 24)
		{
			value = 0;
		}
		else
		{
			buff[inx] = '+';
			inx++;
			value = val - 24;
		}

		if ((value / 10) == 0)
		{
			buff[inx] = '0' + (value % 10);
			inx++;
		}
		else
		{
			buff[inx] = '0' + (value / 10);
			inx++;
			buff[inx] = '0' + (value % 10);
			inx++;
		}
	}

	buff[inx] = '\0';
}

void ValtoStr23(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	if(val>=0 && val <= 990)
	{
		val += 10;
		if(val >= 10 && val <= 99)
		{
			buff[inx] = '0' ;inx++;
			buff[inx] = '.';inx++;
			buff[inx] = '0' + (val/10);inx++;
			buff[inx] = '0' + (val%10);inx++;
			buff[inx] = 'H';inx++;
			buff[inx] = 'z';inx++;
			buff[inx] = '\0';inx++;
		}
		else if(val >= 100 && val <= 999)
		{
			buff[inx] = '0' + (val/100) ;inx++;
			buff[inx] = '.';inx++;
			buff[inx] = '0' + ((val/10)%10);inx++;
			buff[inx] = '0' + (val%10);inx++;
			buff[inx] = 'H';inx++;
			buff[inx] = 'z';inx++;
			buff[inx] = '\0';inx++;
		}
		else if(val == 1000)
		{
			StrCopy(buff, (uint8_t*)"10.00Hz");
		}
		else
			StrCopy(buff, (uint8_t*)"NULL");
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

void ValtoStr24(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;

	val += 20;
	if(val>=20 && val <= 99)
	{
		buff[inx] = (val/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=100 && val <=999)
	{
		buff[inx] = (val/100) + '0';inx++;
		buff[inx] = ((val%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else if(val >=1000 && val <=2000)
	{
		buff[inx] = (val/1000) + '0';inx++;
		buff[inx] = ((val%1000)/100) + '0';inx++;
		buff[inx] = (((val%1000)%100)/10) + '0';inx++;
		buff[inx] = (val%10) + '0';inx++;

		buff[inx] = 'm';inx++;
		buff[inx] = 's';inx++;

		buff[inx] = '\0';inx++;
	}
	else
		StrCopy(buff, (uint8_t*)"NULL");
}

char *myitoa(int num, char *str, int radix)
{
	char index[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	unsigned int unum;
	int i = 0, j, k;
	if (radix == 10 && num<0)
	{
		unum = (unsigned int)-num;
		str[i++] = '-';
	}
	else unum = (unsigned int)num;
	do
	{
		str[i++] = index[unum % (unsigned int)radix];
		unum /= radix;
	} while (unum);
	str[i] = '\0';
	if (str[0] == '-') k = 1;
	else k = 0;
	char temp;
	for (j = k; j <= (i - k - 1) / 2.0; j++)
	{
		temp = str[j];
		str[j] = str[i - j - 1];
		str[i - j - 1] = temp;
	}
	return str;
}

uint16_t GetStrLen(const uint8_t * Str)
{
	uint16_t inx=0;;
	while(Str[inx] != '\0')
	{
		inx++;
	}
	inx++;

	return inx;
}

const uint8_t * Subdivision[] = {
	(uint8_t*)"1/1",
	(uint8_t*)"1/2",
	(uint8_t*)"1/2D",
	(uint8_t*)"1/2T",
	(uint8_t*)"1/4",
	(uint8_t*)"1/4D",
	(uint8_t*)"1/4T",
	(uint8_t*)"1/8",
	(uint8_t*)"1/8D",
	(uint8_t*)"1/8T",
	(uint8_t*)"1/16",
};

const uint8_t * const argument_name0[] = {
(uint8_t*)"Off", (uint8_t*)"On", (uint8_t*)"NULL"
};
const uint8_t * const argument_name1[] = {
(uint8_t*)"I", (uint8_t*)"II", (uint8_t*)"NULL"
};
const uint8_t * const argument_name2[] = {
(uint8_t*)"Standard", (uint8_t*)"Jumbo", (uint8_t*)"Enhanced", (uint8_t*)"Piezo", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name3[] = {
(uint8_t*)"Guitar", (uint8_t*)"Bass", (uint8_t*)"NULL",
};
const uint8_t * const argument_name4[] = {
(uint8_t*)"LP", (uint8_t*)"HP", (uint8_t*)"NULL",
};
const uint8_t * const argument_name5[] = {
(uint8_t*)"Vintage", (uint8_t*)"Modern", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name6[] = {
(uint8_t*)"Normal", (uint8_t*)"Scoop", (uint8_t*)"Edge", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name7[] = {
(uint8_t*)"1", (uint8_t*)"2", (uint8_t*)"3", (uint8_t*)"4", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name8[] = {
(uint8_t*)"Chorus", (uint8_t*)"Vibrato", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name9[] = {
(uint8_t*)"Sine", (uint8_t*)"Triangle", (uint8_t*)"Square", (uint8_t*)"Sawtooth", (uint8_t*)"NULL"	, 
};
const uint8_t * const argument_name10[] = {
(uint8_t*)"1", (uint8_t*)"2", (uint8_t*)"3", (uint8_t*)"4", (uint8_t*)"5", (uint8_t*)"6", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name11[] = {
(uint8_t*)"Line", (uint8_t*)"Exp", (uint8_t*)"Log", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name12[] = {
(uint8_t*)"-2 Oct", (uint8_t*)"-1 Oct", (uint8_t*)"+1 Oct", (uint8_t*)"+2 Oct", (uint8_t*)"+/-1 Oct", (uint8_t*)"+/-2 Oct", (uint8_t*)"NULL", 
};
const uint8_t * const argument_name13[] = {
(uint8_t*)"I", (uint8_t*)"II", (uint8_t*)"III", (uint8_t*)"NULL" 
};
const uint8_t * const argument_name14[] = {
(uint8_t*)"C", (uint8_t*)"C#", (uint8_t*)"D", (uint8_t*)"D#", (uint8_t*)"E", (uint8_t*)"F", 
(uint8_t*)"F#", (uint8_t*)"G", (uint8_t*)"G#", (uint8_t*)"A", (uint8_t*)"A#", (uint8_t*)"B" 
};
const uint8_t * const argument_name15[] = {
(uint8_t*)"Major", (uint8_t*)"Minor", (uint8_t*)"H.Minor", (uint8_t*)"Dorian", (uint8_t*)"Phrygian", (uint8_t*)"Lydian", (uint8_t*)"Mixolydian", (uint8_t*)"Locrian"
};
const uint8_t * const argument_name16[] = {
(uint8_t*)"-Oct", (uint8_t*)"-7th", (uint8_t*)"-6th", (uint8_t*)"-5th", (uint8_t*)"-4th", (uint8_t*)"-3th", (uint8_t*)"-2th", 
(uint8_t*)"+2th", (uint8_t*)"+3th", (uint8_t*)"+4th", (uint8_t*)"+5th", (uint8_t*)"+6th", (uint8_t*)"+7th", (uint8_t*)"+Oct", 
};
const uint8_t * const argument_name17[] = {
(uint8_t*)"None", (uint8_t*)"Left", (uint8_t*)"Right", (uint8_t*)"Both"
};
const uint8_t * const argument_name18[] = {
(uint8_t*)"Off", (uint8_t*)"100Hz", (uint8_t*)"200Hz", (uint8_t*)"400Hz"
};
const uint8_t * const argument_name19[] = {
(uint8_t*)"33kHz", (uint8_t*)"8kHz", (uint8_t*)"4kHz", (uint8_t*)"2kHz" 
};
const uint8_t * const argument_name20[] = {
(uint8_t*)"1", (uint8_t*)"2", (uint8_t*)"3", (uint8_t*)"4" , (uint8_t*)"5" , (uint8_t*)"6" 
};

uint8_t * get_argument_name(uint8_t argument_array_index, uint8_t num)
{
	const uint8_t * const * p_argument_name_array;

	switch (argument_array_index)
	{
	case 0:
		p_argument_name_array = argument_name0;
		break;
	case 1:
		p_argument_name_array = argument_name1;
		break;
	case 2:
		p_argument_name_array = argument_name2;
		break;
	case 3:
		p_argument_name_array = argument_name3;
		break;
	case 4:
		p_argument_name_array = argument_name4;
		break;
	case 5:
		p_argument_name_array = argument_name5;
		break;
	case 6:
		p_argument_name_array = argument_name6;
		break;
	case 7:
		p_argument_name_array = argument_name7;
		break;	
	case 8:
		p_argument_name_array = argument_name8;
		break;
	case 9:
		p_argument_name_array = argument_name9;
		break;
	case 10:
		p_argument_name_array = argument_name10;
		break;
	case 11:
		p_argument_name_array = argument_name11;
		break;
	case 12:
		p_argument_name_array = argument_name12;
		break;
	case 13:
		p_argument_name_array = argument_name13;
		break;
	case 14:
		p_argument_name_array = argument_name14;
		break;
	case 15:
		p_argument_name_array = argument_name15;
		break;
	case 16:
		p_argument_name_array = argument_name16;
		break;
	case 17:
		p_argument_name_array = argument_name17;
		break;
	case 18:
		p_argument_name_array = argument_name18;
		break;
	case 19:
		p_argument_name_array = argument_name19;
		break;
	case 20:
		p_argument_name_array = argument_name20;
		break;
	default:
		break;
	}

	return (uint8_t*)(p_argument_name_array[num]);
}
