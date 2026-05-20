#ifndef __KEY_H__
#define __KEY_H__

#include "main.h"
/* key_drv.Scan--clean_state--Clean_Num*/

typedef enum 
{
	press=GPIO_PIN_RESET,
	no=GPIO_PIN_SET
}key_state;

typedef struct 
{
	uint16_t pin;
	GPIO_TypeDef * port;
	uint16_t click_num;
	key_state state;
	
}key_info;

typedef struct 
{
	key_state(*Scan)(key_info *key);
	void(*clean_state)(key_info *key);
	void(*Clean_Num)(key_info *key);
	
}Key_Drive;

extern Key_Drive key_drv;

extern key_info key0,key1;





#endif /* __KEY_H__ */
