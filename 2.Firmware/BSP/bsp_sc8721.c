#include "bsp_sc8721.h"
#include "user_config.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//SC8721寄存器写入-接口函数
#define BSP_SC8721_WriteReg(addr, num, data)			CSP_IIC2_MultipleWrite(addr, num, BSP_SC8721_ADDR_8BIT, data)

//SC8721寄存器读取-接口函数
#define BSP_SC8721_ReadReg(addr, num, data)				CSP_IIC2_MultipleRead(addr, num, BSP_SC8721_ADDR_8BIT, data)

//SC8721-CE引脚控制
#define BSP_SC8721_CE_H()		gpio_bit_set(GPIOA, GPIO_PIN_4)
#define BSP_SC8721_CE_L()		gpio_bit_reset(GPIOA, GPIO_PIN_4)

//SC8721延时-接口函数
#define BSP_SC8721_Delay(ms)		delay_1ms(ms)



//SC8721获取输出电压-接口函数
static float BSP_SC8721_GetVoltage_Port(void)
{
	float vol = CSP_ADC_GetChannelVol(0);
	
	//电阻分压计算总电压 Ru=100K Rd=11K
	return ((100.0+11.0)*vol/11.0f);	
}

//SC8721获取输出电流-接口函数
static float BSP_SC8721_GetCurrent_Port(void)
{
	float v_cso = CSP_ADC_GetChannelVol(1);
	
	return ((v_cso*2000.0f)/(BSP_SC8721_RS*BSP_SC8721_RCSO));
}

//SC8721 IO接口打开-接口函数
static void BSP_SC8721_Init_Port(void)
{
	//SC8721使能引脚  PA4
	rcu_periph_clock_enable(RCU_GPIOA);
	gpio_bit_reset(GPIOA, GPIO_PIN_4);
	gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_4);
	gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	BSP_SC8721_CE_H();	//高电平打开
	
	//电压电流ADC采集
	CSP_ADC_Init();
	
	//通信接口初始化
	CSP_IIC2_Init();
}

//SC8721 IO接口关闭-接口函数
static void BSP_SC8721_Default_Port(void)
{
	CSP_ADC_DeInit();
	
	CSP_IIC2_DeInit();
	
	BSP_SC8721_CE_L();	//低电平关闭
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//设置输出电流最大值
uint8_t BSP_SC8721_SetCLimitValue(float current)
{
	//计算CSO数值
	float cso_reg_f = (current*BSP_SC8721_RS*BSP_SC8721_RCSO)/8.0f - 1;
	uint8_t cso_reg = 0;
	if(cso_reg_f < 0)
	{
		cso_reg = 0;
	}
	else if(cso_reg_f > 255)
	{
		cso_reg = 255;
	}
	else
	{
		cso_reg = cso_reg_f;
	}
	
	//写入CSO数值
	uint8_t res  = BSP_SC8721_WriteReg(BSP_SC8721_REG_CSO, 1, &cso_reg);
	if(res == 1)	
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


//设置输出电压
uint8_t BSP_SC8721_SetVoutValue(float vout)
{
	//计算VOUT_SET_H VOUT_SET_L数值
	uint8_t vout_set_h = 0, vout_set_l = 0;
	if(vout > 5.0f)	
	{
		float offset_v = (vout - 5.0f);
		uint16_t offset_reg = (offset_v / 0.02f);
		if(offset_reg > 1023)
		{
			offset_reg = 1023;
		}
		
		vout_set_h = ((offset_reg>>2) & 0x00FF);
		vout_set_l = (offset_reg & 0x0003);
		vout_set_l &= (~BIT2);	//FB_DIR=0
		
		
	}
	else if(vout < 5.0f)
	{
		float offset_v = (5.0f - vout);
		uint16_t offset_reg = (offset_v / 0.02f);
		if(offset_reg > 1023)
		{
			offset_reg = 1023;
		}
		
		vout_set_h = ((offset_reg>>2) & 0x00FF);
		vout_set_l = (offset_reg & 0x0003);
		vout_set_l |= (BIT2);	//FB_DIR=1
	}
	else
	{
		vout_set_h = 0;
		vout_set_l = 0;
	}
	
	vout_set_l |= (BIT3 | BIT4);	//FB_SEL=1 FB_ON=1
	
	//写入VOUT_SET_H VOUT_SET_L数值
	uint8_t res  = BSP_SC8721_WriteReg(BSP_SC8721_REG_VOUT_SET_H, 1, &vout_set_h);
	if(res == 1)	return 1;
	res  = BSP_SC8721_WriteReg(BSP_SC8721_REG_VOUT_SET_L, 1, &vout_set_l);
	if(res == 1)	return 1;
	
	return 0;
}

//DCDC输出开/关设置
uint8_t BSP_SC8721_SetStatus(uint8_t enable)
{
	//计算GLOBAL_CTRL寄存器数值
	uint8_t global_ctrl = 0;
	if(enable == 1)
	{
		global_ctrl &= (~BIT2);	//DIS_DCDC=0	
	}
	else
	{
		global_ctrl |= (BIT2);	//DIS_DCDC=1
	}
	global_ctrl |= (BIT1);	//LOAD REG((CSO_SET/VOUT_SET /FB_DIR))
	
	//写入GLOBAL_CTRL寄存器数值
	uint8_t res = BSP_SC8721_WriteReg(BSP_SC8721_REG_GLOBAL_CTRL, 1, &global_ctrl);
	if(res == 1)	return 1;
	
	return 0;
}

//获取过流限制状态标志位
uint8_t BSP_SC8721_GetIbusFlag(void)
{
	uint8_t status2 = 0;
	uint8_t res = 1;
	
	//BSP_SC8721_REG_STATUS_2
	res = BSP_SC8721_ReadReg(BSP_SC8721_REG_STATUS_2, 1, &status2);
	if(res == 1)	return 1;
	
	if((status2&BIT1) != 0)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}
	
//SC8721获取输出电压 V
float BSP_SC8721_GetVoltage(void)
{
	return BSP_SC8721_GetVoltage_Port();
}

//SC8721获取输出电流 A
float BSP_SC8721_GetCurrent(void)
{
	return BSP_SC8721_GetCurrent_Port();
}

//SC8721初始化
uint8_t BSP_SC8721_Init(void)
{
	BSP_SC8721_Init_Port();
	BSP_SC8721_Delay(1);
	
	uint8_t res  = 1;
	uint8_t reg_w;
	
	//BSP_SC8721_REG_GLOBAL_CTRL
	reg_w = 0;
	reg_w |= (BIT2); 	//关闭DCDC
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_GLOBAL_CTRL, 1, &reg_w);	
	if(res == 1)	return 1;
	
	//BSP_SC8721_REG_SYS_SET
	reg_w = 0;
	reg_w |= (BIT7);		//force pwm mode
	reg_w &= (~BIT6);		//dead time 20ns
	reg_w &= (~BIT4);		//VINREG disable
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_SYS_SET, 1, &reg_w);	
	if(res == 1)	return 1;
	
	//BSP_SC8721_REG_FREQ_SET
	reg_w = 0x10;	//开关频率 720K Hz
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_FREQ_SET, 1, &reg_w);	
	if(res == 1)	return 1;
	
	return 0;
}

//SC8721关闭
uint8_t BSP_SC8721_Default(void)
{
	uint8_t res  = 1;
	uint8_t reg_w;
	
	//BSP_SC8721_REG_GLOBAL_CTRL
	reg_w = 0;
	reg_w |= (BIT2); 	//关闭DCDC
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_GLOBAL_CTRL, 1, &reg_w);	
	if(res == 1)	return 1;
	
	//BSP_SC8721_REG_SYS_SET
	reg_w = 0;
	reg_w |= (BIT7);		//force pwm mode
	reg_w &= (~BIT6);		//dead time 20ns
	reg_w &= (~BIT4);		//VINREG disable
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_SYS_SET, 1, &reg_w);	
	if(res == 1)	return 1;
	
	//BSP_SC8721_REG_FREQ_SET
	reg_w = 0x10;	//开关频率 720K Hz
	res = BSP_SC8721_WriteReg(BSP_SC8721_REG_FREQ_SET, 1, &reg_w);	
	if(res == 1)	return 1;
	
	BSP_SC8721_Default_Port();
	
	return 0;
}














