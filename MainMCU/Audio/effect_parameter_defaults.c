/*
 * 按效果模块、算法和参数编号查找默认值。
 * Looks up default values by effect module, algorithm and parameter number.
 */

#include "effect_parameter_defaults.h"
#include "custom_effects.h"

const uint16_t FX1_Comprosso_ParaDefaultValue[] = {25, 50};
const uint16_t FX1_Squeezer_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50, 50};
const uint16_t FX1_Affinity_Boost_ParaDefaultValue[] = {50, 50, 50, 50};
const uint16_t FX1_FET_Boost_ParaDefaultValue[] = {50, 50, 40, 0};
const uint16_t FX1_Enhancer_ParaDefaultValue[] = {1, 1, 30};
const uint16_t FX1_Smart_Gate_ParaDefaultValue[] = {20};
const uint16_t FX1_Fast_Gate_ParaDefaultValue[] = {20, 0};

const uint16_t FX1_AC_Sim_ParaDefaultValue[] = {50, 50, 50, 2};
const uint16_t FX1_Toucher_ParaDefaultValue[] = {50, 80, 50, 100, 0};
const uint16_t FX1_Crier_ParaDefaultValue[] = {50, 30, 50, 25, 70, 60, 0};
const uint16_t FX1_Voxy_Wah_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Cry_Wah_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Bass_Press_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Clean_Octa_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Harmony_ParaDefaultValue[] = {12, 12, 50, 50, 50};
const uint16_t FX1_Telephone_Line_ParaDefaultValue[] = {15, 50};
const uint16_t FX1_Satisfaction_ParaDefaultValue[] = {50, 50, 50, 50};
const uint16_t FX1_Path_Filter_ParaDefaultValue[] = {8, 27, 40, 77, 10, 0};
const uint16_t FX1_Bit_Krusher_ParaDefaultValue[] = {70, 50, 20, 33, 63};
const uint16_t FX1_Ring_Mod_ParaDefaultValue[] = {75, 85, 0, 75};
const uint16_t FX1_Classic_PS_ParaDefaultValue[] = {2, 0, 100, 100};

const uint16_t FX1_Green_Drive_ParaDefaultValue[] = {50, 80, 50};
const uint16_t FX1_Super_Drive_ParaDefaultValue[] = {50, 70, 50};
const uint16_t FX1_Screamood_ParaDefaultValue[] = {40, 80, 50, 0, 1};
const uint16_t FX1_Zen_Garden_ParaDefaultValue[] = {50, 25, 50, 75};
const uint16_t FX1_Big_Pie_ParaDefaultValue[] = {50, 50, 40};
const uint16_t FX1_Face_Fuzz_ParaDefaultValue[] = {80, 40};
const uint16_t FX1_Bend_Fuzz_ParaDefaultValue[] = {80, 40};
const uint16_t FX1_Black_Tail_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Smooth_Dist_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Governor_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Crunchist_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX1_Bass_Crusher_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Solid_Steel_ParaDefaultValue[] = {50, 50, 50, 1, 50};
const uint16_t FX1_Magic_T_ParaDefaultValue[] = {40, 50, 50, 50, 1};
const uint16_t FX1_Blues_Butter_ParaDefaultValue[] = {60, 50, 50};
const uint16_t FX1_Dr_Dot_Blues_ParaDefaultValue[] = {40, 60, 50};

const uint16_t FX1_Aozora_Chorus_ParaDefaultValue[] = {70, 20, 50, 0};
const uint16_t FX1_Grand_Choruium_ParaDefaultValue[] = {70, 10, 60, 0};
const uint16_t FX1_Liquid_C_ParaDefaultValue[] = {1};
const uint16_t FX1_Choruium_B_ParaDefaultValue[] = {60, 30, 80, 0};
const uint16_t FX1_Detune_ParaDefaultValue[] = {75, 50, 50};
const uint16_t FX1_Jetter_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX1_Jetter_B_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX1_Pulser_ParaDefaultValue[] = {65, 20, 0};
const uint16_t FX1_Grand_Vibrato_ParaDefaultValue[] = {70, 20, 80, 0};
const uint16_t FX1_90_Phaser_ParaDefaultValue[] = {30, 0};
const uint16_t FX1_Green_Phaser_ParaDefaultValue[] = {80, 40, 0};
const uint16_t FX1_Revolver_ParaDefaultValue[] = {70, 20, 80, 0, 0};
const uint16_t FX1_Helicopter_ParaDefaultValue[] = {60, 20, 0};
const uint16_t FX1_Custom_Trem_ParaDefaultValue[] = {70, 20, 80, 50, 0, 50, 0};

const uint16_t FX1_Sweller_ParaDefaultValue[] = {1000-80, 0};
const uint16_t FX1_Gated_Boost_ParaDefaultValue[] = {50, 20, 30};
const uint16_t FX1_Pitch_Shift_ParaDefaultValue[] = {36, 50, 0, 0};

const uint16_t FX1_Precise_Attack_ParaDefaultValue[] = {30, 60, 50, 1, 10};

const uint16_t FX1_Sound_Clone1_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Sound_Clone2_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Sound_Clone3_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Sound_Clone4_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX1_Sound_Clone5_ParaDefaultValue[] = {50, 50, 50, 50, 50};

const uint16_t * const FX1_ParaDefaultValue[]={
	FX1_Comprosso_ParaDefaultValue,
	FX1_Squeezer_ParaDefaultValue,
	FX1_Affinity_Boost_ParaDefaultValue,
	FX1_FET_Boost_ParaDefaultValue,
	FX1_Enhancer_ParaDefaultValue,
	FX1_Smart_Gate_ParaDefaultValue,
	FX1_Fast_Gate_ParaDefaultValue,

	FX1_AC_Sim_ParaDefaultValue,
	FX1_Toucher_ParaDefaultValue,
	FX1_Crier_ParaDefaultValue,
	FX1_Voxy_Wah_ParaDefaultValue,
	FX1_Cry_Wah_ParaDefaultValue,
	FX1_Bass_Press_ParaDefaultValue,
	FX1_Clean_Octa_ParaDefaultValue,
	FX1_Harmony_ParaDefaultValue,
	FX1_Telephone_Line_ParaDefaultValue,
	FX1_Satisfaction_ParaDefaultValue,
	FX1_Path_Filter_ParaDefaultValue,
	FX1_Bit_Krusher_ParaDefaultValue,
	FX1_Ring_Mod_ParaDefaultValue,
	FX1_Classic_PS_ParaDefaultValue,

	FX1_Green_Drive_ParaDefaultValue,
	FX1_Super_Drive_ParaDefaultValue,
	FX1_Screamood_ParaDefaultValue,
	FX1_Zen_Garden_ParaDefaultValue,
	FX1_Big_Pie_ParaDefaultValue,
	FX1_Face_Fuzz_ParaDefaultValue,
	FX1_Bend_Fuzz_ParaDefaultValue,
	FX1_Black_Tail_ParaDefaultValue,
	FX1_Smooth_Dist_ParaDefaultValue,
	FX1_Governor_ParaDefaultValue,
	FX1_Crunchist_ParaDefaultValue,
	FX1_Bass_Crusher_ParaDefaultValue,
	FX1_Solid_Steel_ParaDefaultValue,
	FX1_Magic_T_ParaDefaultValue,
	FX1_Blues_Butter_ParaDefaultValue,
	FX1_Dr_Dot_Blues_ParaDefaultValue,

	FX1_Aozora_Chorus_ParaDefaultValue,
	FX1_Grand_Choruium_ParaDefaultValue,
	FX1_Liquid_C_ParaDefaultValue,
	FX1_Choruium_B_ParaDefaultValue,
	FX1_Detune_ParaDefaultValue,
	FX1_Jetter_ParaDefaultValue,
	FX1_Jetter_B_ParaDefaultValue,
	FX1_Pulser_ParaDefaultValue,
	FX1_Grand_Vibrato_ParaDefaultValue,
	FX1_90_Phaser_ParaDefaultValue,
	FX1_Green_Phaser_ParaDefaultValue,
	FX1_Revolver_ParaDefaultValue,
	FX1_Helicopter_ParaDefaultValue,
	FX1_Custom_Trem_ParaDefaultValue,

	FX1_Sweller_ParaDefaultValue,
	FX1_Gated_Boost_ParaDefaultValue,
	FX1_Pitch_Shift_ParaDefaultValue,

	FX1_Precise_Attack_ParaDefaultValue,

	FX1_Sound_Clone1_ParaDefaultValue,
	FX1_Sound_Clone2_ParaDefaultValue,
	FX1_Sound_Clone3_ParaDefaultValue,
	FX1_Sound_Clone4_ParaDefaultValue,
	FX1_Sound_Clone5_ParaDefaultValue,
};

const uint16_t FX2_Green_Drive_ParaDefaultValue[] = {50, 80, 50};
const uint16_t FX2_Super_Drive_ParaDefaultValue[] = {50, 70, 50};
const uint16_t FX2_Screamood_ParaDefaultValue[] = {40, 80, 50, 0, 1};
const uint16_t FX2_Zen_Garden_ParaDefaultValue[] = {50, 25, 50, 75};
const uint16_t FX2_Big_Pie_ParaDefaultValue[] = {50, 50, 40};
const uint16_t FX2_Face_Fuzz_ParaDefaultValue[] = {80, 40};
const uint16_t FX2_Bend_Fuzz_ParaDefaultValue[] = {80, 40};
const uint16_t FX2_Black_Tail_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Smooth_Dist_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Governor_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Crunchist_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Bass_Crusher_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Solid_Steel_ParaDefaultValue[] = {50, 50, 50, 1, 50};
const uint16_t FX2_Magic_T_ParaDefaultValue[] = {40, 50, 50, 50, 1};
const uint16_t FX2_Blues_Butter_ParaDefaultValue[] = {60, 50, 50};
const uint16_t FX2_Dr_Dot_Blues_ParaDefaultValue[] = {40, 60, 50};

const uint16_t FX2_Comprosso_ParaDefaultValue[] = {25, 50};
const uint16_t FX2_Squeezer_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50, 50};
const uint16_t FX2_Affinity_Boost_ParaDefaultValue[] = {50, 50, 50, 50};
const uint16_t FX2_FET_Boost_ParaDefaultValue[] = {50, 50, 40, 0};
const uint16_t FX2_Enhancer_ParaDefaultValue[] = {1, 1, 30};
const uint16_t FX2_Smart_Gate_ParaDefaultValue[] = {20};
const uint16_t FX2_Fast_Gate_ParaDefaultValue[] = {20, 0};

const uint16_t FX2_AC_Sim_ParaDefaultValue[] = {50, 50, 50, 2};
const uint16_t FX2_Toucher_ParaDefaultValue[] = {50, 80, 50, 100, 0};
const uint16_t FX2_Crier_ParaDefaultValue[] = {50, 30, 50, 25, 70, 60, 0};
const uint16_t FX2_Voxy_Wah_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Cry_Wah_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Bass_Press_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Clean_Octa_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX2_Harmony_ParaDefaultValue[] = {12, 12, 50, 50, 50};
const uint16_t FX2_Telephone_Line_ParaDefaultValue[] = {15, 50};
const uint16_t FX2_Satisfaction_ParaDefaultValue[] = {50, 50, 50, 50};
const uint16_t FX2_Path_Filter_ParaDefaultValue[] = {8, 27, 40, 77, 10, 0};
const uint16_t FX2_Bit_Krusher_ParaDefaultValue[] = {70, 50, 20, 33, 63};
const uint16_t FX2_Ring_Mod_ParaDefaultValue[] = {75, 85, 0, 75};
const uint16_t FX2_Classic_PS_ParaDefaultValue[] = {2, 0, 100, 100};

const uint16_t FX2_Aozora_Chorus_ParaDefaultValue[] = {70, 20, 50, 0};
const uint16_t FX2_Grand_Choruium_ParaDefaultValue[] = {70, 10, 60, 0};
const uint16_t FX2_Liquid_C_ParaDefaultValue[] = {0};
const uint16_t FX2_Choruium_B_ParaDefaultValue[] = {60, 30, 80, 0};
const uint16_t FX2_Detune_ParaDefaultValue[] = {75, 50, 50};
const uint16_t FX2_Jetter_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX2_Jetter_B_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX2_Pulser_ParaDefaultValue[] = {65, 20, 0};
const uint16_t FX2_Grand_Vibrato_ParaDefaultValue[] = {70, 20, 80, 0};
const uint16_t FX2_90_Phaser_ParaDefaultValue[] = {30, 0};
const uint16_t FX2_Green_Phaser_ParaDefaultValue[] = {80, 40, 0};
const uint16_t FX2_Revolver_ParaDefaultValue[] = {70, 20, 80, 0, 0};
const uint16_t FX2_Helicopter_ParaDefaultValue[] = {60, 20, 0};
const uint16_t FX2_Custom_Trem_ParaDefaultValue[] = {70, 20, 80, 50, 0, 50, 0};

const uint16_t FX2_Sweller_Press_ParaDefaultValue[] = {1000-80, 0};
const uint16_t FX2_Gated_Boost_ParaDefaultValue[] = {50, 20, 30};
const uint16_t FX2_Pitch_Shift_ParaDefaultValue[] = {36, 50, 0, 0};

const uint16_t FX2_Precise_Attack_ParaDefaultValue[] = {30, 60, 50, 1, 10};

const uint16_t FX2_Sound_Clone1_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Sound_Clone2_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Sound_Clone3_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Sound_Clone4_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t FX2_Sound_Clone5_ParaDefaultValue[] = {50, 50, 50, 50, 50};

const uint16_t *const FX2_ParaDefaultValue[] = {
	FX2_Green_Drive_ParaDefaultValue,
	FX2_Super_Drive_ParaDefaultValue,
	FX2_Screamood_ParaDefaultValue,
	FX2_Zen_Garden_ParaDefaultValue,
	FX2_Big_Pie_ParaDefaultValue,
	FX2_Face_Fuzz_ParaDefaultValue,
	FX2_Bend_Fuzz_ParaDefaultValue,
	FX2_Black_Tail_ParaDefaultValue,
	FX2_Smooth_Dist_ParaDefaultValue,
	FX2_Governor_ParaDefaultValue,
	FX2_Crunchist_ParaDefaultValue,
	FX2_Bass_Crusher_ParaDefaultValue,
	FX2_Solid_Steel_ParaDefaultValue,
	FX2_Magic_T_ParaDefaultValue,
	FX2_Blues_Butter_ParaDefaultValue,
	FX2_Dr_Dot_Blues_ParaDefaultValue,

	FX2_Comprosso_ParaDefaultValue,
	FX2_Squeezer_ParaDefaultValue,
	FX2_Affinity_Boost_ParaDefaultValue,
	FX2_FET_Boost_ParaDefaultValue,
	FX2_Enhancer_ParaDefaultValue,
	FX2_Smart_Gate_ParaDefaultValue,
	FX2_Fast_Gate_ParaDefaultValue,

	FX2_AC_Sim_ParaDefaultValue,
	FX2_Toucher_ParaDefaultValue,
	FX2_Crier_ParaDefaultValue,
	FX2_Voxy_Wah_ParaDefaultValue,
	FX2_Cry_Wah_ParaDefaultValue,
	FX2_Bass_Press_ParaDefaultValue,
	FX2_Clean_Octa_ParaDefaultValue,
	FX2_Harmony_ParaDefaultValue,
	FX2_Telephone_Line_ParaDefaultValue,
	FX2_Satisfaction_ParaDefaultValue,
	FX2_Path_Filter_ParaDefaultValue,
	FX2_Bit_Krusher_ParaDefaultValue,
	FX2_Ring_Mod_ParaDefaultValue,
	FX2_Classic_PS_ParaDefaultValue,

	FX2_Aozora_Chorus_ParaDefaultValue,
	FX2_Grand_Choruium_ParaDefaultValue,
	FX2_Liquid_C_ParaDefaultValue,
	FX2_Choruium_B_ParaDefaultValue,
	FX2_Detune_ParaDefaultValue,
	FX2_Jetter_ParaDefaultValue,
	FX2_Jetter_B_ParaDefaultValue,
	FX2_Pulser_ParaDefaultValue,
	FX2_Grand_Vibrato_ParaDefaultValue,
	FX2_90_Phaser_ParaDefaultValue,
	FX2_Green_Phaser_ParaDefaultValue,
	FX2_Revolver_ParaDefaultValue,
	FX2_Helicopter_ParaDefaultValue,
	FX2_Custom_Trem_ParaDefaultValue,
	FX2_Sweller_Press_ParaDefaultValue,
	FX2_Gated_Boost_ParaDefaultValue,
	FX2_Pitch_Shift_ParaDefaultValue,

	FX2_Precise_Attack_ParaDefaultValue,

	FX2_Sound_Clone1_ParaDefaultValue,
	FX2_Sound_Clone2_ParaDefaultValue,
	FX2_Sound_Clone3_ParaDefaultValue,
	FX2_Sound_Clone4_ParaDefaultValue,
	FX2_Sound_Clone5_ParaDefaultValue,
};

const uint16_t AMP_Tweed_Lux_ParaDefaultValue[] = {33, 60, 50};
const uint16_t AMP_Baseman_Norm_ParaDefaultValue[] = {28, 50, 50, 35, 50, 60};
const uint16_t AMP_Black_Twin_ParaDefaultValue[] = {35, 50, 60, 33, 70, 0 };
const uint16_t AMP_Voxy_30HW_Norm_ParaDefaultValue[] = {25, 50, 80, 1};
const uint16_t AMP_Jazz_Clean_ParaDefaultValue[] = {50, 1, 40, 50, 50};
const uint16_t AMP_Emperor_Clean_ParaDefaultValue[] = {50, 60, 50, 50, 60, 37};
const uint16_t AMP_Superstar_Clean_ParaDefaultValue[] = {37, 66, 50, 50, 40, 67};
const uint16_t AMP_Glacian_Clean_ParaDefaultValue[] = {31, 50, 50, 50, 50, 0 };
const uint16_t AMP_Tweed_Prince_ParaDefaultValue[] = {35, 50, 50};
const uint16_t AMP_Black_Prince_ParaDefaultValue[] = {45, 50, 50, 50};

const uint16_t AMP_Baseman_Bright_ParaDefaultValue[] = {50, 60, 35, 40, 65, 40};
const uint16_t AMP_Voxy_30HW_TB_ParaDefaultValue[] = {50, 50, 50, 50, 50, 0};
const uint16_t AMP_Emperor_Drive_ParaDefaultValue[] = {50, 50, 50, 37, 64, 33};
const uint16_t AMP_Superstar_Drive_ParaDefaultValue[] = {40, 50, 50, 50, 30, 50};
const uint16_t AMP_Marshell_45_ParaDefaultValue[] = {77, 50, 40, 50, 50, 50};
const uint16_t AMP_Marshell_45_Plus_ParaDefaultValue[] = {70, 50, 37, 36, 50, 50};
const uint16_t AMP_Marshell_45_Jump_ParaDefaultValue[] = {70, 50, 50, 50, 25, 50};
const uint16_t AMP_Marshell_50_ParaDefaultValue[] = {60, 50, 50, 30, 50, 50};
const uint16_t AMP_Marshell_50_Plus_ParaDefaultValue[] = {75, 50, 50, 50, 50, 50};
const uint16_t AMP_Marshell_50_Jump_ParaDefaultValue[] = {75, 50, 50, 50, 50, 50};
const uint16_t AMP_Hot_Kitty_Drive_ParaDefaultValue[] = {50, 60, 50, 70, 45, 70};
const uint16_t AMP_Messe_IIC_1_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t AMP_Messe_IIC_2_ParaDefaultValue[] = {50, 50, 50, 40, 50, 50};
const uint16_t AMP_Messe_IIC_3_ParaDefaultValue[] = {50, 50, 50, 63, 33, 35};
const uint16_t AMP_Soloist_100_Crunch_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t AMP_Marshell_800_ParaDefaultValue[] = {77, 50, 50, 50, 50, 50};
const uint16_t AMP_Fryman_B1_ParaDefaultValue[] = {50, 60, 50, 50, 64, 37};
const uint16_t AMP_Fryman_B2_ParaDefaultValue[] = {50, 60, 50, 60, 66, 35};
const uint16_t AMP_Glacian_Drive_ParaDefaultValue[] = {50, 50, 50, 50, 40, 50};

const uint16_t AMP_Marshell_900_ParaDefaultValue[] = {75, 50, 50, 50, 33, 50};
const uint16_t AMP_Dizzle_VH_B_ParaDefaultValue[] = {50, 50, 50, 40, 33, 65};
const uint16_t AMP_Dizzle_VH_S_ParaDefaultValue[] = {50, 65, 50, 50, 27, 50};
const uint16_t AMP_Engle_Saga_1_ParaDefaultValue[] = {60, 60, 50, 50, 35, 40};
const uint16_t AMP_Engle_Saga_2_ParaDefaultValue[] = {60, 65, 50, 50, 28, 40};
const uint16_t AMP_Fryman_HB_ParaDefaultValue[] = {50, 50, 50, 50, 43, 50};
const uint16_t AMP_Fryman_HB_Plus_ParaDefaultValue[] = {60, 50, 50, 50, 28, 40};
const uint16_t AMP_Eddie_51_ParaDefaultValue[] = {50, 60, 50, 40, 33, 60};
const uint16_t AMP_Soloist_100_Lead_ParaDefaultValue[] = {50, 75, 50, 50, 50, 30};
const uint16_t AMP_Messe_IV_Lead_1_ParaDefaultValue[] = {65, 50, 50, 35, 40, 50};
const uint16_t AMP_Messe_IV_Lead_2_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t AMP_Messe_IV_Lead_3_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t AMP_Tangerine_R100_ParaDefaultValue[] = {50, 30, 50, 25, 50};
const uint16_t AMP_Rector_Dual_V_ParaDefaultValue[] = {50, 50, 50, 50, 30, 50};
const uint16_t AMP_Rector_Dual_M_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t AMP_Dizzle_VH_Plus_B_ParaDefaultValue[] = {50, 50, 50, 50, 20, 65};
const uint16_t AMP_Dizzle_VH_Plus_S_ParaDefaultValue[] = {50, 50, 50, 50, 20, 75};
const uint16_t AMP_Boger_XT_Red_M_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};

const uint16_t AMP_Alchemy_Pre_ParaDefaultValue[] = {50, 1, 50, 30, 60};
const uint16_t AMP_Ampage_Classic_ParaDefaultValue[] = {40, 50, 27, 1, 50, 50};
const uint16_t AMP_Ampage_Flip_ParaDefaultValue[] = {50, 50, 50};
const uint16_t AMP_Voxy_Bass_ParaDefaultValue[] = {30, 45, 60};
const uint16_t AMP_Messe_Bass_400_ParaDefaultValue[] = {50, 50, 60, 50, 50};

const uint16_t AMP_Acoustic_Preamp_1_ParaDefaultValue[] = {80, 70, 55, 50, 50, 50};
const uint16_t AMP_Acoustic_Preamp_2_ParaDefaultValue[] = {80, 70, 55, 50, 50, 50};

const uint16_t AMP_Match_30_Clean_ParaDefaultValue[] = {20, 50, 50, 50, 50};

const uint16_t AMP_Sound_Clone6_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t AMP_Sound_Clone7_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t AMP_Sound_Clone8_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t AMP_Sound_Clone9_ParaDefaultValue[] = {50, 50, 50, 50, 50};
const uint16_t AMP_Sound_Clone10_ParaDefaultValue[] = {50, 50, 50, 50, 50};

const uint16_t *const AMP_ParaDefaultValue[] = {
	AMP_Tweed_Lux_ParaDefaultValue,
	AMP_Baseman_Norm_ParaDefaultValue,
	AMP_Black_Twin_ParaDefaultValue,
	AMP_Voxy_30HW_Norm_ParaDefaultValue,
	AMP_Jazz_Clean_ParaDefaultValue,
	AMP_Emperor_Clean_ParaDefaultValue,
	AMP_Superstar_Clean_ParaDefaultValue,
	AMP_Glacian_Clean_ParaDefaultValue,
	AMP_Tweed_Prince_ParaDefaultValue,
	AMP_Black_Prince_ParaDefaultValue,

	AMP_Baseman_Bright_ParaDefaultValue,
	AMP_Voxy_30HW_TB_ParaDefaultValue,
	AMP_Emperor_Drive_ParaDefaultValue,
	AMP_Superstar_Drive_ParaDefaultValue,
	AMP_Marshell_45_ParaDefaultValue,
	AMP_Marshell_45_Plus_ParaDefaultValue,
	AMP_Marshell_45_Jump_ParaDefaultValue,
	AMP_Marshell_50_ParaDefaultValue,
	AMP_Marshell_50_Plus_ParaDefaultValue,
	AMP_Marshell_50_Jump_ParaDefaultValue,
	AMP_Hot_Kitty_Drive_ParaDefaultValue,
	AMP_Messe_IIC_1_ParaDefaultValue,
	AMP_Messe_IIC_2_ParaDefaultValue,
	AMP_Messe_IIC_3_ParaDefaultValue,
	AMP_Soloist_100_Crunch_ParaDefaultValue,
	AMP_Marshell_800_ParaDefaultValue,
	AMP_Fryman_B1_ParaDefaultValue,
	AMP_Fryman_B2_ParaDefaultValue,
	AMP_Glacian_Drive_ParaDefaultValue,

	AMP_Marshell_900_ParaDefaultValue,
	AMP_Dizzle_VH_B_ParaDefaultValue,
	AMP_Dizzle_VH_S_ParaDefaultValue,
	AMP_Engle_Saga_1_ParaDefaultValue,
	AMP_Engle_Saga_2_ParaDefaultValue,
	AMP_Fryman_HB_ParaDefaultValue,
	AMP_Fryman_HB_Plus_ParaDefaultValue,
	AMP_Eddie_51_ParaDefaultValue,
	AMP_Soloist_100_Lead_ParaDefaultValue,
	AMP_Messe_IV_Lead_1_ParaDefaultValue,
	AMP_Messe_IV_Lead_2_ParaDefaultValue,
	AMP_Messe_IV_Lead_3_ParaDefaultValue,
	AMP_Tangerine_R100_ParaDefaultValue,
	AMP_Rector_Dual_V_ParaDefaultValue,
	AMP_Rector_Dual_M_ParaDefaultValue,
	AMP_Dizzle_VH_Plus_B_ParaDefaultValue,
	AMP_Dizzle_VH_Plus_S_ParaDefaultValue,
	AMP_Boger_XT_Red_M_ParaDefaultValue,

	AMP_Alchemy_Pre_ParaDefaultValue,
	AMP_Ampage_Classic_ParaDefaultValue,
	AMP_Ampage_Flip_ParaDefaultValue,
	AMP_Voxy_Bass_ParaDefaultValue,
	AMP_Messe_Bass_400_ParaDefaultValue,

	AMP_Acoustic_Preamp_1_ParaDefaultValue,
	AMP_Acoustic_Preamp_2_ParaDefaultValue,

	AMP_Match_30_Clean_ParaDefaultValue,
	AMP_Sound_Clone6_ParaDefaultValue,
	AMP_Sound_Clone7_ParaDefaultValue,
	AMP_Sound_Clone8_ParaDefaultValue,
	AMP_Sound_Clone9_ParaDefaultValue,
	AMP_Sound_Clone10_ParaDefaultValue,
};

const uint16_t NR_Smart_Gate_ParaDefaultValue[] = {20};
const uint16_t NR_Fast_Gate_ParaDefaultValue[] = {20, 0};

const uint16_t * const NR_ParaDefaultValue[]={
	NR_Smart_Gate_ParaDefaultValue, 
	NR_Fast_Gate_ParaDefaultValue,
};

const uint16_t CAB_Super_Zep_1x6_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Tweed_Chap_1x8_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Black_Lux_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Black_Vint_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Glacian_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Bad_Kitty_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Voxy_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Tweed_Lux_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_Ace_20_1x12_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_UK_G12M_1x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Voxy_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Emperor_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Jazz_Twin_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Black_Twin_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Tweed_Super_2x10_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Boutique_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Baseman_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Superb_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Superstar_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Twin_Rock_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Bluesky_2x12_ParaDefaultValue[] = {6, 50, 10, 15, 60, 0, 1801};
const uint16_t CAB_Baseman_4x10_ParaDefaultValue[] = {1, 50, 30, 15, 60, 0, 1801};
const uint16_t CAB_UK_Lead_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_UK_Trad_2x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_UK_Modern_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_UK_Green_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Eddie_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Rector_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Boger_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Engle_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Urban_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Soloist_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Tang_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Hiway_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_UK_Black_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_The_Way_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Dizzle_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Triple_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_UK_T75_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_US_King_4x12_ParaDefaultValue[] = {9, 50, 0, 45, 75, 0, 1801};
const uint16_t CAB_Adam_1x15_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Worker_1x15_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Flip_Top_1x15_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_US_Bass_2x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Mark_2x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Adam_4x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Ampage_4x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Worker_4x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Hacker_4x12_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Ampage_8x10_ParaDefaultValue[] = {5, 50, 0, 50, 70, 0, 1801};
const uint16_t CAB_Dreadnought_1_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Dreadnought_2_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Orchestal_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Jumbo_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Hum_Bird_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Auditorium_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Classical_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Mandolin_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Fretless_Bass_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_Double_Bass_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};

const uint16_t CAB_User_IR_1_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_2_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_3_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_4_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_5_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_6_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_7_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_8_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_9_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};
const uint16_t CAB_User_IR_10_ParaDefaultValue[] = {0, 50, 50, 50, 50, 0, 1801};

const uint16_t *const CAB_ParaDefaultValue[] = {
	CAB_Super_Zep_1x6_ParaDefaultValue,
	CAB_Tweed_Chap_1x8_ParaDefaultValue,
	CAB_Black_Lux_1x12_ParaDefaultValue,
	CAB_Black_Vint_1x12_ParaDefaultValue,
	CAB_Glacian_1x12_ParaDefaultValue,
	CAB_Bad_Kitty_1x12_ParaDefaultValue,
	CAB_Voxy_1x12_ParaDefaultValue,
	CAB_Tweed_Lux_1x12_ParaDefaultValue,
	CAB_Ace_20_1x12_ParaDefaultValue,
	CAB_UK_G12M_1x12_ParaDefaultValue,
	CAB_Voxy_2x12_ParaDefaultValue,
	CAB_Emperor_2x12_ParaDefaultValue,
	CAB_Jazz_Twin_2x12_ParaDefaultValue,
	CAB_Black_Twin_2x12_ParaDefaultValue,
	CAB_Tweed_Super_2x10_ParaDefaultValue,
	CAB_Boutique_2x12_ParaDefaultValue,
	CAB_Baseman_2x12_ParaDefaultValue,
	CAB_Superb_2x12_ParaDefaultValue,
	CAB_Superstar_2x12_ParaDefaultValue,
	CAB_Twin_Rock_2x12_ParaDefaultValue,
	CAB_Bluesky_2x12_ParaDefaultValue,
	CAB_Baseman_4x10_ParaDefaultValue,
	CAB_UK_Lead_4x12_ParaDefaultValue,
	CAB_UK_Trad_2x12_ParaDefaultValue,
	CAB_UK_Modern_4x12_ParaDefaultValue,
	CAB_UK_Green_4x12_ParaDefaultValue,
	CAB_Eddie_4x12_ParaDefaultValue,
	CAB_Rector_4x12_ParaDefaultValue,
	CAB_Boger_4x12_ParaDefaultValue,
	CAB_Engle_4x12_ParaDefaultValue,
	CAB_Urban_4x12_ParaDefaultValue,
	CAB_Soloist_4x12_ParaDefaultValue,
	CAB_Tang_4x12_ParaDefaultValue,
	CAB_Hiway_4x12_ParaDefaultValue,
	CAB_UK_Black_4x12_ParaDefaultValue,
	CAB_The_Way_4x12_ParaDefaultValue,
	CAB_Dizzle_4x12_ParaDefaultValue,
	CAB_Triple_4x12_ParaDefaultValue,
	CAB_UK_T75_4x12_ParaDefaultValue,
	CAB_US_King_4x12_ParaDefaultValue,
	CAB_Adam_1x15_ParaDefaultValue,
	CAB_Worker_1x15_ParaDefaultValue,
	CAB_Flip_Top_1x15_ParaDefaultValue,
	CAB_US_Bass_2x10_ParaDefaultValue,
	CAB_Mark_2x10_ParaDefaultValue,
	CAB_Adam_4x10_ParaDefaultValue,
	CAB_Ampage_4x10_ParaDefaultValue,
	CAB_Worker_4x10_ParaDefaultValue,
	CAB_Hacker_4x12_ParaDefaultValue,
	CAB_Ampage_8x10_ParaDefaultValue,
	CAB_Dreadnought_1_ParaDefaultValue,
	CAB_Dreadnought_2_ParaDefaultValue,
	CAB_Orchestal_ParaDefaultValue,
	CAB_Jumbo_ParaDefaultValue,
	CAB_Hum_Bird_ParaDefaultValue,
	CAB_Auditorium_ParaDefaultValue,
	CAB_Classical_ParaDefaultValue,
	CAB_Mandolin_ParaDefaultValue,
	CAB_Fretless_Bass_ParaDefaultValue,
	CAB_Double_Bass_ParaDefaultValue,
	CAB_User_IR_1_ParaDefaultValue,
	CAB_User_IR_2_ParaDefaultValue,
	CAB_User_IR_3_ParaDefaultValue,
	CAB_User_IR_4_ParaDefaultValue,
	CAB_User_IR_5_ParaDefaultValue,
	CAB_User_IR_6_ParaDefaultValue,
	CAB_User_IR_7_ParaDefaultValue,
	CAB_User_IR_8_ParaDefaultValue,
	CAB_User_IR_9_ParaDefaultValue,
	CAB_User_IR_10_ParaDefaultValue,
};

const uint16_t EQ_Guitar_EQ_1_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t EQ_Guitar_EQ_2_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t EQ_Bass_EQ_1_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t EQ_Bass_EQ_2_ParaDefaultValue[] = {50, 50, 50, 50, 50, 50};
const uint16_t EQ_Para_EQ_ParaDefaultValue[] = {15, 9, 12, 30, 9, 12, 10, 9, 12, 31, 9, 12, 12, 12, 50};
const uint16_t EQ_Graphic_EQ_ParaDefaultValue[] = {12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 50};
const uint16_t EQ_V_EQ_ParaDefaultValue[] = {50, 50, 50, 50, 50};

const uint16_t * const EQ_ParaDefaultValue[]={
	EQ_Guitar_EQ_1_ParaDefaultValue,
	EQ_Guitar_EQ_2_ParaDefaultValue,
	EQ_Bass_EQ_1_ParaDefaultValue,
	EQ_Bass_EQ_2_ParaDefaultValue,
	EQ_Para_EQ_ParaDefaultValue,
	EQ_Graphic_EQ_ParaDefaultValue,
	EQ_V_EQ_ParaDefaultValue,
};

const uint16_t FX3_Aozora_Chorus_ParaDefaultValue[] = {70, 20, 50, 0};
const uint16_t FX3_Grand_Choruium_ParaDefaultValue[] = {70, 10, 60, 0};
const uint16_t FX3_Liquid_C_ParaDefaultValue[] = {0};
const uint16_t FX3_Choruium_B_ParaDefaultValue[] = {60, 30, 80, 0};
const uint16_t FX3_Detune_ParaDefaultValue[] = {75, 50, 50};
const uint16_t FX3_Jetter_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX3_Jetter_B_ParaDefaultValue[] = {60, 20, 27, 30, 0};
const uint16_t FX3_Jetter_N_ParaDefaultValue[] = {60, 20, 50, 30, 0};
const uint16_t FX3_Trem_Jet_ParaDefaultValue[] = {50, 20, 30, 70, 30, 0, 0};
const uint16_t FX3_Pulser_ParaDefaultValue[] = {65, 20, 0};
const uint16_t FX3_Grand_Vibrato_ParaDefaultValue[] = {70, 20, 80, 0};
const uint16_t FX3_Shiver_T_ParaDefaultValue[] = {50, 10, 50, 0};
const uint16_t FX3_90_Phaser_ParaDefaultValue[] = {30, 0};
const uint16_t FX3_Green_Phaser_ParaDefaultValue[] = {80, 40, 0};
const uint16_t FX3_Revolver_ParaDefaultValue[] = {70, 20, 80, 0, 0};
const uint16_t FX3_Helicopter_ParaDefaultValue[] = {60, 20, 0};
const uint16_t FX3_Custom_Trem_ParaDefaultValue[] = {70, 20, 80, 50, 0, 50, 0};

const uint16_t FX3_Acoustic_Refiner_ParaDefaultValue[] = {50};
const uint16_t FX3_AC_Sim_ParaDefaultValue[] = {50, 50, 50, 2};
const uint16_t FX3_Toucher_ParaDefaultValue[] = {50, 80, 50, 100, 0};
const uint16_t FX3_Crier_ParaDefaultValue[] = {50, 30, 50, 25, 70, 60, 0};
const uint16_t FX3_Clean_Octa_ParaDefaultValue[] = {50, 50, 50};
const uint16_t FX3_Harmony_ParaDefaultValue[] = {12, 12, 50, 50, 50};
const uint16_t FX3_Telephone_Line_ParaDefaultValue[] = {15, 50};
const uint16_t FX3_Satisfaction_ParaDefaultValue[] = {50, 50, 50, 50};
const uint16_t FX3_Path_Filter_ParaDefaultValue[] = {8, 27, 40, 77, 10, 0};
const uint16_t FX3_Bit_Krusher_ParaDefaultValue[] = {70, 50, 20, 33, 63};
const uint16_t FX3_Ring_Mod_ParaDefaultValue[] = {75, 85, 0, 75};
const uint16_t FX3_Sweller_ParaDefaultValue[] = {1000-80, 0};
const uint16_t FX3_Classic_PS_ParaDefaultValue[] = {2, 0, 100, 100};

const uint16_t *const FX3_ParaDefaultValue[] = {
	FX3_Aozora_Chorus_ParaDefaultValue,
	FX3_Grand_Choruium_ParaDefaultValue,
	FX3_Liquid_C_ParaDefaultValue,
	FX3_Choruium_B_ParaDefaultValue,
	FX3_Detune_ParaDefaultValue,
	FX3_Jetter_ParaDefaultValue,
	FX3_Jetter_B_ParaDefaultValue,
	FX3_Jetter_N_ParaDefaultValue,
	FX3_Trem_Jet_ParaDefaultValue,
	FX3_Pulser_ParaDefaultValue,
	FX3_Grand_Vibrato_ParaDefaultValue,
	FX3_Shiver_T_ParaDefaultValue,
	FX3_90_Phaser_ParaDefaultValue,
	FX3_Green_Phaser_ParaDefaultValue,
	FX3_Revolver_ParaDefaultValue,
	FX3_Helicopter_ParaDefaultValue,
	FX3_Custom_Trem_ParaDefaultValue,

	FX3_Acoustic_Refiner_ParaDefaultValue,
	FX3_AC_Sim_ParaDefaultValue,
	FX3_Toucher_ParaDefaultValue,
	FX3_Crier_ParaDefaultValue,
	FX3_Clean_Octa_ParaDefaultValue,
	FX3_Harmony_ParaDefaultValue,
	FX3_Telephone_Line_ParaDefaultValue,
	FX3_Satisfaction_ParaDefaultValue,
	FX3_Path_Filter_ParaDefaultValue,
	FX3_Bit_Krusher_ParaDefaultValue,
	FX3_Ring_Mod_ParaDefaultValue,
	FX3_Sweller_ParaDefaultValue,
	FX3_Classic_PS_ParaDefaultValue,
};

const uint16_t DLY_Sweetie_ParaDefaultValue[] = {40, 50, 450-20, 0, 0};
const uint16_t DLY_Recaller_ParaDefaultValue[] = {40, 50, 450-20, 0, 0};
const uint16_t DLY_Pure_Eko_ParaDefaultValue[] = {20, 40, 450-20, 0, 0};
const uint16_t DLY_Analog_Eko_ParaDefaultValue[] = {30, 40, 450-20, 0, 0};
const uint16_t DLY_Mag_Eko_ParaDefaultValue[] = {30, 40, 450-20, 0, 0};
const uint16_t DLY_Tube_Eko_ParaDefaultValue[] = {30, 40, 450-20, 0, 0};
const uint16_t DLY_Backmask_ParaDefaultValue[] = {50, 50, 450-20, 0, 0};
const uint16_t DLY_Ping_Pong_ParaDefaultValue[] = {20, 40, 450-20, 0, 0};
const uint16_t DLY_Multi_Head_ParaDefaultValue[] = {30, 50, 450-20, 55, 4, 0, 0};
const uint16_t DLY_Slapback_ParaDefaultValue[] = {50, 50, 150-20, 0};
const uint16_t DLY_Vintage_Rack_ParaDefaultValue[] = {50, 50, 300-20, 50, 50, 0, 0};
const uint16_t DLY_Sweep_Eko_ParaDefaultValue[] = {50, 50, 300-20, 50, 50, 0, 0, 0};
const uint16_t DLY_Trem_Eko_ParaDefaultValue[] = {50, 50, 450-20, 60, 45, 0, 0, 0};
const uint16_t DLY_Lofi_Eko_ParaDefaultValue[] = {33, 50, 450-20, 50, 50, 0, 0};
const uint16_t DLY_Ring_Eko_ParaDefaultValue[] = {50, 50, 450-20, 50, 50, 50, 0, 0};
const uint16_t DLY_Ekoverb_ParaDefaultValue[] = {35, 50, 450-20, 70, 50, 70, 0, 0};
const uint16_t DLY_2290_Mod_ParaDefaultValue[] = {20, 20, 500-20, 9, 50, 2, 0, 0, 50, 0, 0};

const uint16_t *const DLY_ParaDefaultValue[] = {
	DLY_Sweetie_ParaDefaultValue,
	DLY_Recaller_ParaDefaultValue,
	DLY_Pure_Eko_ParaDefaultValue,
	DLY_Analog_Eko_ParaDefaultValue,
	DLY_Mag_Eko_ParaDefaultValue,
	DLY_Tube_Eko_ParaDefaultValue,
	DLY_Backmask_ParaDefaultValue,
	DLY_Ping_Pong_ParaDefaultValue,
	DLY_Multi_Head_ParaDefaultValue,
	DLY_Slapback_ParaDefaultValue,
	DLY_Vintage_Rack_ParaDefaultValue,
	DLY_Sweep_Eko_ParaDefaultValue,
	DLY_Trem_Eko_ParaDefaultValue,
	DLY_Lofi_Eko_ParaDefaultValue,
	DLY_Ring_Eko_ParaDefaultValue,
	DLY_Ekoverb_ParaDefaultValue,
	DLY_2290_Mod_ParaDefaultValue,
};

const uint16_t RVB_Room_ParaDefaultValue[] = {50, 40, 60, 0};
const uint16_t RVB_Hall_ParaDefaultValue[] = {40, 40, 70, 0};
const uint16_t RVB_Church_ParaDefaultValue[] = {40, 40, 70, 0};
const uint16_t RVB_Plate_ParaDefaultValue[] = {40, 50, 50, 0};
const uint16_t RVB_Spring_ParaDefaultValue[] = {50, 50, 50, 0};
const uint16_t RVB_Izumi_ParaDefaultValue[] = {50, 70, 0};
const uint16_t RVB_Northstar_ParaDefaultValue[] = {50, 70, 0};
const uint16_t RVB_Oceandeep_ParaDefaultValue[] = {50, 70, 0};
const uint16_t RVB_Sweet_Space_ParaDefaultValue[] = {50, 30, 50, 80, 60, 0};
const uint16_t RVB_Shimmer_ParaDefaultValue[] = {50, 40, 50, 30, 40, 0};
const uint16_t RVB_Cloud_ParaDefaultValue[] = {25, 30, 90, 0, 0, 100, 0};

const uint16_t * const RVB_ParaDefaultValue[]={
	RVB_Room_ParaDefaultValue,
	RVB_Hall_ParaDefaultValue,
	RVB_Church_ParaDefaultValue,
	RVB_Plate_ParaDefaultValue,
	RVB_Spring_ParaDefaultValue,
	RVB_Izumi_ParaDefaultValue,
	RVB_Northstar_ParaDefaultValue,
	RVB_Oceandeep_ParaDefaultValue,
	RVB_Sweet_Space_ParaDefaultValue,
	RVB_Shimmer_ParaDefaultValue,
	RVB_Cloud_ParaDefaultValue,
};

const uint16_t * const * const ParaDefaultValue[MAX_ALGOR_NUM]={
	FX1_ParaDefaultValue,
	FX2_ParaDefaultValue,
	AMP_ParaDefaultValue,
	NR_ParaDefaultValue,
	CAB_ParaDefaultValue,
	EQ_ParaDefaultValue,
	FX3_ParaDefaultValue,
	DLY_ParaDefaultValue,
	RVB_ParaDefaultValue,
	NULL,
	NULL,
	NULL,
};
const uint16_t algorithmParaAlgorCun2[MAX_ALGOR_NUM] ={
	FX1_ALGOR_AMOUNT,FX2_DRV_ALGOR_AMOUNT,AMP_ALGOR_AMOUNT,	
	NR_ALGOR_AMOUNT,IR_CAB_ALGOR_AMOUNT	,EQ_ALGOR_AMOUNT,		
	FX3_MOD_ALGOR_AMOUNT,DLY_ALGOR_AMOUNT,	REVB_ALGOR_AMOUNT,	
	DRUM_ALGOR_AMOUNT,	LOOP_ALGOR_AMOUNT,	Tuner_ALGOR_AMOUNT,	
};

uint16_t GetParaDefaultValue(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	const CustomEffectInfo_t *ce = CustomEffectFind(algorType, algor);
	if (ce != NULL)
		return CustomEffectParamDefault(ce, ParaNum);
	return (ParaDefaultValue[algorType][algor][ParaNum]);
}
