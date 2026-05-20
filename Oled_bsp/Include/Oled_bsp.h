#ifndef __OLED_BSP_H__
#define __OLED_BSP_H__


/* Includes ------------------------------------------------------------------*/
#include "main.h"

#define IIC_TIMOUT 				100       //i2c通信超时时间
#define OLED_SLAVER_ADDR  (0x3c)		//oled屏幕i2c从机地址
#define OLED_WR_CMD       (0x00)		//指令
#define OLED_WR_DATA      (0x40)		//数据
#define OLED_ARRAY_SIZE(A) (sizeof(A)/sizeof(A[0]))//计算数组a的元素个数

#define TEXTSIZE_F6X8       6  
#define TEXTSIZE_F8X16      8  
#define TEXTSIZE_F16X16     16   

// 1. 定义 OLED 驱动结构体（函数指针集合）
typedef struct {
    void (*Init)(void);
    void (*CLS)(void);
    void (*FillFull)(void);
    void (*ShowChinese_F16x16)(uint8_t line, uint8_t offset, uint8_t n);
    void (*ShowString)(uint8_t y, uint8_t x, uint8_t *string_data, uint8_t textsize);
    void (*ShowString_F8X16)(uint8_t line, uint8_t offset, uint8_t *string_data);
	  void (*ShowDrawBitmap)(uint8_t x,uint8_t y ,uint8_t width,uint8_t height,const uint8_t *bitmap);
} OLED_DrvTypeDef;

// 2. 声明全局驱动对象（外部可调用）
extern OLED_DrvTypeDef oled_drv;

#endif /* __OLED_BSP_H__ */

