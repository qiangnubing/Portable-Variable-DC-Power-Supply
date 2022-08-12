#include "bsp_lcd.h"

//LCD屏幕坐标定义
//(0,0)-----------------------------------(127,0)
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//(0,63)---------------------------------(127,63)

typedef struct
{
	uint8_t gram[128*8];	//共8行 每行128个数据
	
}Lcd_Type;
static Lcd_Type lcd;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//LCD-EN引脚控制
#define BSP_LCD_POWER_OFF()		gpio_bit_set(GPIOA, GPIO_PIN_8)
#define BSP_LCD_POWER_ON()		gpio_bit_reset(GPIOA, GPIO_PIN_8)

//LCD-CS引脚控制
#define BSP_LCD_CS_H()		gpio_bit_set(GPIOA, GPIO_PIN_6)
#define BSP_LCD_CS_L()		gpio_bit_reset(GPIOA, GPIO_PIN_6)
//LCD-RES引脚控制
#define BSP_LCD_RES_H()		gpio_bit_set(GPIOA, GPIO_PIN_7)
#define BSP_LCD_RES_L()		gpio_bit_reset(GPIOA, GPIO_PIN_7)
//LCD-RS引脚控制
#define BSP_LCD_RS_H()		gpio_bit_set(GPIOB, GPIO_PIN_0)
#define BSP_LCD_RS_L()		gpio_bit_reset(GPIOB, GPIO_PIN_0)
//LCD-SCL引脚控制
#define BSP_LCD_SCL_H()		gpio_bit_set(GPIOB, GPIO_PIN_1)
#define BSP_LCD_SCL_L()		gpio_bit_reset(GPIOB, GPIO_PIN_1)
//LCD-SDI引脚控制
#define BSP_LCD_SDI_H()		gpio_bit_set(GPIOB, GPIO_PIN_2)
#define BSP_LCD_SDI_L()		gpio_bit_reset(GPIOB, GPIO_PIN_2)

//SC8721延时-接口函数
#define BSP_LCD_Delay(ms)		delay_1ms(ms)	

//LCD背光调节-接口函数 0-100
static void BSP_LCD_BackLightSet_Port(uint8_t value)
{
	CSP_TIM5_PWM_Set(value);
}

static void BSP_LCD_Init_Port(void)
{
	rcu_periph_clock_enable(RCU_GPIOA);	//开启GPIOA时钟
	rcu_periph_clock_enable(RCU_GPIOB);	//开启GPIOA时钟
	
	//LCD-BK PWM输出控制初始化
	CSP_TIM5_PWM_Init(GPIOA, GPIO_PIN_5);
	BSP_LCD_BackLightSet_Port(0);
	
	//LCD-BK  LCD-CS  LCD-RES  LCD-EN 
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_6);
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_7);
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_8);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_7);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
	
	//LCD-RS  LCD-SCL  LCD-SDI
	gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_0);
	gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_1);
	gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_2);
	gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
	
	//打开LCD供电
	BSP_LCD_POWER_ON();
}

//SC8721 IO接口关闭-接口函数
static void BSP_LCD_Default_Port(void)
{
	//关闭LCD供电
	//BSP_LCD_POWER_OFF();
	
	//LCD-BK PWM输出控制关闭
	CSP_TIM5_PWM_Default();
	
	//LCD-BK  LCD-CS  LCD-RES  LCD-EN
	gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_6);	
	gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_7);	
	gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_8);	
	
	//LCD-RS  LCD-SCL  LCD-SDI
	gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);	
	gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);	
	gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);	
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//LCD背光调节
void BSP_LCD_BackLightSet(uint8_t value)
{
	BSP_LCD_BackLightSet_Port(value);
}

//写命令
static void BSP_LCD_WriteCommand(uint8_t command)
{
	BSP_LCD_CS_L();
	BSP_LCD_RS_L();
	
	for(uint8_t i=0;i<8;i++)
	{
		if((command>>(7-i)) & 0x01)
		{
			BSP_LCD_SDI_H();
		}
		else
		{
			BSP_LCD_SDI_L();
		}
		
		BSP_LCD_SCL_H();
		
		BSP_LCD_SCL_L();
	}
	BSP_LCD_RS_H();
	BSP_LCD_CS_H();
}

//写数据
static void BSP_LCD_WriteData(uint8_t data)
{
	BSP_LCD_CS_L();
	BSP_LCD_RS_H();
	
	for(uint8_t i=0;i<8;i++)
	{
		if((data>>(7-i)) & 0x01)
		{
			BSP_LCD_SDI_H();
		}
		else
		{
			BSP_LCD_SDI_L();
		}
		
		BSP_LCD_SCL_H();
		
		BSP_LCD_SCL_L();
	}
	
	BSP_LCD_RS_H();
	BSP_LCD_CS_H();
}

//LCD清屏
static void BSP_LCD_ClearScreen(void)
{
	for(uint8_t i=0;i<8;i++)
	{
		BSP_LCD_WriteCommand(0xB0 | i);	//Set Page Address
		BSP_LCD_WriteCommand(0x10); 		//Set Column Address = 0
		BSP_LCD_WriteCommand(0x00); //Colum from S1 -> S128 auto add
		for(uint8_t j=0;j<128;j++)
		{
			BSP_LCD_WriteData(0x00);
		}
	}
}

//LCD填充数据
static void BSP_LCD_FillScreen(uint8_t * fill_data)
{
	uint16_t point = 0;
	for(uint8_t i=0;i<8;i++)
	{
		BSP_LCD_WriteCommand(0xB0 | i);	//Set Page Address
		BSP_LCD_WriteCommand(0x10); 		//Set Column Address = 0
		BSP_LCD_WriteCommand(0x00); //Colum from S1 -> S128 auto add
		for(uint8_t j=0;j<128;j++)
		{
			BSP_LCD_WriteData(fill_data[point++]);
		}
	}
}

//LCD液晶屏初始化
void BSP_LCD_Init(void)
{
	BSP_LCD_Init_Port();
	BSP_LCD_Delay(10);
	
	BSP_LCD_RES_H();
	BSP_LCD_Delay(100);
	BSP_LCD_RES_L();
	BSP_LCD_Delay(1000);
	BSP_LCD_RES_H();
	BSP_LCD_Delay(100);
	
	BSP_LCD_WriteCommand(0xe3);  // reset signal
	BSP_LCD_WriteCommand(0xa3);  //(0xa2 1/9 bias,1/65 duty )
	BSP_LCD_WriteCommand(0xa0);  // ADC select
	BSP_LCD_WriteCommand(0xc8);  // command output select
	BSP_LCD_WriteCommand(0x2f);  // power control
	BSP_LCD_WriteCommand(0x22);  // select resistor ratio Rb/Ra
	BSP_LCD_WriteCommand(0x81);  // select volume
	BSP_LCD_WriteCommand(48);   // vop
	BSP_LCD_WriteCommand(0xf8);  // x4
	BSP_LCD_WriteCommand(0x08);  // x4
	BSP_LCD_WriteCommand(0xaf);  //display on
	
	BSP_LCD_ClearScreen();	//清屏
	
	BSP_LCD_BackLightSet_Port(64);
}

//LCD液晶屏关闭
void BSP_LCD_Default(void)
{
	BSP_LCD_Default_Port();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//LCD液晶屏 GRAM数据刷新到屏幕  42ms
void BSP_LCD_GramToScreen(void)
{
	BSP_LCD_FillScreen(lcd.gram);
}

//LCD液晶屏 清屏(RAM操作)  1ms
void BSP_LCD_ClearScreen_Gram(uint8_t color)
{
	if(color == 0)
	{
		for(uint16_t i=0;i<(128*8);i++)
		{
			lcd.gram[i] = 0x00;
		}
	}
	else
	{
		for(uint16_t i=0;i<(128*8);i++)
		{
			lcd.gram[i] = 0xFF;
		}
	}
}

//LCD液晶屏 整体填充(RAM操作)
void BSP_LCD_FillScreen_Gram(uint8_t* fill_data)
{
	for(uint16_t i=0;i<(128*8);i++)
	{
		lcd.gram[i] = fill_data[i];
	}
}

//LCD液晶屏 画点(RAM操作)  7.5us
void BSP_LCD_DrawPixel_Gram(uint8_t x, uint8_t y, uint8_t color)
{
	if(x > 127)	x = 127;
	if(y > 63) y = 63;
	
	uint8_t page_addr = (y/8);
	uint8_t page_addr_inbyte = (y%8);
	uint8_t column_addr = x;
	
	if(color == 0)
	{
		lcd.gram[(uint16_t)page_addr*128 + (uint16_t)column_addr] &= (~(0x01<<page_addr_inbyte));
	}
	else
	{
		lcd.gram[(uint16_t)page_addr*128 + (uint16_t)column_addr] |= (0x01<<page_addr_inbyte);
	}
	
}

//LCD液晶屏 读点(RAM操作)
uint8_t BSP_LCD_ReadPixel_Gram(uint8_t x, uint8_t y)
{
	if(x > 127)	x = 127;
	if(y > 63) y = 63;
	
	uint8_t page_addr = (y/8);
	uint8_t page_addr_inbyte = (y%8);
	uint8_t column_addr = x;
	
	uint8_t readpoint = (lcd.gram[(uint16_t)page_addr*128 + column_addr] & (0x01<<page_addr_inbyte));
	if(readpoint)return 1;
	else return 0;
}


//LCD液晶屏 画线(RAM操作)  1ms
void BSP_LCD_DrawLine_Gram(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint8_t color)
{
	int16_t xerr=0,yerr=0,delta_x,delta_y,distance; 
	int16_t incx,incy,uRow,uCol; 

	delta_x=x1-x0; //计算坐标增量 
	delta_y=y1-y0; 
	uRow=x0; 
	uCol=y0; 
	
	if(delta_x>0)incx=1; //设置单步方向 
	else if(delta_x==0)incx=0;//垂直线 
	else {incx=-1;delta_x=-delta_x;} 
	if(delta_y>0)incy=1; 
	else if(delta_y==0)incy=0;//水平线 
	else{incy=-1;delta_y=-delta_y;} 
	if( delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
	else distance=delta_y;
	
	for(uint16_t t=0; t<=distance+1; t++)//画线输出 
	{
		BSP_LCD_DrawPixel_Gram(uRow, uCol, color);
		
		xerr+=delta_x ; 
		yerr+=delta_y ; 
		if(xerr>distance) 
		{ 
			xerr-=distance; 
			uRow+=incx; 
		} 
		if(yerr>distance) 
		{ 
			yerr-=distance; 
			uCol+=incy; 
		} 
	}
}

//LCD液晶屏 矩形填充(RAM操作)  42ms
void BSP_LCD_DrawRect_Gram(uint8_t x0, uint8_t y0, uint8_t width, uint8_t height, uint8_t color)
{
	for(uint8_t j=0;j<height;j++)	//行
	{
		for(uint8_t i=0;i<width;i++)
		{
			BSP_LCD_DrawPixel_Gram(x0+i, y0+j, color);
		}
	}
}

//LCD液晶屏 操作区域反色
void BSP_LCD_SetReverse_Gram(uint8_t x0, uint8_t y0, uint8_t width, uint8_t height)
{
	for(uint8_t j=0; j<height; j++)
	{
		for(uint8_t i=0; i<width; i++)
		{
			uint8_t r_p = BSP_LCD_ReadPixel_Gram(x0+i, y0+j);
			BSP_LCD_DrawPixel_Gram(x0+i, y0+j, (!r_p));
			
		}
	}
}



//显示一个ICO图标
void BSP_LCD_DrawIco_Gram(uint8_t x0, uint8_t y0, uint8_t width, uint8_t height, const unsigned char* ico_code, uint8_t color)
{
	uint8_t point = 0;
	
	for(uint8_t j=0; j<height; j++)
	{
		for(uint8_t t=0; t<(width/8); t++)
		{
			uint8_t temp = ico_code[point++];
			for(uint8_t i=0; i<8; i++)
			{
				if(temp&0x01)
				{
					BSP_LCD_DrawPixel_Gram(x0+t*8+i, y0+j, color);
				}
				temp>>=1;
			}
		}
	}
}
	

//显示一个字符8*5
static void BSP_LCD_DrawChar_T0805_Gram(uint8_t x,uint8_t y, char data_c, uint8_t color)
{
	data_c=data_c-' ';//得到偏移后的值
	
	for(uint8_t j=0;j<8;j++)
	{
		uint8_t temp = ASCII_0805[data_c*8+j];	//调用字体
		for(uint8_t i=0;i<5;i++)
		{
			if(temp&0x01)
			{
				BSP_LCD_DrawPixel_Gram(x+i, y+j, color);
			}
			temp>>=1;
		}
	}
}
//显示一个字符12*6
static void BSP_LCD_DrawChar_T1206_Gram(uint8_t x,uint8_t y, char data_c, uint8_t color)
{
	data_c=data_c-' ';//得到偏移后的值
	
	for(uint8_t j=0;j<12;j++)
	{
		uint8_t temp = ASCII_1206[data_c*12+j];	//调用字体
		for(uint8_t i=0;i<6;i++)
		{
			if(temp&0x01)
			{
				BSP_LCD_DrawPixel_Gram(x+i, y+j, color);
			}
			temp>>=1;
		}
	}
}
//显示一个字符16*8
static void BSP_LCD_DrawChar_T1608_Gram(uint8_t x,uint8_t y, char data_c, uint8_t color)
{
	data_c=data_c-' ';//得到偏移后的值
	
	for(uint8_t j=0;j<16;j++)
	{
		uint8_t temp = ASCII_1608[data_c*16+j];	//调用字体
		for(uint8_t i=0;i<8;i++)
		{
			if(temp&0x01)
			{
				BSP_LCD_DrawPixel_Gram(x+i, y+j, color);
			}
			temp>>=1;
		}
	}
}

//显示字符串8*6
void BSP_LCD_DrawString_T0806_Gram(uint8_t x, uint8_t y, char* data_str, uint8_t color)
{
	while(*data_str != '\0')
	{		
		BSP_LCD_DrawChar_T0805_Gram(x, y, *data_str, color);
		x += 6;
		data_str++;
	}
}
//显示字符串12*7
void BSP_LCD_DrawString_T1207_Gram(uint8_t x, uint8_t y, char* data_str, uint8_t color)
{
	while(*data_str != '\0')
	{		
		BSP_LCD_DrawChar_T1206_Gram(x, y, *data_str, color);
		x += 7;
		data_str++;
	}
}
//显示字符串16*9
void BSP_LCD_DrawString_T1609_Gram(uint8_t x, uint8_t y, char* data_str, uint8_t color)
{
	while(*data_str != '\0')
	{		
		BSP_LCD_DrawChar_T1608_Gram(x, y, *data_str, color);
		x += 9;
		data_str++;
	}
}

