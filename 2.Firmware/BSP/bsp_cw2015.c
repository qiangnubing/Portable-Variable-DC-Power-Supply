#include "bsp_cw2015.h"


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//CW2015寄存器写入-接口函数
#define BSP_CW2015_WriteReg(addr, data)			CSP_IIC1_SingleWrite(addr, data, BSP_CW2015_ADDR_8BIT)

//CW2015寄存器读取-接口函数
#define BSP_CW2015_ReadReg(addr, data)			CSP_IIC1_SingleRead(addr, BSP_CW2015_ADDR_8BIT, data)

//CW2015延时-接口函数
#define BSP_CW2015_Delay(ms)		HAL_Delay(ms)		

//CW2015 IO接口打开-接口函数
static void BSP_CW2015_Init_Port(void)
{
	CSP_IIC1_Init();
}

//CW2015 IO接口关闭-接口函数
static void BSP_CW2015_Default_Port(void)
{
	CSP_IIC1_DeInit();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//CW2015 初始化
uint8_t BSP_CW2015_Init(void)
{
	//IO口初始化
	BSP_CW2015_Init_Port();
	
	uint8_t temp = 0;
	uint8_t res = 1;
	
	//设置MODE寄存器
	res = BSP_CW2015_ReadReg(BSP_CW2015_REG_MODE, &temp);
	if(res == 1)	return 1;
	if(temp != 0x00)	
	{
		res = BSP_CW2015_WriteReg(BSP_CW2015_REG_MODE, 0x00);
		if(res == 1)	return 1;
	}
	
	return 0;
}

//CW2015 关闭
uint8_t BSP_CW2015_Default(void)
{
	uint8_t res = 1;
	
	//进入休眠状态
	res = BSP_CW2015_WriteReg(BSP_CW2015_REG_MODE, 0xC0);
	if(res == 1)	return 1;
	
	//IO口关闭
	BSP_CW2015_Default_Port();
	
	return 0;
}


//CW2015 读取电池电压
float BSP_CW2015_GetVSell(void)
{
	uint8_t vcell1 = 0, vcell2 = 0;
	uint8_t res = 1;
	
	//读取电压寄存器
	res = BSP_CW2015_ReadReg(BSP_CW2015_REG_VCELL1, &vcell1);
	if(res == 1)	return 0;
	res = BSP_CW2015_ReadReg(BSP_CW2015_REG_VCELL2, &vcell2);
	if(res == 1)	return 0;
	uint16_t vcell_reg = ((uint16_t)vcell1<<8) + vcell2;
	
	//计算并返回电压
	return ((float)vcell_reg*0.305f/1000.0f);
}

//CW2015 读取电池电量
float BSP_CW2015_GetSoc(void)
{
	uint8_t soc1 = 0, soc2 = 0;
	uint8_t res = 1;
	
	//读取电量寄存器
	res = BSP_CW2015_ReadReg(BSP_CW2015_REG_SOC1, &soc1);
	if(res == 1)	return 0;
	res = BSP_CW2015_ReadReg(BSP_CW2015_REG_SOC2, &soc2);
	if(res == 1)	return 0;
	
	//计算并返回电量
	return ((float)soc1 + ((float)soc2/256.0f));
}





