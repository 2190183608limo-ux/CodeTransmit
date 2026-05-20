#include "Oled_bsp.h"
#include "i2c.h"
#include "font.h"
#include "stdio.h"
#include "string.h"


//检测i2c设备是否存在
static ErrorStatus OLED_CheckDevice (uint8_t slave_addr)
{
	uint8_t dummy=0;
	//检测通信
	if(HAL_I2C_Master_Transmit(&hi2c1,(slave_addr<<1),&dummy,0,IIC_TIMOUT)==HAL_OK)
	{
		return SUCCESS;
	}
	return ERROR;
}

//写入单字节到oled，cmd写入模式，取值位OLED_WR_CMD(写命令)或OLED_WR_DATA(写数据)
//byte,需要写入的具体数据或者命令字节
//SUCCESS表示写入成功，ERROR反之
static ErrorStatus OLED_WriteByte(uint8_t cmd,uint8_t byte)
{
	//先放控制字节，在放要写入的数据，形成2字节发送数据包
	uint8_t buf[2] ={cmd,byte};
	
	//通过i2c主机发送数据包给oled设备，地址左移一位为七位地址格式，发送两个字节，超时为IIC_TIMOUT
	if(HAL_I2C_Master_Transmit(&hi2c1,OLED_SLAVER_ADDR<<1,buf,2,IIC_TIMOUT)==HAL_OK)
	{
		//发送成功，返回成功状态
		return SUCCESS;
	}
	//发送失败，打印错误信息
//	printf("OLED_WriteByte defaul;cmd=0x%02X byte=0x%02X\r\n",cmd,byte);
	return ERROR;
}

//多字节写入
static ErrorStatus OLED_WriteBuffer(uint8_t cmd,uint8_t *buffer , uint32_t num)
{
	uint8_t buf[256] ;
	if (num > sizeof(buf)-1)
	{
//		printf("OLED_WriteBuffer DATA IS TOO LONG(%u)\r\n",num);
		return ERROR;
	}
	buf[0]=cmd;
	memcpy(&buf[1],buffer,num);//将实际数据复制到buf数组，从第二个字节开始存放
	//通过i2c发送数据给oled，发送长度为num+1字节
	HAL_StatusTypeDef status=HAL_I2C_Master_Transmit(&hi2c1,OLED_SLAVER_ADDR<<1,buf,num+1,IIC_TIMOUT);
	if(status==HAL_OK)
		//发送成功，返回成功状态
		return SUCCESS;
	//发送失败，打印错误信息
//	printf("OLED_WriteByte defaul;cmd=0x%02X len=%u\r\n",cmd,num);
	return ERROR;
}

//设置oled光标显示位置
//x：0-7
//y：0-127
static void OLED_SetPos(uint8_t y,uint8_t x)
{
	//构造三个命令字节设置oled显示起始位置
	uint8_t pos_buf[3]={
		0xB0+y,								//设置页地址命令，0xb0是页地址起始，后加页码
		((x&0xF0)>>4)|0x10,		//设置列地址高四位+0x10（列地址高四位起始命令）
		(x&0x0F)							//设置列地址低四位
	};
	//通过写命令方式将位置命令发送给oled，3字节
	OLED_WriteBuffer(OLED_WR_CMD,pos_buf,sizeof(pos_buf));
}
//填充整个屏幕（0x00全黑，0xff全亮）
static void OLED_Fill(uint8_t fill_data)
{
	uint8_t data_buffer_temp[128] = {0};
	//将128个字节全部设置为fill_data
	memset (data_buffer_temp,fill_data,128);
	//oled共8页，循环写入数据
	for(uint8_t m = 0;m<8;m++)
	{
		OLED_SetPos(m,0);
		OLED_WriteBuffer(OLED_WR_DATA,data_buffer_temp,OLED_ARRAY_SIZE(data_buffer_temp));//写入整页数据
	}
}
//清屏
void OLED_CLS(void)
{
	OLED_Fill(0x00);
}
//全屏点亮
void OLED_FillFull(void)
{
	OLED_Fill(0xFF);
}
void OLED_Init(void)
{
	HAL_Delay(100);//延时保证电源稳定
	while (OLED_CheckDevice(OLED_SLAVER_ADDR)!=SUCCESS);
	//控制显示
	OLED_WriteByte(OLED_WR_CMD,0xAE);//设置打开或者关闭，（afh，aeh）
	//控制内存寻址模式
	OLED_WriteByte(OLED_WR_CMD,0x20);//设置寻址模式
	OLED_WriteByte(OLED_WR_CMD,0x02);//00b，水平寻址；01b，垂直寻址；10b，页面寻址；11，无效
	/*页起始地址*/
	OLED_WriteByte(OLED_WR_CMD,0xB0);//设置页面寻址模式的页面起始位置，0-7（B0-B7）
	/*cmd输出扫描方向*/
	OLED_WriteByte(OLED_WR_CMD,0xA1);//设置左右方向，0xa1，正常，0xa0反向
	OLED_WriteByte(OLED_WR_CMD,0xC8);//设置上下方向，0xc8正常，0xc0反向
	/*页内列起始地址*/
	OLED_WriteByte(OLED_WR_CMD,0x00);//设置列地址低位0-7
	OLED_WriteByte(OLED_WR_CMD,0x10);//设置列地址高位0-F（10h-1fh）
	/*页内行起始地址*/
	OLED_WriteByte(OLED_WR_CMD,0x40);//设置起始行地址
	/*设置对比度*/
	OLED_WriteByte(OLED_WR_CMD,0x81);//设置对比度寄存器（81h）
	OLED_WriteByte(OLED_WR_CMD,0xff);//0x00-0xff
	/*设置显示方向*/
	OLED_WriteByte(OLED_WR_CMD,0xA1);//将列地址0映射到seg0（a0h），127到（a1h）
	OLED_WriteByte(OLED_WR_CMD,0xA6);//设置正常显示（a6h）反转显示（a7h）
	/*设置多路复用率*/
	OLED_WriteByte(OLED_WR_CMD,0xA8);//
	OLED_WriteByte(OLED_WR_CMD,0x3F);//	（1-64）
	/*全屏显示*/
	OLED_WriteByte(OLED_WR_CMD,0xA4);//a4遵循ram内容显示，a5全屏显示，输出忽略ram内容
	/*设置显示偏移量*/
	OLED_WriteByte(OLED_WR_CMD,0xD3);//
	OLED_WriteByte(OLED_WR_CMD,0x00);//	
	/*设置显示时钟分频比振荡器频率*/
	OLED_WriteByte(OLED_WR_CMD,0xD5);//分频比
	OLED_WriteByte(OLED_WR_CMD,0xF0);//分割比
	/*设置预充期*/
	OLED_WriteByte(OLED_WR_CMD,0xD9);
	OLED_WriteByte(OLED_WR_CMD,0x22);
	/*设置com引脚硬件配置*/
	OLED_WriteByte(OLED_WR_CMD,0xDA);
	OLED_WriteByte(OLED_WR_CMD,0x12);
	/*设置vcomh取消选择级别*/
	OLED_WriteByte(OLED_WR_CMD,0xDB);
	OLED_WriteByte(OLED_WR_CMD,0x20);
	/*设置DC-DC使能*/
	OLED_WriteByte(OLED_WR_CMD,0x8D);
	OLED_WriteByte(OLED_WR_CMD,0x14);
	/*显示打开*/
	OLED_WriteByte(OLED_WR_CMD,0xAF);
	OLED_CLS();				//初始化完成后清屏
//	OLED_FillFull();	//全屏点亮，方便观察是否正常显示
}
/*显示16x16点阵汉字*/
static void OLED_ShowChinese(uint8_t y,uint8_t x,uint8_t n, const uint8_t data_cn[][16])
{
	OLED_SetPos(y,x);
	for (uint8_t i=0;i<16;i++)
	{
		OLED_WriteByte(OLED_WR_DATA,data_cn[n*2][i]);
	}
	OLED_SetPos(y+1,x);
	for(uint8_t i=0;i<16;i++)
	{
		OLED_WriteByte(OLED_WR_DATA,data_cn[n*2+1][i]);
	}
}


/*显示16x16点阵汉字，接口参数为行列索引*/
void OLED_ShowChinese_F16x16(uint8_t line ,uint8_t offset ,uint8_t n)
{
	OLED_ShowChinese(line*2,offset*16,n,chinese_library_16x16);
}
/**/
static void OLED_ShowChar(uint8_t y, uint8_t x, uint8_t char_data, uint8_t textsize)
{
    uint32_t addr = char_data - 32;  // 计算字符在点阵数组中的索引

    switch(textsize)
    {
        case TEXTSIZE_F6X8:   // 6x8点阵字体，宽6像素，高8像素
            OLED_SetPos(y, x);  // 设置光标位置
            for(uint8_t i = 0; i < 6; i++)  // 依次写入6字节点阵数据
            {
                OLED_WriteByte(OLED_WR_DATA, (uint8_t)ascii_code_6x8[addr][i]);
            }
            break;

        case TEXTSIZE_F8X16:  // 8x16点阵字体，宽8像素，高16像素
            OLED_SetPos(y, x);  // 设置光标位置显示上半部分
            for(uint8_t i = 0; i < 8; i++)  // 写入8字节点阵数据（上半部分）
            {
                OLED_WriteByte(OLED_WR_DATA, (uint8_t)ascii_code_8x16[addr][i]);
            }
            OLED_SetPos(y + 1, x);  // 设置下一页光标显示下半部分
            for(uint8_t i = 0; i < 8; i++)  // 写入剩余8字节点阵数据（下半部分）
            {
                OLED_WriteByte(OLED_WR_DATA, (uint8_t)ascii_code_8x16[addr][i + 8]);
            }
            break;

        default:
            break;
    }
}

/* 显示字符串*/
void OLED_ShowString(uint8_t y, uint8_t x, uint8_t *string_data, uint8_t textsize)
{
    uint8_t j = 0;
    while(string_data[j] != '\0')
    {
        
        OLED_ShowChar(y, x + j * textsize, string_data[j], textsize);
        j++;
        if(x + j*textsize > 127) break; // 防越界出屏
    }
}
//void OLED_ShowString(uint8_t y, uint8_t x, uint8_t *string_data, uint8_t textsize)
//{
//    for(uint8_t i = 0; *string_data != '\0'; i++)
//    {
//				// 逐字符调用 OLED_ShowChar，x坐标根据字符宽度递增，实现横向连续显示
//        OLED_ShowChar(y, x + i * textsize, *string_data++, textsize);
//    }
//}

/**
  * @brief  显示字符串，8x16字体版
  * @param  line: 行号（0~3），每行16像素高（2页）
  * @param  offset: 列偏移（0~15）
  * @param  string_data: 指向字符串的指针
  * @retval 无
  */
void OLED_ShowString_F8X16(uint8_t line, uint8_t offset, uint8_t *string_data)
{
    OLED_ShowString(line * 2, offset * 8, string_data, TEXTSIZE_F8X16);
}


/*
显示位图
*/
void OLED_DrawBitmap(uint8_t x,uint8_t y ,uint8_t width,uint8_t height,const uint8_t *bitmap)
{
	uint8_t page_start,page_count;
	uint8_t x_end;
	uint32_t raw_size;
	uint32_t j=0;
	
	//起始页处理
	if((y%8)!=0)
	{
		y=(y/8+1)*8;
	}
	page_start=y/8;
	//图像页数，非8倍高度自动补页
	page_count = (height+7)/8;
	//列范围裁剪
	if(x >= 128) return;
	if(x+width > 128) width =128 - x;
	//行范围裁剪
	if(page_start>=8 ) return;
	if(page_start+page_count > 8)  page_count=8-page_start;
	//数据总量限制
	raw_size = width * page_count;
	if(raw_size > 1024)	raw_size = 1024;
	x_end = x+width;
	//分页写入数据
	for(uint8_t page=0;page<page_count;page++)
	{
		OLED_SetPos(page_start+page,x);
		
		for(uint8_t col=x;col<x_end;col++)
		{
			OLED_WriteByte(OLED_WR_DATA,bitmap[j++]);
			if(j>=raw_size)
				return;//数据发送完成
		}
	}
	
	
	
	
}




// 全局 OLED 驱动实例
OLED_DrvTypeDef oled_drv = {
    .Init             = OLED_Init,
    .CLS              = OLED_CLS,
    .FillFull         = OLED_FillFull,
    .ShowChinese_F16x16 = OLED_ShowChinese_F16x16,
    .ShowString       = OLED_ShowString,
    .ShowString_F8X16 = OLED_ShowString_F8X16,
		.ShowDrawBitmap   = OLED_DrawBitmap,
};


