#include "stm32f10x.h"
#include "OLED_Font.h"

/*Pin configuration*/
#define OLED_W_SCL(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_8, (BitAction)(x))
#define OLED_W_SDA(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_9, (BitAction)(x))

/*Pin initialization*/
void OLED_I2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}

/**
  * @brief  I2C start
  * @param  none
  * @retval none
  */
void OLED_I2C_Start(void)
{
	OLED_W_SDA(1);
	OLED_W_SCL(1);
	OLED_W_SDA(0);
	OLED_W_SCL(0);
}

/**
  * @brief  I2C stop
  * @param  none
  * @retval none
  */
void OLED_I2C_Stop(void)
{
	OLED_W_SDA(0);
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}

/**
  * @brief  I2C send one byte
  * @param  Byte the byte to send
  * @retval none
  */
void OLED_I2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i++)
	{
		OLED_W_SDA(!!(Byte & (0x80 >> i)));
		OLED_W_SCL(1);
		OLED_W_SCL(0);
	}
	OLED_W_SCL(1);	//one extra clock, acknowledge signal not handled
	OLED_W_SCL(0);
}

/**
  * @brief  OLED write command
  * @param  Command the command to write
  * @retval none
  */
void OLED_WriteCommand(uint8_t Command)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//slave address
	OLED_I2C_SendByte(0x00);		//write command
	OLED_I2C_SendByte(Command); 
	OLED_I2C_Stop();
}

/**
  * @brief  OLED write data
  * @param  Data the data to write
  * @retval none
  */
void OLED_WriteData(uint8_t Data)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//slave address
	OLED_I2C_SendByte(0x40);		//write data
	OLED_I2C_SendByte(Data);
	OLED_I2C_Stop();
}

/**
  * @brief  OLED set cursor position
  * @param  Y the coordinate in the downward direction with top-left corner as origin, range: 0~7
  * @param  X the coordinate in the rightward direction with top-left corner as origin, range: 0~127
  * @retval none
  */
void OLED_SetCursor(uint8_t Y, uint8_t X)
{
	OLED_WriteCommand(0xB0 | Y);					//set Y position
	OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));	//set X position high 4 bits
	OLED_WriteCommand(0x00 | (X & 0x0F));			//set X position low 4 bits
}

/**
  * @brief  OLED clear screen
  * @param  none
  * @retval none
  */
void OLED_Clear(void)
{  
	uint8_t i, j;
	for (j = 0; j < 8; j++)
	{
		OLED_SetCursor(j, 0);
		for(i = 0; i < 128; i++)
		{
			OLED_WriteData(0x00);
		}
	}
}

/**
  * @brief  OLED display one character
  * @param  Line line position, range: 1~4
  * @param  Column column position, range: 1~16
  * @param  Char the character to display, range: ASCII printable characters
  * @retval none
  */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{      	
	uint8_t i;
	OLED_SetCursor((Line - 1) * 2, (Column - 1) * 8);		//set cursor position to upper half
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i]);			//display upper half content
	}
	OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);	//set cursor position to lower half
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);		//display lower half content
	}
}

/**
  * @brief  OLED display string
  * @param  Line starting line position, range: 1~4
  * @param  Column starting column position, range: 1~16
  * @param  String the string to display, range: ASCII printable characters
  * @retval none
  */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i++)
	{
		OLED_ShowChar(Line, Column + i, String[i]);
	}
}

/**
  * @brief  OLED power function
  * @retval return value equals X raised to Y
  */
uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}

/**
  * @brief  OLED display number (decimal, positive)
  * @param  Line starting line position, range: 1~4
  * @param  Column starting column position, range: 1~16
  * @param  Number the number to display, range: 0~4294967295
  * @param  Length the length of the number to display, range: 1~10
  * @retval none
  */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}

/**
  * @brief  OLED display number (decimal, signed)
  * @param  Line starting line position, range: 1~4
  * @param  Column starting column position, range: 1~16
  * @param  Number the number to display, range: -2147483648~2147483647
  * @param  Length the length of the number to display, range: 1~10
  * @retval none
  */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
	uint8_t i;
	uint32_t Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(Line, Column, '+');
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(Line, Column, '-');
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i + 1, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}

/**
  * @brief  OLED display number (hexadecimal, positive)
  * @param  Line starting line position, range: 1~4
  * @param  Column starting column position, range: 1~16
  * @param  Number the number to display, range: 0~0xFFFFFFFF
  * @param  Length the length of the number to display, range: 1~8
  * @retval none
  */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)							
	{
		SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
		if (SingleNumber < 10)
		{
			OLED_ShowChar(Line, Column + i, SingleNumber + '0');
		}
		else
		{
			OLED_ShowChar(Line, Column + i, SingleNumber - 10 + 'A');
		}
	}
}

/**
  * @brief  OLED display number (binary, positive)
  * @param  Line starting line position, range: 1~4
  * @param  Column starting column position, range: 1~16
  * @param  Number the number to display, range: 0~1111 1111 1111 1111
  * @param  Length the length of the number to display, range: 1~16
  * @retval none
  */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(2, Length - i - 1) % 2 + '0');
	}
}

/**
  * @brief  OLED initialization
  * @param  none
  * @retval none
  */
void OLED_Init(void)
{
	uint32_t i, j;
	
	for (i = 0; i < 1000; i++)			//power-on delay
	{
		for (j = 0; j < 1000; j++);
	}
	
	OLED_I2C_Init();			//port initialization
	
	OLED_WriteCommand(0xAE);	//turn off display
	
	OLED_WriteCommand(0xD5);	//set display clock divide ratio/oscillator frequency
	OLED_WriteCommand(0x80);
	
	OLED_WriteCommand(0xA8);	//set multiplex ratio
	OLED_WriteCommand(0x3F);
	
	OLED_WriteCommand(0xD3);	//set display offset
	OLED_WriteCommand(0x00);
	
	OLED_WriteCommand(0x40);	//set display start line
	
	OLED_WriteCommand(0xA1);	//set left-right direction, 0xA1 normal 0xA0 mirrored left-right
	
	OLED_WriteCommand(0xC8);	//set up-down direction, 0xC8 normal 0xC0 mirrored up-down

	OLED_WriteCommand(0xDA);	//set COM pin hardware configuration
	OLED_WriteCommand(0x12);
	
	OLED_WriteCommand(0x81);	//set contrast control
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9);	//set pre-charge period
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB);	//set VCOMH deselect level
	OLED_WriteCommand(0x30);

	OLED_WriteCommand(0xA4);	//set entire display on/off

	OLED_WriteCommand(0xA6);	//set normal/inverse display

	OLED_WriteCommand(0x8D);	//set charge pump
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xAF);	//turn on display
		
	OLED_Clear();				//OLED clear screen
}
