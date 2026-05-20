#include "key.h"

/*---*/

#include "gpio.h"


key_info key0=
{
	.pin=KEY0_Pin,
	.port=KEY0_GPIO_Port,
	.click_num=0,
	.state=no
};
key_info key1=
{
	.pin=KEY1_Pin,
	.port=KEY1_GPIO_Port,
	.click_num=0,
	.state=no
};

static key_state Key_Scan(key_info *key)
{
	if(HAL_GPIO_ReadPin(key->port,key->pin)==GPIO_PIN_RESET)
	{
		HAL_Delay(20);
		while(HAL_GPIO_ReadPin(key->port,key->pin)==GPIO_PIN_RESET)
			{
			}
		HAL_Delay(20);
		key->state=press;
		key->click_num++;
	}
	return key->state;
}

static void Key_clean_state(key_info *key)
{
	key->state=no;
}

static void Key_Clean_Num(key_info *key)
{
	key->click_num=0;
}

Key_Drive key_drv=
{
	.Scan=Key_Scan,
	.clean_state=Key_clean_state,
	.Clean_Num=Key_Clean_Num
};




