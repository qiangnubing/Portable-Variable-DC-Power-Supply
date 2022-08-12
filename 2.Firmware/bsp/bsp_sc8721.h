#ifndef __BSP_SC8721_H__
#define __BSP_SC8721_H__

#include "csp_iic2.h"
#include "csp_adc.h"

//SC8721芯片地址
#define BSP_SC8721_ADDR_7BIT			0x62
#define BSP_SC8721_ADDR_8BIT			(BSP_SC8721_ADDR_7BIT<<1)

//SC8721寄存器地址
#define BSP_SC8721_REG_CSO							0x01
#define BSP_SC8721_REG_SLOPE_COMP				0x02
#define BSP_SC8721_REG_VOUT_SET_H				0x03
#define BSP_SC8721_REG_VOUT_SET_L				0x04
#define BSP_SC8721_REG_GLOBAL_CTRL			0x05
#define BSP_SC8721_REG_SYS_SET					0x06
#define BSP_SC8721_REG_RESERVED					0x07
#define BSP_SC8721_REG_FREQ_SET					0x08
#define BSP_SC8721_REG_STATUS_1					0x09
#define BSP_SC8721_REG_STATUS_2					0x0A

//SC8721 电流采样电阻阻值
#define BSP_SC8721_RS					0.01f
//SC8721 SCO引脚下拉电阻阻值
#define BSP_SC8721_RCSO				100000.0f//100000.0f				


uint8_t BSP_SC8721_SetCLimitValue(float current);
uint8_t BSP_SC8721_SetVoutValue(float vout);
uint8_t BSP_SC8721_SetStatus(uint8_t enable);
uint8_t BSP_SC8721_GetIbusFlag(void);

float BSP_SC8721_GetVoltage(void);
float BSP_SC8721_GetCurrent(void);

uint8_t BSP_SC8721_Init(void);
uint8_t BSP_SC8721_Default(void);

#endif
