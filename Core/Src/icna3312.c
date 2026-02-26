/**
 ** Company: "-----"
 ** Author: Liamachka Feadosi
 ** Created on: 25.02.2026
 **/

/***************************Includes**********************************/
#include "icna3312.h"
/*************************End Includes********************************/

/**************************Variables**********************************/
/*---------------Extern-------------------*/
extern QSPI_HandleTypeDef hqspi1;
/*-------------End Extern-----------------*/

/*---------------General------------------*/

/*-------------End General----------------*/
/************************End Variables********************************/

/**************************Functions**********************************/
/** ===========================================
 **  Function name : ICNA3312_Init()
 **  Description   : Initializes the ICNA3312 AMOLED controller:
 **                  hardware reset, configuration of color mode,
 **                  brightness and display parameters, exit sleep
 **                  mode and turn display ON.
 **  Parameters    : None
 **  Return        : None
 ** ============================================*/
void ICNA3312_Init(void)
{
  ICNA3312_RES_Clr();
  HAL_Delay(100);
  ICNA3312_RES_Set();
  HAL_Delay(100);

  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0xFE); ICNA3312_WriteParameter(0x00); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0xC4); ICNA3312_WriteParameter(0x80); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x3A); ICNA3312_WriteParameter(0x55); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x35); ICNA3312_WriteParameter(0x00); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x53); ICNA3312_WriteParameter(0x20); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x51); ICNA3312_WriteParameter(0xFF); ICNA3312_CS_Set();
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x63); ICNA3312_WriteParameter(0xFF); ICNA3312_CS_Set();

  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x11); ICNA3312_CS_Set();
  HAL_Delay(100);
  ICNA3312_CS_Clr(); ICNA3312_WriteRegister(0x29); ICNA3312_CS_Set();
  HAL_Delay(100);

}

/** ===========================================
 **  Function name : ICNA3312_QSPI_SendCommand()
 **  Description   : Sends command or parameter bytes to the ICNA3312
 **                  controller via QSPI in single-line mode.
 **                  Used for register writes and control commands.
 **  Parameters    : cmd  - Pointer to command buffer
 **                  size - Number of bytes to send
 **  Return        : None
 ** ============================================*/
void ICNA3312_QSPI_SendCommand(uint8_t *cmd, uint32_t size)
{
  QSPI_CommandTypeDef sCommand = {0};

  sCommand.InstructionMode   = QSPI_INSTRUCTION_NONE;
  sCommand.AddressMode       = QSPI_ADDRESS_NONE;
  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode          = QSPI_DATA_1_LINE;
  sCommand.DummyCycles       = 0;
  sCommand.NbData            = size;
  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  sCommand.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  HAL_QSPI_Command(&hqspi1, &sCommand, HAL_MAX_DELAY);
  HAL_QSPI_Transmit(&hqspi1, cmd, HAL_MAX_DELAY);
}

/** ===========================================
 **  Function name : ICNA3312_QSPI_SendData()
 **  Description   : Sends pixel data to the ICNA3312 controller
 **                  via QSPI in 4-line (Quad SPI) mode.
 **                  Used for high-speed GRAM data transfer.
 **  Parameters    : data - Pointer to pixel data buffer
 **                  size - Number of bytes to send
 **  Return        : None
 ** ============================================*/
void ICNA3312_QSPI_SendData(uint8_t *data, uint32_t size)
{
  QSPI_CommandTypeDef sCommand = {0};

  sCommand.InstructionMode   = QSPI_INSTRUCTION_NONE;
  sCommand.AddressMode       = QSPI_ADDRESS_NONE;
  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode          = QSPI_DATA_4_LINES;
  sCommand.DummyCycles       = 0;
  sCommand.NbData            = size;
  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  sCommand.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  HAL_QSPI_Command(&hqspi1, &sCommand, HAL_MAX_DELAY);
  HAL_QSPI_Transmit(&hqspi1, data, HAL_MAX_DELAY);
}

/** ===========================================
 **  Function name : ICNA3312_WriteParameter()
 **  Description   : Sends a single parameter byte to the display
 **                  controller in single-line QSPI mode.
 **                  Typically used after a register command.
 **  Parameters    : d - Parameter byte
 **  Return        : None
 ** ============================================*/
void ICNA3312_WriteParameter(uint8_t d)
{
  ICNA3312_QSPI_SendCommand((uint8_t*)&d, 1);
}

/** ===========================================
 **  Function name : ICNA3312_WriteRegister()
 **  Description   : Sends a register command to the ICNA3312
 **                  controller using formatted command sequence.
 **                  Prepares the command header and transmits it.
 **  Parameters    : cmd - Register command code
 **  Return        : None
 ** ============================================*/
void ICNA3312_WriteRegister(uint8_t cmd)
{
  uint8_t ptr[4] = {0x02, 0x00, (uint8_t)cmd, 0x00};
  ICNA3312_QSPI_SendCommand(ptr, 4);
}

/** ===========================================
 **  Function name : ICNA3312_AddressSet()
 **  Description   : Sets the active drawing window (column and row
 **                  address range) in display GRAM.
 **                  All subsequent pixel data will be written
 **                  inside this defined area.
 **  Parameters    : x1 - Start column
 **                  y1 - Start row
 **                  x2 - End column
 **                  y2 - End row
 **  Return        : None
 ** ============================================*/
void ICNA3312_AddressSet(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
  ICNA3312_CS_Clr();
  ICNA3312_WriteRegister(0x2a);
  ICNA3312_WriteParameter((x1+12)>>8);
  ICNA3312_WriteParameter(x1+12);
  ICNA3312_WriteParameter((x2+12)>>8);
  ICNA3312_WriteParameter(x2+12);
  ICNA3312_CS_Set();

  ICNA3312_CS_Clr();
  ICNA3312_WriteRegister(0x2b);
  ICNA3312_WriteParameter(y1>>8);
  ICNA3312_WriteParameter(y1);
  ICNA3312_WriteParameter(y2>>8);
  ICNA3312_WriteParameter(y2);
  ICNA3312_CS_Set();
}

/** ===========================================
 **  Function name : ICNA3312_Fill()
 **  Description   : Fills a rectangular area of the display with
 **                  a solid RGB565 color using Quad-SPI data transfer.
 **                  Pixel data is written line-by-line.
 **  Parameters    : x      - Start column
 **                  y      - Start row
 **                  length - Width of area in pixels
 **                  width  - Height of area in pixels
 **                  color  - RGB565 color value
 **  Return        : None
 ** ============================================*/
void ICNA3312_Fill(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint16_t color)
{
  uint16_t i,j;
  uint8_t txmpt[width * 2];

  for(i = 0; i < width * 2; i+=2)
  {
    txmpt[i] = color >> 8;
    txmpt[i+1] = color;
  }

  ICNA3312_AddressSet(x, y, x + length - 1, y + width - 1);
  ICNA3312_CS_Clr();
  ICNA3312_WriteParameter(0x32);
  ICNA3312_WriteParameter(0x00);
  ICNA3312_WriteParameter(0x2c);
  ICNA3312_WriteParameter(0x00);

//  By line
  for(i = 0; i < length; i++)
  {
    ICNA3312_QSPI_SendData(txmpt, width * 2);
  }

//  By pixel
//  for(i = 0; i < length; i++)
//  {
//    for(j = 0; j < width; j++)
//    {
//      ICNA3312_QSPI_SendData(txmpt, 2);
//    }
//  }
  ICNA3312_CS_Set();
}

/** ===========================================
 **  Function name : ICNA3312_ShowPicture()
 **  Description   : Displays a bitmap image inside a specified
 **                  rectangular area using Quad-SPI transfer.
 **                  Image must be in RGB565 format.
 **  Parameters    : x      - Start column
 **                  y      - Start row
 **                  length - Image width in pixels
 **                  width  - Image height in pixels
 **                  pic    - Pointer to RGB565 image buffer
 **  Return        : None
 ** ============================================*/
void ICNA3312_ShowPicture(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint8_t pic[])
{
  uint16_t i;
  uint32_t k = 0;

  ICNA3312_AddressSet(x, y, x + length - 1, y + width - 1);
  ICNA3312_CS_Clr();
  ICNA3312_WriteParameter(0x32);
  ICNA3312_WriteParameter(0x00);
  ICNA3312_WriteParameter(0x2c);
  ICNA3312_WriteParameter(0x00);

  for (i = 0; i < length; i++)
  {
    ICNA3312_QSPI_SendData((uint8_t*) (pic + k), width * 2);
    k+=width * 2;
  }
  ICNA3312_CS_Set();
}

/************************End Functions********************************/
