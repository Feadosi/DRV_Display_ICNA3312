/**
 ** Company: "-----"
 ** Author: Liamachka Feadosi
 ** Created on: 25.02.2026
 **/

#ifndef INC_ICNA3312_H_
#define INC_ICNA3312_H_

/**************************INCLUDES***********************************/
#include "stm32g4xx_hal.h"
/*************************END INCLUDES********************************/

/*************************ENUMERATIONS********************************/
#define ICNA3312_LENGTH   368
#define ICNA3312_WIDTH    448
/***********************END ENUMERATIONS******************************/

/***************************STRUCTS***********************************/

/*************************END STRUCTS*********************************/

/**************************DEFINES************************************/
#define ICNA3312_WHITE            0xFFFF
#define ICNA3312_BLACK            0x0000
#define ICNA3312_BLUE             0x001F
#define ICNA3312_BRED             0xF81F
#define ICNA3312_GRED             0xFFE0
#define ICNA3312_GBLUE            0x07FF
#define ICNA3312_RED              0xF800
#define ICNA3312_MAGENTA          0xF81F
#define ICNA3312_GREEN            0x07E0
#define ICNA3312_CYAN             0x7FFF
#define ICNA3312_YELLOW           0xFFE0
#define ICNA3312_BROWN            0xBC40
#define ICNA3312_BRRED            0xFC07
#define ICNA3312_GRAY             0x8430
#define ICNA3312_DARKBLUE         0x01CF
#define ICNA3312_LIGHTBLUE        0x7D7C
#define ICNA3312_GRAYBLUE         0x5458
#define ICNA3312_LIGHTGREEN       0x841F
#define ICNA3312_LGRAY            0xC618
#define ICNA3312_LGRAYBLUE        0xA651
#define ICNA3312_LBBLUE           0x2B12
//------------------------------------------------
#define ICNA3312_RES_Clr()   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET) //RES
#define ICNA3312_RES_Set()   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET)
#define ICNA3312_CS_Clr()    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET)//CS
#define ICNA3312_CS_Set()    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET)
//------------------------------------------------

/************************END DEFINES**********************************/

/*********************PROTOTYPE FUNCTIONS*****************************/
void ICNA3312_Init(void);
void ICNA3312_QSPI_SendCommand(uint8_t *cmd, uint32_t size);
void ICNA3312_QSPI_SendData(uint8_t *data, uint32_t size);
void ICNA3312_WriteParameter(uint8_t d);
void ICNA3312_WriteRegister(uint8_t cmd);
void ICNA3312_AddressSet(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void ICNA3312_Fill(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint16_t color);
void ICNA3312_ShowPicture(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint8_t pic[]);
/*******************END PROTOTYPE FUNCTIONS***************************/

#endif /* INC_ICNA3312_H_ */
