/*
 * 列出指定效果算法支持节拍同步的参数及对应取值上限。
 * Lists the tempo-synchronized parameters of an effect algorithm and their value limits.
 */

#define APP_ASSERT_FILE "..\\..\\Drivers\\audio\\SyncTab.c"
#include "SyncTab.h"
#include "custom_effects.h"
const uint8_t FX1_Comprosso_SyncTab[] = {0, 0};
const uint8_t FX1_Squeezer_SyncTab[] = {0, 0, 0, 0, 0, 0, 0};
const uint8_t FX1_Affinity_Boost_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_FET_Boost_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_Enhancer_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Smart_Gate_SyncTab[] = {0};
const uint8_t FX1_Fast_Gate_SyncTab[] = {0, 0};

const uint8_t FX1_AC_Sim_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_Toucher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Crier_SyncTab[] = {0, 0, 0, 0, 0, 0, 2};
const uint8_t FX1_Voxy_Wah_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Cry_Wah_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Bass_Press_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Clean_Octa_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Harmony_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Telephone_Line_SyncTab[] = {0, 0};
const uint8_t FX1_Satisfaction_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_Path_Filter_SyncTab[] = {0, 0, 0, 0, 0, 5};
const uint8_t FX1_Bit_Krusher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Ring_Mod_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_Classic_PS_SyncTab[] = {0, 0, 0, 0};

const uint8_t FX1_Green_Drive_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Super_Drive_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Screamood_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Zen_Garden_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX1_Big_Pie_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Face_Fuzz_SyncTab[] = {0, 0};
const uint8_t FX1_Bend_Fuzz_SyncTab[] = {0, 0};
const uint8_t FX1_Black_Tail_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Smooth_Dist_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Governor_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Crunchist_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Bass_Crusher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Solid_Steel_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Magic_T_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Blues_Butter_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Dr_Dot_Blues_SyncTab[] = {0, 0, 0};

const uint8_t FX1_Aozora_Chorus_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX1_Grand_Choruium_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX1_Liquid_C_SyncTab[] = {0};
const uint8_t FX1_Choruium_B_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX1_Detune_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Jetter_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX1_Jetter_B_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX1_Pulser_SyncTab[] = {0, 0, 2};
const uint8_t FX1_Grand_Vibrato_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX1_90_Phaser_SyncTab[] = {0, 1};
const uint8_t FX1_Green_Phaser_SyncTab[] = {0, 0, 2};
const uint8_t FX1_Revolver_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX1_Helicopter_SyncTab[] = {0, 0, 2};
const uint8_t FX1_Custom_Trem_SyncTab[] = {0, 0, 0, 0, 0, 0, 2};

const uint8_t FX1_Sweller_SyncTab[] = {0, 0};
const uint8_t FX1_Gated_Boost_SyncTab[] = {0, 0, 0};
const uint8_t FX1_Pitch_Shift_SyncTab[] = {0, 0, 0, 0};

const uint8_t FX1_Precise_Attack_SyncTab[] = {0, 0, 0, 0, 0};

const uint8_t FX1_Sound_Clone1_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Sound_Clone2_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Sound_Clone3_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Sound_Clone4_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX1_Sound_Clone5_SyncTab[] = {0, 0, 0, 0, 0};

const uint8_t *FX1_SyncTab[] = {
	FX1_Comprosso_SyncTab,
	FX1_Squeezer_SyncTab,
	FX1_Affinity_Boost_SyncTab,
	FX1_FET_Boost_SyncTab,
	FX1_Enhancer_SyncTab,
	FX1_Smart_Gate_SyncTab,
	FX1_Fast_Gate_SyncTab,
	FX1_AC_Sim_SyncTab,
	FX1_Toucher_SyncTab,
	FX1_Crier_SyncTab,
	FX1_Voxy_Wah_SyncTab,
	FX1_Cry_Wah_SyncTab,
	FX1_Bass_Press_SyncTab,
	FX1_Clean_Octa_SyncTab,
	FX1_Harmony_SyncTab,
	FX1_Telephone_Line_SyncTab,
	FX1_Satisfaction_SyncTab,
	FX1_Path_Filter_SyncTab,
	FX1_Bit_Krusher_SyncTab,
	FX1_Ring_Mod_SyncTab,
	FX1_Classic_PS_SyncTab,
	FX1_Green_Drive_SyncTab,
	FX1_Super_Drive_SyncTab,
	FX1_Screamood_SyncTab,
	FX1_Zen_Garden_SyncTab,
	FX1_Big_Pie_SyncTab,
	FX1_Face_Fuzz_SyncTab,
	FX1_Bend_Fuzz_SyncTab,
	FX1_Black_Tail_SyncTab,
	FX1_Smooth_Dist_SyncTab,
	FX1_Governor_SyncTab,
	FX1_Crunchist_SyncTab,
	FX1_Bass_Crusher_SyncTab,
	FX1_Solid_Steel_SyncTab,
	FX1_Magic_T_SyncTab,
	FX1_Blues_Butter_SyncTab,
	FX1_Dr_Dot_Blues_SyncTab,
	FX1_Aozora_Chorus_SyncTab,
	FX1_Grand_Choruium_SyncTab,
	FX1_Liquid_C_SyncTab,
	FX1_Choruium_B_SyncTab,
	FX1_Detune_SyncTab,
	FX1_Jetter_SyncTab,
	FX1_Jetter_B_SyncTab,
	FX1_Pulser_SyncTab,
	FX1_Grand_Vibrato_SyncTab,
	FX1_90_Phaser_SyncTab,
	FX1_Green_Phaser_SyncTab,
	FX1_Revolver_SyncTab,
	FX1_Helicopter_SyncTab,
	FX1_Custom_Trem_SyncTab,
	FX1_Sweller_SyncTab,
	FX1_Gated_Boost_SyncTab,
	FX1_Pitch_Shift_SyncTab,
	FX1_Precise_Attack_SyncTab,
	FX1_Sound_Clone1_SyncTab,
	FX1_Sound_Clone2_SyncTab,
	FX1_Sound_Clone3_SyncTab,
	FX1_Sound_Clone4_SyncTab,
	FX1_Sound_Clone5_SyncTab,
};

const uint16_t FX1_Comprosso_Max[] = {100, 100};
const uint16_t FX1_Squeezer_Max[] = {100, 100, 100, 100, 100, 100, 100};
const uint16_t FX1_Affinity_Boost_Max[] = {100, 100, 100, 100};
const uint16_t FX1_FET_Boost_Max[] = {100, 100, 100, 1};
const uint16_t FX1_Enhancer_Max[] = {1, 1, 100};
const uint16_t FX1_Smart_Gate_Max[] = {100};
const uint16_t FX1_Fast_Gate_Max[] = {100, 1};

const uint16_t FX1_AC_Sim_Max[] = {100, 100, 100, 3};
const uint16_t FX1_Toucher_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX1_Crier_Max[] = {100, 100, 100, 100, 100, 100, 1};
const uint16_t FX1_Voxy_Wah_Max[] = {100, 100, 100};
const uint16_t FX1_Cry_Wah_Max[] = {100, 100, 100};
const uint16_t FX1_Bass_Press_Max[] = {100, 100, 100};
const uint16_t FX1_Clean_Octa_Max[] = {100, 100, 100};
const uint16_t FX1_Harmony_Max[] = {24, 24, 100, 100, 100};
const uint16_t FX1_Telephone_Line_Max[] = {100, 100};
const uint16_t FX1_Satisfaction_Max[] = {100, 100, 100, 100};
const uint16_t FX1_Path_Filter_Max[] = {100, 100, 100, 100, 100, 1};
const uint16_t FX1_Bit_Krusher_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Ring_Mod_Max[] = {100, 100, 100, 100};
const uint16_t FX1_Classic_PS_Max[] = {5, 100, 100, 100};

const uint16_t FX1_Green_Drive_Max[] = {100, 100, 100};
const uint16_t FX1_Super_Drive_Max[] = {100, 100, 100};
const uint16_t FX1_Screamood_Max[] = {100, 100, 100, 1, 1};
const uint16_t FX1_Zen_Garden_Max[] = {100, 100, 100, 100};
const uint16_t FX1_Big_Pie_Max[] = {100, 100, 100};
const uint16_t FX1_Face_Fuzz_Max[] = {100, 100};
const uint16_t FX1_Bend_Fuzz_Max[] = {100, 100};
const uint16_t FX1_Black_Tail_Max[] = {100, 100, 100};
const uint16_t FX1_Smooth_Dist_Max[] = {100, 100, 100};
const uint16_t FX1_Governor_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Crunchist_Max[] = {100, 100, 100};
const uint16_t FX1_Bass_Crusher_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Solid_Steel_Max[] = {100, 100, 100, 2, 100};
const uint16_t FX1_Magic_T_Max[] = {100, 100, 100, 100, 2};
const uint16_t FX1_Blues_Butter_Max[] = {100, 100, 100};
const uint16_t FX1_Dr_Dot_Blues_Max[] = {100, 100, 100};

const uint16_t FX1_Aozora_Chorus_Max[] = {100, 100, 100, 1};
const uint16_t FX1_Grand_Choruium_Max[] = {100, 100, 100, 1};
const uint16_t FX1_Liquid_C_Max[] = {3};
const uint16_t FX1_Choruium_B_Max[] = {100, 100, 100, 1};
const uint16_t FX1_Detune_Max[] = {100, 100, 100};
const uint16_t FX1_Jetter_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX1_Jetter_B_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX1_Pulser_Max[] = {100, 100, 1};
const uint16_t FX1_Grand_Vibrato_Max[] = {100, 100, 100, 1};
const uint16_t FX1_90_Phaser_Max[] = {100, 1};
const uint16_t FX1_Green_Phaser_Max[] = {100, 100, 1};
const uint16_t FX1_Revolver_Max[] = {100, 100, 100, 1, 1};
const uint16_t FX1_Helicopter_Max[] = {100, 100, 1};
const uint16_t FX1_Custom_Trem_Max[] = {100, 100, 100, 100, 3, 100, 1};

const uint16_t FX1_Sweller_Max[] = {3920, 2};
const uint16_t FX1_Gated_Boost_Max[] = {100, 100, 100};
const uint16_t FX1_Pitch_Shift_Max[] = {48, 100, 100, 100};

const uint16_t FX1_Precise_Attack_Max[] = {100, 100, 100, 5, 100};

const uint16_t FX1_Sound_Clone1_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Sound_Clone2_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Sound_Clone3_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Sound_Clone4_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX1_Sound_Clone5_Max[] = {100, 100, 100, 100, 100};

const uint16_t *FX1_Max[] = {
	FX1_Comprosso_Max,
	FX1_Squeezer_Max,
	FX1_Affinity_Boost_Max,
	FX1_FET_Boost_Max,
	FX1_Enhancer_Max,
	FX1_Smart_Gate_Max,
	FX1_Fast_Gate_Max,
	FX1_AC_Sim_Max,
	FX1_Toucher_Max,
	FX1_Crier_Max,
	FX1_Voxy_Wah_Max,
	FX1_Cry_Wah_Max,
	FX1_Bass_Press_Max,
	FX1_Clean_Octa_Max,
	FX1_Harmony_Max,
	FX1_Telephone_Line_Max,
	FX1_Satisfaction_Max,
	FX1_Path_Filter_Max,
	FX1_Bit_Krusher_Max,
	FX1_Ring_Mod_Max,
	FX1_Classic_PS_Max,
	FX1_Green_Drive_Max,
	FX1_Super_Drive_Max,
	FX1_Screamood_Max,
	FX1_Zen_Garden_Max,
	FX1_Big_Pie_Max,
	FX1_Face_Fuzz_Max,
	FX1_Bend_Fuzz_Max,
	FX1_Black_Tail_Max,
	FX1_Smooth_Dist_Max,
	FX1_Governor_Max,
	FX1_Crunchist_Max,
	FX1_Bass_Crusher_Max,
	FX1_Solid_Steel_Max,
	FX1_Magic_T_Max,
	FX1_Blues_Butter_Max,
	FX1_Dr_Dot_Blues_Max,
	FX1_Aozora_Chorus_Max,
	FX1_Grand_Choruium_Max,
	FX1_Liquid_C_Max,
	FX1_Choruium_B_Max,
	FX1_Detune_Max,
	FX1_Jetter_Max,
	FX1_Jetter_B_Max,
	FX1_Pulser_Max,
	FX1_Grand_Vibrato_Max,
	FX1_90_Phaser_Max,
	FX1_Green_Phaser_Max,
	FX1_Revolver_Max,
	FX1_Helicopter_Max,
	FX1_Custom_Trem_Max,
	FX1_Sweller_Max,
	FX1_Gated_Boost_Max,
	FX1_Pitch_Shift_Max,
	FX1_Precise_Attack_Max,
	FX1_Sound_Clone1_Max,
	FX1_Sound_Clone2_Max,
	FX1_Sound_Clone3_Max,
	FX1_Sound_Clone4_Max,
	FX1_Sound_Clone5_Max,
};

const uint8_t FX2_Green_Drive_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Super_Drive_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Screamood_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Zen_Garden_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_Big_Pie_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Face_Fuzz_SyncTab[] = {0, 0};
const uint8_t FX2_Bend_Fuzz_SyncTab[] = {0, 0};
const uint8_t FX2_Black_Tail_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Smooth_Dist_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Governor_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Crunchist_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Bass_Crusher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Solid_Steel_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Magic_T_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Blues_Butter_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Dr_Dot_Blues_SyncTab[] = {0, 0, 0};

const uint8_t FX2_Comprosso_SyncTab[] = {0, 0};
const uint8_t FX2_Squeezer_SyncTab[] = {0, 0, 0, 0, 0, 0, 0};
const uint8_t FX2_Affinity_Boost_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_FET_Boost_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_Enhancer_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Smart_Gate_SyncTab[] = {0};
const uint8_t FX2_Fast_Gate_SyncTab[] = {0, 0};

const uint8_t FX2_AC_Sim_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_Toucher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Crier_SyncTab[] = {0, 0, 0, 0, 0, 0, 2};
const uint8_t FX2_Voxy_Wah_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Cry_Wah_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Bass_Press_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Clean_Octa_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Harmony_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Telephone_Line_SyncTab[] = {0, 0};
const uint8_t FX2_Satisfaction_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_Path_Filter_SyncTab[] = {0, 0, 0, 0, 0, 5};
const uint8_t FX2_Bit_Krusher_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Ring_Mod_SyncTab[] = {0, 0, 0, 0};
const uint8_t FX2_Classic_PS_SyncTab[] = {0, 0, 0, 0};

const uint8_t FX2_Aozora_Chorus_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX2_Grand_Choruium_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX2_Liquid_C_SyncTab[] = {0};
const uint8_t FX2_Choruium_B_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX2_Detune_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Jetter_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX2_Jetter_B_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX2_Pulser_SyncTab[] = {0, 0, 2};
const uint8_t FX2_Grand_Vibrato_SyncTab[] = {0, 0, 0, 2};
const uint8_t FX2_90_Phaser_SyncTab[] = {0, 1};
const uint8_t FX2_Green_Phaser_SyncTab[] = {0, 0, 2};
const uint8_t FX2_Revolver_SyncTab[] = {0, 0, 0, 0, 2};
const uint8_t FX2_Helicopter_SyncTab[] = {0, 0, 2};
const uint8_t FX2_Custom_Trem_SyncTab[] = {0, 0, 0, 0, 0, 0, 2};

const uint8_t FX2_Sweller_SyncTab[] = {0, 0};
const uint8_t FX2_Gated_Boost_SyncTab[] = {0, 0, 0};
const uint8_t FX2_Pitch_Shift_SyncTab[] = {0, 0, 0, 0};

const uint8_t FX2_Precise_Attack_SyncTab[] = {0, 0, 0, 0, 0};

const uint8_t FX2_Sound_Clone1_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Sound_Clone2_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Sound_Clone3_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Sound_Clone4_SyncTab[] = {0, 0, 0, 0, 0};
const uint8_t FX2_Sound_Clone5_SyncTab[] = {0, 0, 0, 0, 0};

const uint8_t *FX2_SyncTab[] = {
	FX2_Green_Drive_SyncTab,
	FX2_Super_Drive_SyncTab,
	FX2_Screamood_SyncTab,
	FX2_Zen_Garden_SyncTab,
	FX2_Big_Pie_SyncTab,
	FX2_Face_Fuzz_SyncTab,
	FX2_Bend_Fuzz_SyncTab,
	FX2_Black_Tail_SyncTab,
	FX2_Smooth_Dist_SyncTab,
	FX2_Governor_SyncTab,
	FX2_Crunchist_SyncTab,
	FX2_Bass_Crusher_SyncTab,
	FX2_Solid_Steel_SyncTab,
	FX2_Magic_T_SyncTab,
	FX2_Blues_Butter_SyncTab,
	FX2_Dr_Dot_Blues_SyncTab,
	FX2_Comprosso_SyncTab,
	FX2_Squeezer_SyncTab,
	FX2_Affinity_Boost_SyncTab,
	FX2_FET_Boost_SyncTab,
	FX2_Enhancer_SyncTab,
	FX2_Smart_Gate_SyncTab,
	FX2_Fast_Gate_SyncTab,
	FX2_AC_Sim_SyncTab,
	FX2_Toucher_SyncTab,
	FX2_Crier_SyncTab,
	FX2_Voxy_Wah_SyncTab,
	FX2_Cry_Wah_SyncTab,
	FX2_Bass_Press_SyncTab,
	FX2_Clean_Octa_SyncTab,
	FX2_Harmony_SyncTab,
	FX2_Telephone_Line_SyncTab,
	FX2_Satisfaction_SyncTab,
	FX2_Path_Filter_SyncTab,
	FX2_Bit_Krusher_SyncTab,
	FX2_Ring_Mod_SyncTab,
	FX2_Classic_PS_SyncTab,
	FX2_Aozora_Chorus_SyncTab,
	FX2_Grand_Choruium_SyncTab,
	FX2_Liquid_C_SyncTab,
	FX2_Choruium_B_SyncTab,
	FX2_Detune_SyncTab,
	FX2_Jetter_SyncTab,
	FX2_Jetter_B_SyncTab,
	FX2_Pulser_SyncTab,
	FX2_Grand_Vibrato_SyncTab,
	FX2_90_Phaser_SyncTab,
	FX2_Green_Phaser_SyncTab,
	FX2_Revolver_SyncTab,
	FX2_Helicopter_SyncTab,
	FX2_Custom_Trem_SyncTab,
	FX2_Sweller_SyncTab,
	FX2_Gated_Boost_SyncTab,
	FX2_Pitch_Shift_SyncTab,
	FX2_Precise_Attack_SyncTab,
	FX2_Sound_Clone1_SyncTab,
	FX2_Sound_Clone2_SyncTab,
	FX2_Sound_Clone3_SyncTab,
	FX2_Sound_Clone4_SyncTab,
	FX2_Sound_Clone5_SyncTab,
};

const uint16_t FX2_Green_Drive_Max[] = {100, 100, 100};
const uint16_t FX2_Super_Drive_Max[] = {100, 100, 100};
const uint16_t FX2_Screamood_Max[] = {100, 100, 100, 1, 1};
const uint16_t FX2_Zen_Garden_Max[] = {100, 100, 100, 100};
const uint16_t FX2_Big_Pie_Max[] = {100, 100, 100};
const uint16_t FX2_Face_Fuzz_Max[] = {100, 100};
const uint16_t FX2_Bend_Fuzz_Max[] = {100, 100};
const uint16_t FX2_Black_Tail_Max[] = {100, 100, 100};
const uint16_t FX2_Smooth_Dist_Max[] = {100, 100, 100};
const uint16_t FX2_Governor_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Crunchist_Max[] = {100, 100, 100};
const uint16_t FX2_Bass_Crusher_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Solid_Steel_Max[] = {100, 100, 100, 1, 100};
const uint16_t FX2_Magic_T_Max[] = {100, 100, 100, 100, 2};
const uint16_t FX2_Blues_Butter_Max[] = {100, 100, 100};
const uint16_t FX2_Dr_Dot_Blues_Max[] = {100, 100, 100};

const uint16_t FX2_Comprosso_Max[] = {100, 100};
const uint16_t FX2_Squeezer_Max[] = {100, 100, 100, 100, 100, 100, 100};
const uint16_t FX2_Affinity_Boost_Max[] = {100, 100, 100, 100};
const uint16_t FX2_FET_Boost_Max[] = {100, 100, 100, 1};
const uint16_t FX2_Enhancer_Max[] = {1, 1, 100};
const uint16_t FX2_Smart_Gate_Max[] = {100};
const uint16_t FX2_Fast_Gate_Max[] = {100, 1};

const uint16_t FX2_AC_Sim_Max[] = {100, 100, 100, 3};
const uint16_t FX2_Toucher_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX2_Crier_Max[] = {100, 100, 100, 100, 100, 100, 1};
const uint16_t FX2_Voxy_Wah_Max[] = {100, 100, 100};
const uint16_t FX2_Cry_Wah_Max[] = {100, 100, 100};
const uint16_t FX2_Bass_Press_Max[] = {100, 100, 100};
const uint16_t FX2_Clean_Octa_Max[] = {100, 100, 100};
const uint16_t FX2_Harmony_Max[] = {24, 24, 100, 100, 100};
const uint16_t FX2_Telephone_Line_Max[] = {100, 100};
const uint16_t FX2_Satisfaction_Max[] = {100, 100, 100, 100};
const uint16_t FX2_Path_Filter_Max[] = {100, 100, 100, 100, 100, 1};
const uint16_t FX2_Bit_Krusher_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Ring_Mod_Max[] = {100, 100, 100, 100};
const uint16_t FX2_Classic_PS_Max[] = {5, 100, 100, 100};

const uint16_t FX2_Aozora_Chorus_Max[] = {100, 100, 100, 1};
const uint16_t FX2_Grand_Choruium_Max[] = {100, 100, 100, 1};
const uint16_t FX2_Liquid_C_Max[] = {3};
const uint16_t FX2_Choruium_B_Max[] = {100, 100, 100, 1};
const uint16_t FX2_Detune_Max[] = {100, 100, 100};
const uint16_t FX2_Jetter_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX2_Jetter_B_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX2_Pulser_Max[] = {100, 100, 1};
const uint16_t FX2_Grand_Vibrato_Max[] = {100, 100, 100, 1};
const uint16_t FX2_90_Phaser_Max[] = {100, 1};
const uint16_t FX2_Green_Phaser_Max[] = {100, 100, 1};
const uint16_t FX2_Revolver_Max[] = {100, 100, 100, 1, 1};
const uint16_t FX2_Helicopter_Max[] = {100, 100, 1};
const uint16_t FX2_Custom_Trem_Max[] = {100, 100, 100, 100, 3, 100, 1};

const uint16_t FX2_Sweller_Max[] = {3920, 2};
const uint16_t FX2_Gated_Boost_Max[] = {100, 100, 100};
const uint16_t FX2_Pitch_Shift_Max[] = {48, 100, 100, 100};

const uint16_t FX2_Precise_Attack_Max[] = {100, 100, 100, 5, 100};

const uint16_t FX2_Sound_Clone1_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Sound_Clone2_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Sound_Clone3_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Sound_Clone4_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX2_Sound_Clone5_Max[] = {100, 100, 100, 100, 100};

const uint16_t *FX2_Max[] = {
	FX2_Green_Drive_Max,
	FX2_Super_Drive_Max,
	FX2_Screamood_Max,
	FX2_Zen_Garden_Max,
	FX2_Big_Pie_Max,
	FX2_Face_Fuzz_Max,
	FX2_Bend_Fuzz_Max,
	FX2_Black_Tail_Max,
	FX2_Smooth_Dist_Max,
	FX2_Governor_Max,
	FX2_Crunchist_Max,
	FX2_Bass_Crusher_Max,
	FX2_Solid_Steel_Max,
	FX2_Magic_T_Max,
	FX2_Blues_Butter_Max,
	FX2_Dr_Dot_Blues_Max,
	FX2_Comprosso_Max,
	FX2_Squeezer_Max,
	FX2_Affinity_Boost_Max,
	FX2_FET_Boost_Max,
	FX2_Enhancer_Max,
	FX2_Smart_Gate_Max,
	FX2_Fast_Gate_Max,
	FX2_AC_Sim_Max,
	FX2_Toucher_Max,
	FX2_Crier_Max,
	FX2_Voxy_Wah_Max,
	FX2_Cry_Wah_Max,
	FX2_Bass_Press_Max,
	FX2_Clean_Octa_Max,
	FX2_Harmony_Max,
	FX2_Telephone_Line_Max,
	FX2_Satisfaction_Max,
	FX2_Path_Filter_Max,
	FX2_Bit_Krusher_Max,
	FX2_Ring_Mod_Max,
	FX2_Classic_PS_Max,
	FX2_Aozora_Chorus_Max,
	FX2_Grand_Choruium_Max,
	FX2_Liquid_C_Max,
	FX2_Choruium_B_Max,
	FX2_Detune_Max,
	FX2_Jetter_Max,
	FX2_Jetter_B_Max,
	FX2_Pulser_Max,
	FX2_Grand_Vibrato_Max,
	FX2_90_Phaser_Max,
	FX2_Green_Phaser_Max,
	FX2_Revolver_Max,
	FX2_Helicopter_Max,
	FX2_Custom_Trem_Max,
	FX2_Sweller_Max,
	FX2_Gated_Boost_Max,
	FX2_Pitch_Shift_Max,
	FX2_Precise_Attack_Max,
	FX2_Sound_Clone1_Max,
	FX2_Sound_Clone2_Max,
	FX2_Sound_Clone3_Max,
	FX2_Sound_Clone4_Max,
	FX2_Sound_Clone5_Max,
};
const uint8_t FX3_Aozora_Chorus[] = {0, 0, 0, 2};
const uint8_t FX3_Grand_Choruium[] = {0, 0, 0, 2};
const uint8_t FX3_Liquid_C[] = {0};
const uint8_t FX3_Choruium_B[] = {0, 0, 0, 2};
const uint8_t FX3_Detune[] = {0, 0, 0};
const uint8_t FX3_Jetter[] = {0, 0, 0, 0, 2};
const uint8_t FX3_Jetter_B[] = {0, 0, 0, 0, 2};
const uint8_t FX3_Jetter_N[] = {0, 0, 0, 0, 2};
const uint8_t FX3_Trem_Jet[] = {0, 0, 0, 0, 0, 2, 5};
const uint8_t FX3_Pulser[] = {0, 0, 2};
const uint8_t FX3_Grand_Vibrato[] = {0, 0, 0, 2};
const uint8_t FX3_Shiver_T[] = {0, 0, 0, 2};
const uint8_t FX3_90_Phaser[] = {0, 1};
const uint8_t FX3_Green_Phaser[] = {0, 0, 2};
const uint8_t FX3_Revolver[] = {0, 0, 0, 0, 2};
const uint8_t FX3_Helicopter[] = {0, 0, 2};
const uint8_t FX3_Custom_Trem[] = {0, 0, 0, 0, 0, 0, 2};

const uint8_t FX3_Acoustic_Refiner[] = {0};
const uint8_t FX3_AC_Sim[] = {0, 0, 0, 0};
const uint8_t FX3_Toucher[] = {0, 0, 0, 0, 0};
const uint8_t FX3_Crier[] = {0, 0, 0, 0, 0, 0, 2};
const uint8_t FX3_Clean_Octa[] = {0, 0, 0};
const uint8_t FX3_Harmony[] = {0, 0, 0, 0};
const uint8_t FX3_Telephone_Line[] = {0};
const uint8_t FX3_Satisfaction[] = {0, 0, 0, 0};
const uint8_t FX3_Path_Filter[] = {0, 0, 0, 0, 0, 5};
const uint8_t FX3_Bit_Krusher[] = {0, 0, 0, 0, 0};
const uint8_t FX3_Ring_Mod[] = {0, 0, 0, 0};
const uint8_t FX3_Sweller[] = {0, 0};
const uint8_t FX3_Classic_PS[] = {0, 0, 0, 0};

const uint8_t *FX3_SyncTab[] = {
	FX3_Aozora_Chorus,
	FX3_Grand_Choruium,
	FX3_Liquid_C,
	FX3_Choruium_B,
	FX3_Detune,
	FX3_Jetter,
	FX3_Jetter_B,
	FX3_Jetter_N,
	FX3_Trem_Jet,
	FX3_Pulser,
	FX3_Grand_Vibrato,
	FX3_Shiver_T,
	FX3_90_Phaser,
	FX3_Green_Phaser,
	FX3_Revolver,
	FX3_Helicopter,
	FX3_Custom_Trem,
	FX3_Acoustic_Refiner,
	FX3_AC_Sim,
	FX3_Toucher,
	FX3_Crier,
	FX3_Clean_Octa,
	FX3_Harmony,
	FX3_Telephone_Line,
	FX3_Satisfaction,
	FX3_Path_Filter,
	FX3_Bit_Krusher,
	FX3_Ring_Mod,
	FX3_Sweller,
	FX3_Classic_PS,
};

const uint16_t FX3_Aozora_Chorus_Max[] = {100, 100, 100, 1};
const uint16_t FX3_Grand_Choruium_Max[] = {100, 100, 100, 1};
const uint16_t FX3_Liquid_C_Max[] = {3};
const uint16_t FX3_Choruium_B_Max[] = {100, 100, 100, 1};
const uint16_t FX3_Detune_Max[] = {100, 100, 100};
const uint16_t FX3_Jetter_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX3_Jetter_B_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX3_Jetter_N_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX3_Trem_Jet_Max[] = {100, 100, 100, 100, 100, 1, 1};
const uint16_t FX3_Pulser_Max[] = {100, 100, 1};
const uint16_t FX3_Grand_Vibrato_Max[] = {100, 100, 100, 1};
const uint16_t FX3_Shiver_T_Max[] = {100, 100, 100, 1};
const uint16_t FX3_90_Phaser_Max[] = {100, 1};
const uint16_t FX3_Green_Phaser_Max[] = {100, 100, 1};
const uint16_t FX3_Revolver_Max[] = {100, 100, 100, 1, 1};
const uint16_t FX3_Helicopter_Max[] = {100, 100, 1};
const uint16_t FX3_Custom_Trem_Max[] = {100, 100, 100, 100, 3, 100, 1};

const uint16_t FX3_Acoustic_Refiner_Max[] = {100};
const uint16_t FX3_AC_Sim_Max[] = {100, 100, 100, 3};
const uint16_t FX3_Toucher_Max[] = {100, 100, 100, 100, 1};
const uint16_t FX3_Crier_Max[] = {100, 100, 100, 100, 100, 100, 1};
const uint16_t FX3_Clean_Octa_Max[] = {100, 100, 100};
const uint16_t FX3_Harmony_Max[] = {24, 24, 100, 100, 100};
const uint16_t FX3_Telephone_Line_Max[] = {100, 100};
const uint16_t FX3_Satisfaction_Max[] = {100, 100, 100, 100};
const uint16_t FX3_Path_Filter_Max[] = {100, 100, 100, 100, 100, 1};
const uint16_t FX3_Bit_Krusher_Max[] = {100, 100, 100, 100, 100};
const uint16_t FX3_Ring_Mod_Max[] = {100, 100, 100, 100};
const uint16_t FX3_Sweller_Max[] = {3920, 2};
const uint16_t FX3_Classic_PS_Max[] = {5, 100, 100, 100};

const uint16_t *FX3_Max[] = {
	FX3_Aozora_Chorus_Max,
	FX3_Grand_Choruium_Max,
	FX3_Liquid_C_Max,
	FX3_Choruium_B_Max,
	FX3_Detune_Max,
	FX3_Jetter_Max,
	FX3_Jetter_B_Max,
	FX3_Jetter_N_Max,
	FX3_Trem_Jet_Max,
	FX3_Pulser_Max,
	FX3_Grand_Vibrato_Max,
	FX3_Shiver_T_Max,
	FX3_90_Phaser_Max,
	FX3_Green_Phaser_Max,
	FX3_Revolver_Max,
	FX3_Helicopter_Max,
	FX3_Custom_Trem_Max,
	FX3_Acoustic_Refiner_Max,
	FX3_AC_Sim_Max,
	FX3_Toucher_Max,
	FX3_Crier_Max,
	FX3_Clean_Octa_Max,
	FX3_Harmony_Max,
	FX3_Telephone_Line_Max,
	FX3_Satisfaction_Max,
	FX3_Path_Filter_Max,
	FX3_Bit_Krusher_Max,
	FX3_Ring_Mod_Max,
	FX3_Sweller_Max,
	FX3_Classic_PS_Max,
};

const uint8_t Delay_Sweetie[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Recaller[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Pure_Eko[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Analog_Eko[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Mag_Eko[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Tube_Eko[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Backmask[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Ping_Pong[] = {0, 0, 0, 3, 0};
const uint8_t Delay_Multi_Head[] = {0, 0, 0, 0, 0, 3, 0};
const uint8_t Delay_Slapback[] = {0, 0, 0, 0};
const uint8_t Delay_Vintage_Rack[] = {0, 0, 0, 0, 0, 3, 0};
const uint8_t Delay_Sweep_Eko[] = {0, 0, 0, 0, 0, 5, 3, 0};
const uint8_t Delay_Trem_Eko[] = {0, 0, 0, 0, 0, 5, 3, 0};
const uint8_t Delay_Lofi_Eko[] = {0, 0, 0, 0, 0, 3, 0};
const uint8_t Delay_Ring_Eko[] = {0, 0, 0, 0, 0, 0, 3, 0};
const uint8_t Delay_Ekoverb[] = {0, 0, 0, 0, 0, 0, 3, 0};
const uint8_t Delay_2290_Mod[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0};

const uint8_t *Delay_SyncTab[] = {
	Delay_Sweetie,
	Delay_Recaller,
	Delay_Pure_Eko,
	Delay_Analog_Eko,
	Delay_Mag_Eko,
	Delay_Tube_Eko,
	Delay_Backmask,
	Delay_Ping_Pong,
	Delay_Multi_Head,
	Delay_Slapback,
	Delay_Vintage_Rack,
	Delay_Sweep_Eko,
	Delay_Trem_Eko,
	Delay_Lofi_Eko,
	Delay_Ring_Eko,
	Delay_Ekoverb,
	Delay_2290_Mod,
};

const uint16_t Delay_Sweetie_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Recaller_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Pure_Eko_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Analog_Eko_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Mag_Eko_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Tube_Eko_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Backmask_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Ping_Pong_Max[] = {100, 100, 3980, 1, 1};
const uint16_t Delay_Multi_Head_Max[] = {100, 100, 3980, 100, 11, 1, 1};
const uint16_t Delay_Slapback_Max[] = {100, 100, 280, 1};
const uint16_t Delay_Vintage_Rack_Max[] = {100, 100, 3980, 100, 100, 1, 1};
const uint16_t Delay_Sweep_Eko_Max[] = {100, 100, 3980, 100, 100, 1, 1, 1};
const uint16_t Delay_Trem_Eko_Max[] = {100, 100, 3980, 100, 100, 1, 1, 1};
const uint16_t Delay_Lofi_Eko_Max[] = {100, 100, 3980, 100, 100, 1, 1};
const uint16_t Delay_Ring_Eko_Max[] = {100, 100, 3980, 100, 100, 100, 1, 1};
const uint16_t Delay_Ekoverb_Max[] = {100, 100, 3980, 100, 100, 100, 1, 1};
const uint16_t Delay_2290_Mod_Max[] = {100, 100, 3980, 99, 100, 3, 3, 3, 100, 1, 1};

const uint16_t *Delay_Max[] = {
	Delay_Sweetie_Max,
	Delay_Recaller_Max,
	Delay_Pure_Eko_Max,
	Delay_Analog_Eko_Max,
	Delay_Mag_Eko_Max,
	Delay_Tube_Eko_Max,
	Delay_Backmask_Max,
	Delay_Ping_Pong_Max,
	Delay_Multi_Head_Max,
	Delay_Slapback_Max,
	Delay_Vintage_Rack_Max,
	Delay_Sweep_Eko_Max,
	Delay_Trem_Eko_Max,
	Delay_Lofi_Eko_Max,
	Delay_Ring_Eko_Max,
	Delay_Ekoverb_Max,
	Delay_2290_Mod_Max,
};

const uint16_t algorithmParaAlgorCun1[MAX_ALGOR_NUM] = {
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
const uint8_t *const *SyncTab[MAX_ALGOR_NUM] = {
	FX1_SyncTab,
	FX2_SyncTab,
	NULL,
	NULL,
	NULL,
	NULL,
	FX3_SyncTab,
	Delay_SyncTab,
	NULL,
	NULL,
	NULL,
	NULL,
};
const uint16_t *const *MaxValTab[MAX_ALGOR_NUM] = {
	FX1_Max,
	FX2_Max,
	NULL,
	NULL,
	NULL,
	NULL,
	FX3_Max,
	Delay_Max,
	NULL,
	NULL,
	NULL,
	NULL,
};

uint8_t JudgeSyncProc(uint16_t algorType, uint16_t algor, uint16_t *SyncFlag)
{
	if (CustomEffectFind(algorType, algor) != NULL)
		return 0;
#line 796
	_assert_(algorType < MAX_ALGOR_NUM);
	_assert_(algor < algorithmParaAlgorCun1[algorType]);
#line 782

	uint16_t ParaNum = GetPareNum(algorType, algor);
	uint16_t Cun = 0;

	if (SyncTab[algorType] != NULL)
	{
		for (int i = 0; i < ParaNum; i++)
		{
			if (SyncTab[algorType][algor][i] != 0)
			{
				SyncFlag[Cun * 3 + 0] = i;
				SyncFlag[Cun * 3 + 1] = SyncTab[algorType][algor][i] - 1;
				SyncFlag[Cun * 3 + 2] = MaxValTab[algorType][algor][SyncFlag[Cun * 3 + 1]];
				Cun++;
			}
		}
		return Cun;
	}
	else
	{
		return 0;
	}
}
