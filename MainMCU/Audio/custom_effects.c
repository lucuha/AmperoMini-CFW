/*
 * 查询自制效果的界面信息。
 * Looks up display data for custom effects.
 */

#include "custom_effects.h"
#include "config.h"
#ifdef AMPERO_GENERATED_EFFECTS
#include "generated_custom_effects_table.h"
#else
#include "custom_effects_table.h"
#endif

const CustomEffectInfo_t *CustomEffectFind(uint16_t algorType, uint16_t algor)
{
	for (uint32_t i = 0; i < CUSTOM_EFFECT_COUNT; i++)
	{
		if (CustomEffectTable[i].type == algorType && CustomEffectTable[i].algor == algor)
			return &CustomEffectTable[i];
	}
	return NULL;
}

const CustomEffectInfo_t *CustomEffectFindByEncode(uint16_t algorType, uint16_t encode)
{
	for (uint32_t i = 0; i < CUSTOM_EFFECT_COUNT; i++)
	{
		if (CustomEffectTable[i].type == algorType && CustomEffectTable[i].encode == encode
			&& encode != 0xFFFFu)
			return &CustomEffectTable[i];
	}
	return NULL;
}

const uint8_t *CustomEffectParamName(const CustomEffectInfo_t *effect, uint8_t ParaNum)
{
	if (ParaNum >= effect->paramCount)
		return (const uint8_t *)"NULL";
	return (const uint8_t *)effect->params[ParaNum].name;
}

uint32_t CustomEffectParamMax(const CustomEffectInfo_t *effect, uint8_t ParaNum)
{
	return ParaNum < effect->paramCount ? effect->params[ParaNum].max : 0;
}

uint16_t CustomEffectParamDefault(const CustomEffectInfo_t *effect, uint8_t ParaNum)
{
	return ParaNum < effect->paramCount ? effect->params[ParaNum].def : 0;
}

const uint8_t *CustomEffectParamDisplay(const CustomEffectInfo_t *effect, uint8_t ParaNum, uint32_t val)
{
	static uint8_t text[12];
	uint8_t digits[10];
	uint32_t n = 0, pos = 0;

	if (ParaNum >= effect->paramCount)
		return (const uint8_t *)"NULL";
	if (effect->params[ParaNum].labels != NULL)
	{
		if (val > effect->params[ParaNum].max)
			val = effect->params[ParaNum].max;
		return (const uint8_t *)effect->params[ParaNum].labels[val];
	}
	do
	{
		digits[n++] = (uint8_t)('0' + val % 10);
		val /= 10;
	} while (val && n < sizeof(digits));
	while (n)
		text[pos++] = digits[--n];
	text[pos] = 0;
	return text;
}
