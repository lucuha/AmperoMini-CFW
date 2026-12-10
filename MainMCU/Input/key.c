/*
 * 扫描硬件按键，处理消抖、长按和组合按键并生成输入事件。
 * Scans hardware keys, debounces transitions and generates hold and combination key events.
 */

#include "key.h"
#include "audio.h"
#include <string.h>

const uint8_t pressed_level[KEY_CNT] = {
	LOW_LEVEL,
	LOW_LEVEL,
	LOW_LEVEL,
	LOW_LEVEL,
};

#define KEY_PACK_EVENT(key_state, id) ((((uint8_t)(key_state << 0)) & 0x0f) | \
							  (((uint8_t)(id << 4)) & 0xf0))
typedef union
{
	uint32_t word;
	struct
	{
		uint32_t key_tick : 24;
		uint32_t key_state : 4;
		uint32_t key_pre_state : 4;
	} bit;
} t_key;

t_key key_map[KEY_CNT];

typedef union
{
	uint8_t byte;
	struct
	{
		uint8_t key_state : 4;
		uint8_t id : 4;
	} u8;
} t_msg_Key;

#define KEY_QUEUE_CAPACITY 256
uint8_t KeyMsg[KEY_QUEUE_CAPACITY];
uint8_t KeyWritew, KeyReadw;

uint8_t GetKeyLevel(uint8_t id);
uint32_t keyDoubleTime[KEY_CNT];

#define KEY_DEBOUNCE_TICKS 1
typedef struct all_keys_
{
	uint8_t value;
	uint8_t debounce_cnt;
}all_keys_state_t;
all_keys_state_t all_keys_state_staged;

void KeyMsgInit(void)
{
	KeyWritew = KeyReadw = 0;
}

void KeyWriteMsg(uint8_t msg)
{
	KeyMsg[KeyWritew++] = msg;
}

uint8_t KeyReadMsg(uint8_t *msg)
{
	if (KeyWritew != KeyReadw)
	{
		*msg = KeyMsg[KeyReadw++];
		return 1;
	}
	else
		return 0;
}

void KEY_Init(void)
{
	gpio_pin_config_t sw_config = {
		kGPIO_DigitalInput,
		0,
		kGPIO_NoIntmode,
	};

	IOMUXC_SetPinMux(KEY_EXP_ID_L_IOMUXC, 0U);
	IOMUXC_SetPinConfig(KEY_EXP_ID_L_IOMUXC, 0x1090u);
	GPIO_PinInit(KEY_EXP_ID_L_GPIO, KEY_EXP_ID_L_PIN, &sw_config);

	IOMUXC_SetPinMux(KEY_EXP_ID_R_IOMUXC, 0U);
	IOMUXC_SetPinConfig(KEY_EXP_ID_R_IOMUXC, 0x1090u);
	GPIO_PinInit(KEY_EXP_ID_R_GPIO, KEY_EXP_ID_R_PIN, &sw_config);

	IOMUXC_SetPinMux(KEY_FS_ID_1_IOMUXC, 0U);
	IOMUXC_SetPinConfig(KEY_FS_ID_1_IOMUXC, 0x1090u);
	GPIO_PinInit(KEY_FS_ID_1_GPIO, KEY_FS_ID_1_PIN, &sw_config);

	IOMUXC_SetPinMux(KEY_FS_ID_2_IOMUXC, 0U);
	IOMUXC_SetPinConfig(KEY_FS_ID_2_IOMUXC, 0x1090u);
	GPIO_PinInit(KEY_FS_ID_2_GPIO, KEY_FS_ID_2_PIN, &sw_config);

	KeyMsgInit();
}

uint8_t GetKeyLevel(uint8_t id)
{
	return ((all_keys_state_staged.value >> id) & 0x1u);
}

uint8_t read_all_keys_level(void)
{
	uint32_t gpio1_pin_levels = GPIO1->DR;
	uint8_t key_level_mask = 0;

	key_level_mask = ((gpio1_pin_levels >> KEY_FS_ID_1_PIN) & 0x1) << 0 |
					 ((gpio1_pin_levels >> KEY_FS_ID_2_PIN) & 0x1) << 1 |
					 ((gpio1_pin_levels >> KEY_EXP_ID_L_PIN) & 0x1) << 2 |
					 ((gpio1_pin_levels >> KEY_EXP_ID_R_PIN) & 0x1) << 3;

	return key_level_mask;
}

uint8_t get_key_pressed_level(uint8_t id)
{
	return pressed_level[id];
}

void KeyFunPress(void)
{
	uint16_t exp2_connection_type;
    uint8_t key_msg_type = 0xff;
    uint8_t key_id = 0xff;
	t_msg_Key key_event;

	GetEXP2ConnectType(&exp2_connection_type);

	while (KeyReadMsg(&(key_event.byte)))
	{
		if (key_event.u8.id == KEY_FS_ID_1 || key_event.u8.id == KEY_FS_ID_2)
		{
			if (key_event.u8.key_state == key_held_released)
			{
				continue;
			}

			uint8_t other_footswitch_id;
			if (key_event.u8.id == KEY_FS_ID_1)
			{
				other_footswitch_id = KEY_FS_ID_2;
			}
			else
			{
				other_footswitch_id = KEY_FS_ID_1;
			}

			if (key_event.u8.key_state == key_map[other_footswitch_id].bit.key_state)
			{
				key_msg_type = DOUBLE_KEY_TYPE;
				key_id = DOUBLE_KEY_ID_FS1_FS2;
			}
			else
			{
				key_msg_type = KEY_TYPE;
				key_id = key_event.u8.id;
			}
		}
		else if (key_event.u8.id == KEY_EXP_ID_L)
		{
			if (exp2_connection_type != 0)
			{
				if (key_event.u8.key_state == key_pressed)
				{
					key_msg_type = KEY_TYPE;
					key_id = key_event.u8.id;
				}
			}
			else
			{
				continue;
			}
		}
		else if (key_event.u8.id == KEY_EXP_ID_R)
		{
			if (exp2_connection_type == 2)
			{
				if (key_event.u8.key_state == key_pressed)
				{
					key_msg_type = KEY_TYPE;
					key_id = key_event.u8.id;
				}
			}
			else
			{
				continue;
			}
		}

		if (key_msg_type != 0xff)
			WriteMsg(drv_packed(key_msg_type, key_id, key_event.u8.key_state, 0, GetSysTime()));
	}
}

void KEY_Scan(void)
{
	uint8_t cur_key_level;
	uint8_t sampled_key_levels;
	static uint8_t cur_key_state[KEY_CNT];

	sampled_key_levels = read_all_keys_level();
	if (all_keys_state_staged.value != sampled_key_levels)
	{
		if (all_keys_state_staged.debounce_cnt++ > KEY_DEBOUNCE_TICKS)
		{
			all_keys_state_staged.value = sampled_key_levels;
			all_keys_state_staged.debounce_cnt = 0;
		}
	}

	for (uint8_t i = 0; i < KEY_CNT; i++)
	{
		cur_key_level = GetKeyLevel(i);

		if (cur_key_level != pressed_level[i])
		{
			key_map[i].bit.key_tick = 0;

			switch (key_map[i].bit.key_state)
			{
			case key_pressed:
				cur_key_state[i] = key_pressed_released;
				break;
			case key_short_held:
			case key_long_held:
				cur_key_state[i] = key_held_released;
				break;
			default:
				cur_key_state[i] = key_default;
				break;
			}
		}
		else
		{
			if(key_map[i].bit.key_tick < KEY_LONG_HELD_TIME)
				key_map[i].bit.key_tick++;

			switch (key_map[i].bit.key_state)
			{
			case key_default:
				cur_key_state[i] = key_pressed;
				break;
			case key_pressed:
				if (key_map[i].bit.key_tick == KEY_SHORT_HELD_TIME)
					cur_key_state[i] = key_short_held;
				break;
			case key_short_held:
				if (key_map[i].bit.key_tick == KEY_LONG_HELD_TIME)
					cur_key_state[i] = key_long_held;
			default:
				break;
			}
		}

		if (cur_key_state[i] != key_map[i].bit.key_state)
		{
			key_map[i].bit.key_state = cur_key_state[i];
			if (cur_key_state[i] != key_default)
				KeyWriteMsg(KEY_PACK_EVENT(key_map[i].bit.key_state, i));
		}
	}
	KeyFunPress();
}
