/*
 * 在效果算法序号与编码之间进行双向转换。
 * Maps effect algorithm numbers to their encoded identifiers and back.
 */

#define APP_ASSERT_FILE "..\\..\\Drivers\\audio\\AlgorEncodeNumber.c"
#include "algorithm_id_map.h"
#include "custom_effects.h"
const uint16_t FX1_TYPE_Encode[FX1_ALGOR_AMOUNT] = {
	FX1_TYPE_Comprosso_PC_Encode,
	FX1_TYPE_Squeezer_PC_Encode,
	FX1_TYPE_Affinity_Boost_PC_Encode,
	FX1_TYPE_FET_Boost_PC_Encode,
	FX1_TYPE_Enhancer_PC_Encode,
	FX1_TYPE_Smart_Gate_PC_Encode,
	FX1_TYPE_Fast_Gate_PC_Encode,
	FX1_TYPE_AC_Sim_PC_Encode,
	FX1_TYPE_Toucher_PC_Encode,
	FX1_TYPE_Crier_PC_Encode,
	FX1_TYPE_Voxy_Wah_PC_Encode,
	FX1_TYPE_Cry_Wah_PC_Encode,
	FX1_TYPE_Bass_Press_PC_Encode,
	FX1_TYPE_Clean_Octa_PC_Encode,
	FX1_TYPE_Harmony_PC_Encode,
	FX1_TYPE_Telephone_Line_PC_Encode,
	FX1_TYPE_Satisfaction_PC_Encode,
	FX1_TYPE_Path_Filter_PC_Encode,
	FX1_TYPE_Bit_Krusher_PC_Encode,
	FX1_TYPE_Ring_Mod_PC_Encode,
	FX1_TYPE_Classic_PS_PC_Encode,
	FX1_TYPE_Green_Drive_PC_Encode,
	FX1_TYPE_Super_Drive_PC_Encode,
	FX1_TYPE_Screamood_PC_Encode,
	FX1_TYPE_Zen_Garden_PC_Encode,
	FX1_TYPE_Big_Pie_PC_Encode,
	FX1_TYPE_Face_Fuzz_PC_Encode,
	FX1_TYPE_Bend_Fuzz_PC_Encode,
	FX1_TYPE_Black_Tail_PC_Encode,
	FX1_TYPE_Smooth_Dist_PC_Encode,
	FX1_TYPE_Governor_PC_Encode,
	FX1_TYPE_Crunchist_PC_Encode,
	FX1_TYPE_Bass_Crusher_PC_Encode,
	FX1_TYPE_Solid_Steel_PC_Encode,
	FX1_TYPE_Magic_T_PC_Encode,
	FX1_TYPE_Blues_Butter_PC_Encode,
	FX1_TYPE_Dr_Dot_Blues_PC_Encode,
	FX1_TYPE_Aozora_Chorus_PC_Encode,
	FX1_TYPE_Grand_Choruium_PC_Encode,
	FX1_TYPE_Liquid_C_PC_Encode,
	FX1_TYPE_Choruium_B_PC_Encode,
	FX1_TYPE_Detune_PC_Encode,
	FX1_TYPE_Jetter_PC_Encode,
	FX1_TYPE_Jetter_B_PC_Encode,
	FX1_TYPE_Pulser_PC_Encode,
	FX1_TYPE_Grand_Vibrato_PC_Encode,
	FX1_TYPE_90_Phaser_PC_Encode,
	FX1_TYPE_Green_Phaser_PC_Encode,
	FX1_TYPE_Revolver_PC_Encode,
	FX1_TYPE_Helicopter_PC_Encode,
	FX1_TYPE_Custom_Trem_PC_Encode,
	FX1_TYPE_Sweller_PC_Encode,
	FX1_TYPE_Gated_Boost_PC_Encode,
	FX1_TYPE_Pitch_Shift_PC_Encode,
	FX1_TYPE_Precise_Attack_PC_Encode,

	FX1_TYPE_Sound_Clone1_PC_Encode,
	FX1_TYPE_Sound_Clone2_PC_Encode,
	FX1_TYPE_Sound_Clone3_PC_Encode,
	FX1_TYPE_Sound_Clone4_PC_Encode,
	FX1_TYPE_Sound_Clone5_PC_Encode,
};

const uint16_t FX2_TYPE_Encode[FX2_DRV_ALGOR_AMOUNT] = {
	FX2_TYPE_Green_Drive_PC_Encode,
	FX2_TYPE_Super_Drive_PC_Encode,
	FX2_TYPE_Screamood_PC_Encode,
	FX2_TYPE_Zen_Garden_PC_Encode,
	FX2_TYPE_Big_Pie_PC_Encode,
	FX2_TYPE_Face_Fuzz_PC_Encode,
	FX2_TYPE_Bend_Fuzz_PC_Encode,
	FX2_TYPE_Black_Tail_PC_Encode,
	FX2_TYPE_Smooth_Dist_PC_Encode,
	FX2_TYPE_Governor_PC_Encode,
	FX2_TYPE_Crunchist_PC_Encode,
	FX2_TYPE_Bass_Crusher_PC_Encode,
	FX2_TYPE_Solid_Steel_PC_Encode,
	FX2_TYPE_Magic_T_PC_Encode,
	FX2_TYPE_Blues_Butter_PC_Encode,
	FX2_TYPE_Dr_Dot_Blues_PC_Encode,
	FX2_TYPE_Comprosso_PC_Encode,
	FX2_TYPE_Squeezer_PC_Encode,
	FX2_TYPE_Affinity_Boost_PC_Encode,
	FX2_TYPE_FET_Boost_PC_Encode,
	FX2_TYPE_Enhancer_PC_Encode,
	FX2_TYPE_Smart_Gate_PC_Encode,
	FX2_TYPE_Fast_Gate_PC_Encode,
	FX2_TYPE_AC_Sim_PC_Encode,
	FX2_TYPE_Toucher_PC_Encode,
	FX2_TYPE_Crier_PC_Encode,
	FX2_TYPE_Voxy_Wah_PC_Encode,
	FX2_TYPE_Cry_Wah_PC_Encode,
	FX2_TYPE_Bass_Press_PC_Encode,
	FX2_TYPE_Clean_Octa_PC_Encode,
	FX2_TYPE_Harmony_PC_Encode,
	FX2_TYPE_Telephone_Line_PC_Encode,
	FX2_TYPE_Satisfaction_PC_Encode,
	FX2_TYPE_Path_Filter_PC_Encode,
	FX2_TYPE_Bit_Krusher_PC_Encode,
	FX2_TYPE_Ring_Mod_PC_Encode,
	FX2_TYPE_Classic_PS_PC_Encode,
	FX2_TYPE_Aozora_Chorus_PC_Encode,
	FX2_TYPE_Grand_Choruium_PC_Encode,
	FX2_TYPE_Liquid_C_PC_Encode,
	FX2_TYPE_Choruium_B_PC_Encode,
	FX2_TYPE_Detune_PC_Encode,
	FX2_TYPE_Jetter_PC_Encode,
	FX2_TYPE_Jetter_B_PC_Encode,
	FX2_TYPE_Pulser_PC_Encode,
	FX2_TYPE_Grand_Vibrato_PC_Encode,
	FX2_TYPE_90_Phaser_PC_Encode,
	FX2_TYPE_Green_Phaser_PC_Encode,
	FX2_TYPE_Revolver_PC_Encode,
	FX2_TYPE_Helicopter_PC_Encode,
	FX2_TYPE_Custom_Trem_PC_Encode,
	FX2_TYPE_Sweller_PC_Encode,
	FX2_TYPE_Gated_Boost_PC_Encode,
	FX2_TYPE_Pitch_Shift_PC_Encode,
	FX2_TYPE_Precise_Attack_PC_Encode,
	FX2_TYPE_Sound_Clone1_PC_Encode,
	FX2_TYPE_Sound_Clone2_PC_Encode,
	FX2_TYPE_Sound_Clone3_PC_Encode,
	FX2_TYPE_Sound_Clone4_PC_Encode,
	FX2_TYPE_Sound_Clone5_PC_Encode,
};

const uint16_t AMP_TYPE_Encode[AMP_ALGOR_AMOUNT] = {
	AMP_TYPE_Clean_Tweed_Lux_Clean_PC_Encode,
	AMP_TYPE_Clean_Baseman_Norm_PC_Encode,
	AMP_TYPE_Clean_Black_Twin_PC_Encode,
	AMP_TYPE_Clean_Voxy_30HW_Norm_PC_Encode,
	AMP_TYPE_Clean_Jazz_Clean_PC_Encode,
	AMP_TYPE_Clean_Emperor_Clean_PC_Encode,
	AMP_TYPE_Clean_Superstar_Clean_PC_Encode,
	AMP_TYPE_Clean_Glacian_Clean_PC_Encode,
	AMP_TYPE_Clean_Tweed_Prince_PC_Encode,
	AMP_TYPE_Clean_Black_Prince_PC_Encode,
	AMP_TYPE_Drive_Baseman_Bright_PC_Encode,
	AMP_TYPE_Drive_Voxy_30HW_TB_PC_Encode,
	AMP_TYPE_Drive_Emperor_Drive_PC_Encode,
	AMP_TYPE_Drive_Superstar_Drive_PC_Encode,
	AMP_TYPE_Drive_Marshell_45_PC_Encode,
	AMP_TYPE_Drive_Marshell_45_Plus_PC_Encode,
	AMP_TYPE_Drive_Marshell_45_Jump_PC_Encode,
	AMP_TYPE_Drive_Marshell_50_PC_Encode,
	AMP_TYPE_Drive_Marshell_50_Plus_PC_Encode,
	AMP_TYPE_Drive_Marshell_50_Jump_PC_Encode,
	AMP_TYPE_Drive_Hot_Kitty_Drive_PC_Encode,
	AMP_TYPE_Drive_Messe_IIC_1_PC_Encode,
	AMP_TYPE_Drive_Messe_IIC_2_PC_Encode,
	AMP_TYPE_Drive_Messe_IIC_3_PC_Encode,
	AMP_TYPE_Drive_Soloist_100_Crunch_PC_Encode,
	AMP_TYPE_Drive_Marshell_800_PC_Encode,
	AMP_TYPE_Drive_Fryman_B1_PC_Encode,
	AMP_TYPE_Drive_Fryman_B2_PC_Encode,
	AMP_TYPE_Drive_Glacian_Drive_PC_Encode,
	AMP_TYPE_Hi_Gain_Marshell_900_PC_Encode,
	AMP_TYPE_Hi_Gain_Dizzle_VH_B_PC_Encode,
	AMP_TYPE_Hi_Gain_Dizzle_VH_S_PC_Encode,
	AMP_TYPE_Hi_Gain_Engle_Saga_1_PC_Encode,
	AMP_TYPE_Hi_Gain_Engle_Saga_2_PC_Encode,
	AMP_TYPE_Hi_Gain_Fryman_HB_PC_Encode,
	AMP_TYPE_Hi_Gain_Fryman_HB_Plus_PC_Encode,
	AMP_TYPE_Hi_Gain_Eddie_51_PC_Encode,
	AMP_TYPE_Hi_Gain_Soloist_100_Lead_PC_Encode,
	AMP_TYPE_Hi_Gain_Messe_IV_Lead_1_PC_Encode,
	AMP_TYPE_Hi_Gain_Messe_IV_Lead_2_PC_Encode,
	AMP_TYPE_Hi_Gain_Messe_IV_Lead_3_PC_Encode,
	AMP_TYPE_Hi_Gain_Tangerine_R100_PC_Encode,
	AMP_TYPE_Hi_Gain_Rector_Dual_V_PC_Encode,
	AMP_TYPE_Hi_Gain_Rector_Dual_M_PC_Encode,
	AMP_TYPE_Hi_Gain_Dizzle_VH_Plus_B_PC_Encode,
	AMP_TYPE_Hi_Gain_Dizzle_VH_Plus_S_PC_Encode,
	AMP_TYPE_Hi_Gain_Boger_XT_Red_M_PC_Encode,
	AMP_TYPE_Bass_Alchemy_Pre_PC_Encode,
	AMP_TYPE_Bass_Ampage_Classic_PC_Encode,
	AMP_TYPE_Bass_Ampage_Flip_PC_Encode,
	AMP_TYPE_Bass_Voxy_Bass_PC_Encode,
	AMP_TYPE_Bass_Messe_Bass_400_PC_Encode,
	AMP_TYPE_Acoustic_Acoustic_Preamp_1_PC_Encode,
	AMP_TYPE_Acoustic_Acoustic_Preamp_2_PC_Encode,
	AMP_TYPE_Match_30_Clean_PC_Encode,

	AMP_TYPE_Sound_Clone6_PC_Encode,
	AMP_TYPE_Sound_Clone7_PC_Encode,
	AMP_TYPE_Sound_Clone8_PC_Encode,
	AMP_TYPE_Sound_Clone9_PC_Encode,
	AMP_TYPE_Sound_Clone10_PC_Encode,
};

const uint16_t NR_TYPE_Encode[NR_ALGOR_AMOUNT] = {
	NG_TYPE_Smart_Gate_PC_Encode,
	NG_TYPE_Fast_Gate_PC_Encode,
};

const uint16_t CAB_TYPE_Encode[IR_CAB_ALGOR_AMOUNT] = {
	CAB_TYPE_Super_Zep_1x6_PC_Encode,
	CAB_TYPE_Tweed_Chap_1x8_PC_Encode,
	CAB_TYPE_Black_Lux_1x12_PC_Encode,
	CAB_TYPE_Black_Vint_1x12_PC_Encode,
	CAB_TYPE_Glacian_1x12_PC_Encode,
	CAB_TYPE_Bad_Kitty_1x12_PC_Encode,
	CAB_TYPE_Voxy_1x12_PC_Encode,
	CAB_TYPE_Tweed_Lux_1x12_PC_Encode,
	CAB_TYPE_AC20_1x12_PC_Encode,
	CAB_TYPE_UK_G12M_1x12_PC_Encode,
	CAB_TYPE_Voxy_2x12_PC_Encode,
	CAB_TYPE_Emperor_2x12_PC_Encode,
	CAB_TYPE_Jazz_Twin_2x12_PC_Encode,
	CAB_TYPE_Black_Twin_2x12_PC_Encode,
	CAB_TYPE_Tweed_Super_2x10_PC_Encode,
	CAB_TYPE_Boutique_2x12_PC_Encode,
	CAB_TYPE_Baseman_2x12_PC_Encode,
	CAB_TYPE_Superb_2x12_PC_Encode,
	CAB_TYPE_Superstar_2x12_PC_Encode,
	CAB_TYPE_Twin_Rock_2x12_PC_Encode,
	CAB_TYPE_Bluesky_2x12_PC_Encode,
	CAB_TYPE_Baseman_4x10_PC_Encode,
	CAB_TYPE_UK_Lead_4x12_PC_Encode,
	CAB_TYPE_UK_Trad_2x12_PC_Encode,
	CAB_TYPE_UK_Modern_4x12_PC_Encode,
	CAB_TYPE_UK_Green_4x12_PC_Encode,
	CAB_TYPE_Eddie_4x12_PC_Encode,
	CAB_TYPE_Rector_4x12_PC_Encode,
	CAB_TYPE_Boger_4x12_PC_Encode,
	CAB_TYPE_Engle_4x12_PC_Encode,
	CAB_TYPE_Urban_4x12_PC_Encode,
	CAB_TYPE_Soloist_4x12_PC_Encode,
	CAB_TYPE_Tang_4x12_PC_Encode,
	CAB_TYPE_Hiway_4x12_PC_Encode,
	CAB_TYPE_UK_Black_4x12_PC_Encode,
	CAB_TYPE_The_Way_4x12_PC_Encode,
	CAB_TYPE_Dizzle_4x12_PC_Encode,
	CAB_TYPE_Triple_4x12_PC_Encode,
	CAB_TYPE_UK_T75_4x12_PC_Encode,
	CAB_TYPE_US_King_4x12_PC_Encode,
	CAB_TYPE_Adam_1x15_PC_Encode,
	CAB_TYPE_Worker_1x15_PC_Encode,
	CAB_TYPE_Flip_Top_1x15_PC_Encode,
	CAB_TYPE_US_Bass_2x10_PC_Encode,
	CAB_TYPE_Mark_2x10_PC_Encode,
	CAB_TYPE_Adam_4x10_PC_Encode,
	CAB_TYPE_Ampage_4x10_PC_Encode,
	CAB_TYPE_Worker_4x10_PC_Encode,
	CAB_TYPE_Hacker_4x12_PC_Encode,
	CAB_TYPE_Ampage_8x10_PC_Encode,
	CAB_TYPE_Acoustic_Dreadnaught_1_PC_Encode,
	CAB_TYPE_Acoustic_Dreadnaught_2_PC_Encode,
	CAB_TYPE_Acoustic_Orchestal_PC_Encode,
	CAB_TYPE_Acoustic_Jumbo_PC_Encode,
	CAB_TYPE_Acoustic_Hum_Bird_PC_Encode,
	CAB_TYPE_Acoustic_Auditorium_PC_Encode,
	CAB_TYPE_Acoustic_Classical_PC_Encode,
	CAB_TYPE_Acoustic_Mandolin_PC_Encode,
	CAB_TYPE_Acoustic_Fretless_Bass_PC_Encode,
	CAB_TYPE_Acoustic_Double_Bass_PC_Encode,
	CAB_TYPE_USER_User_IR_1_PC_Encode,
	CAB_TYPE_USER_User_IR_2_PC_Encode,
	CAB_TYPE_USER_User_IR_3_PC_Encode,
	CAB_TYPE_USER_User_IR_4_PC_Encode,
	CAB_TYPE_USER_User_IR_5_PC_Encode,
	CAB_TYPE_USER_User_IR_6_PC_Encode,
	CAB_TYPE_USER_User_IR_7_PC_Encode,
	CAB_TYPE_USER_User_IR_8_PC_Encode,
	CAB_TYPE_USER_User_IR_9_PC_Encode,
	CAB_TYPE_USER_User_IR_10_PC_Encode,
};

const uint16_t EQ_TYPE_Encode[EQ_ALGOR_AMOUNT] = {
	EQ_TYPE_Guitar_EQ_1_PC_Encode,
	EQ_TYPE_Guitar_EQ_2_PC_Encode,
	EQ_TYPE_Bass_EQ_1_PC_Encode,
	EQ_TYPE_Bass_EQ_2_PC_Encode,
	EQ_TYPE_Para_EQ_PC_Encode,
	EQ_TYPE_Graphic_EQ_PC_Encode,
	EQ_TYPE_V_EQ_PC_Encode,
};

const uint16_t FX3_TYPE_Encode[FX3_MOD_ALGOR_AMOUNT] = {
	FX3_TYPE_Aozora_Chorus_PC_Encode,
	FX3_TYPE_Grand_Choruium_PC_Encode,
	FX3_TYPE_Liquid_C_PC_Encode,
	FX3_TYPE_Choruium_B_PC_Encode,
	FX3_TYPE_Detune_PC_Encode,
	FX3_TYPE_Jetter_PC_Encode,
	FX3_TYPE_Jetter_B_PC_Encode,
	FX3_TYPE_Jetter_N_PC_Encode,
	FX3_TYPE_Trem_Jet_PC_Encode,
	FX3_TYPE_Pulser_PC_Encode,
	FX3_TYPE_Grand_Vibrato_PC_Encode,
	FX3_TYPE_Shiver_T_PC_Encode,
	FX3_TYPE_90_Phaser_PC_Encode,
	FX3_TYPE_Green_Phaser_PC_Encode,
	FX3_TYPE_Revolver_PC_Encode,
	FX3_TYPE_Helicopter_PC_Encode,
	FX3_TYPE_Custom_Trem_PC_Encode,
	FX3_TYPE_Acoustic_Refiner_PC_Encode,
	FX3_TYPE_AC_Sim_PC_Encode,
	FX3_TYPE_Toucher_PC_Encode,
	FX3_TYPE_Crier_PC_Encode,
	FX3_TYPE_Clean_Octa_PC_Encode,
	FX3_TYPE_Harmony_PC_Encode,
	FX3_TYPE_Telephone_Line_PC_Encode,
	FX3_TYPE_Satisfaction_PC_Encode,
	FX3_TYPE_Path_Filter_PC_Encode,
	FX3_TYPE_Bit_Krusher_PC_Encode,
	FX3_TYPE_Ring_Mod_PC_Encode,
	FX3_TYPE_Sweller_PC_Encode,
	FX3_TYPE_Classic_PS_PC_Encode,
};

const uint16_t DLY_TYPE_Encode[DLY_ALGOR_AMOUNT] = {
	DLY_TYPE_Sweetie_PC_Encode,
	DLY_TYPE_Recaller_PC_Encode,
	DLY_TYPE_Pure_Eko_PC_Encode,
	DLY_TYPE_Analog_Eko_PC_Encode,
	DLY_TYPE_Mag_Eko_PC_Encode,
	DLY_TYPE_Tube_Eko_PC_Encode,
	DLY_TYPE_Backmask_PC_Encode,
	DLY_TYPE_Ping_Pong_PC_Encode,
	DLY_TYPE_Multi_Head_PC_Encode,
	DLY_TYPE_Slapback_PC_Encode,
	DLY_TYPE_Vintage_Rack_PC_Encode,
	DLY_TYPE_Sweep_Eko_PC_Encode,
	DLY_TYPE_Trem_Eko_PC_Encode,
	DLY_TYPE_Lofi_Eko_PC_Encode,
	DLY_TYPE_Ring_Eko_PC_Encode,
	DLY_TYPE_Ekoverb_PC_Encode,
	DLY_TYPE_2290_MOD_PC_Encode,
};

const uint16_t REB_TYPE_Encode[REVB_ALGOR_AMOUNT] = {
	RVB_TYPE_Room_PC_Encode,
	RVB_TYPE_Hall_PC_Encode,
	RVB_TYPE_Church_PC_Encode,
	RVB_TYPE_Plate_PC_Encode,
	RVB_TYPE_Spring_PC_Encode,
	RVB_TYPE_Izumi_PC_Encode,
	RVB_TYPE_Northstar_PC_Encode,
	RVB_TYPE_Oceandeep_PC_Encode,
	RVB_TYPE_Sweet_Space_PC_Encode,
	RVB_TYPE_Shimmer_PC_Encode,
	RVB_TYPE_Cloud_PC_Encode,
};

const uint16_t *EncodeTab[MAX_ALGOR_NUM] = {
	FX1_TYPE_Encode,
	FX2_TYPE_Encode,
	AMP_TYPE_Encode,
	NR_TYPE_Encode,
	CAB_TYPE_Encode,
	EQ_TYPE_Encode,
	FX3_TYPE_Encode,
	DLY_TYPE_Encode,
	REB_TYPE_Encode,
	NULL,
	NULL,
	NULL,
};

const uint16_t Encode_AlgorCun[MAX_ALGOR_NUM] = {
	FX1_ALGOR_AMOUNT,
	FX2_DRV_ALGOR_AMOUNT,
	AMP_ALGOR_AMOUNT,
	NR_ALGOR_AMOUNT,
	IR_CAB_ALGOR_AMOUNT,
	EQ_ALGOR_AMOUNT,
	FX3_MOD_ALGOR_AMOUNT,
	DLY_ALGOR_AMOUNT,
	REVB_ALGOR_AMOUNT,
	DRUM_ALGOR_AMOUNT,
	LOOP_ALGOR_AMOUNT,
	Tuner_ALGOR_AMOUNT,
};

uint16_t AlgorNumberToEncode(uint16_t Paratype, uint16_t algorNumber, uint16_t *algorEncode)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(Paratype, algorNumber);
	if (ce != NULL && ce->encode != 0xFFFFu && algorEncode != NULL)
	{
		*algorEncode = ce->encode;
		return 0;
	}
#line 432
	_assert_(Paratype < MAX_ALGOR_NUM);
	_assert_(algorNumber < Encode_AlgorCun[Paratype]);
	_assert_(algorEncode);
#line 391

	const uint16_t *AlgorTab = EncodeTab[Paratype];
	if (AlgorTab != NULL)
	{
		*algorEncode = AlgorTab[algorNumber];
		return 0;
	}
	else
	{
		return 1;
	}
}

uint16_t AlgorEncodeToNumber(uint16_t Paratype, uint16_t *algorNumber, uint16_t algorEncode)
{
	const CustomEffectInfo_t *ce = CustomEffectFindByEncode(Paratype, algorEncode);
	if (ce != NULL && algorNumber != NULL)
	{
		*algorNumber = ce->algor;
		return 0;
	}
#line 470
	_assert_(Paratype < MAX_ALGOR_NUM);
	_assert_(algorNumber);
#line 410

	const uint16_t *AlgorTab = EncodeTab[Paratype];
	if (AlgorTab != NULL)
	{
		for (int i = 0; i < (Encode_AlgorCun[Paratype]); i++)
		{
			if (AlgorTab[i] == algorEncode)
			{
				*algorNumber = i;
				return 0;
			}
		}
		*algorNumber = 0;
		return 1;
	}
	else
	{
		return 1;
	}
}
