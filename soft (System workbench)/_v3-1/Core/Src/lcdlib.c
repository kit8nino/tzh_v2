#include "lcdlib.h"
#include "freertos.h"
//Á
const uint8_t rus_B[8]  = {
  0b11111,
  0b10000,
  0b10000,
  0b11110,
  0b10001,
  0b10001,
  0b11110,
  0b00000
};
//Ã
const uint8_t rus_G[8]  = {
  0b11111,
  0b10000,
  0b10000,
  0b10000,
  0b10000,
  0b10000,
  0b10000,
  0b00000
};
//Ä
const uint8_t rus_D[8]  = {
  0b00110,
  0b01010,
  0b01010,
  0b01010,
  0b01010,
  0b01010,
  0b11111,
  0b10001
};
//Æ
const uint8_t rus_ZH[8]  = {
  0b10101,
  0b10101,
  0b10101,
  0b01110,
  0b10101,
  0b10101,
  0b10101,
  0b00000
};
//Ç
const uint8_t rus_Z[8]  = {
  0b01110,
  0b10001,
  0b00001,
  0b00110,
  0b00001,
  0b10001,
  0b01110,
  0b00000
};
//È
const uint8_t rus_I[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b10011,
  0b10101,
  0b11001,
  0b10001,
  0b00000
};
//É
const uint8_t rus_II[8]  = {
  0b10101,
  0b10001,
  0b10001,
  0b10011,
  0b10101,
  0b11001,
  0b10001,
  0b00000
};
//Ë
const uint8_t rus_L[8]  = {
  0b00111,
  0b01001,
  0b01001,
  0b01001,
  0b01001,
  0b01001,
  0b10001,
  0b00000
};
//Ï
const uint8_t rus_P[8]  = {
  0b11111,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b00000
};
//Ó
const uint8_t rus_U[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b01111,
  0b00001,
  0b10001,
  0b01110,
  0b00000
};
//Ô
const uint8_t rus_F[8]  = {
  0b00100,
  0b01110,
  0b10101,
  0b10101,
  0b10101,
  0b01110,
  0b00100,
  0b00000
};
//Ö
const uint8_t rus_TS[8]  = {
  0b10010,
  0b10010,
  0b10010,
  0b10010,
  0b10010,
  0b10010,
  0b11111,
  0b00001
};
//×
const uint8_t rus_CH[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b01111,
  0b00001,
  0b00001,
  0b00001,
  0b00000
};
//Ø
const uint8_t rus_SH[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b10101,
  0b10101,
  0b10101,
  0b11111,
  0b00000
};
//Ù
const uint8_t rus_SCH[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b10101,
  0b10101,
  0b10101,
  0b11111,
  0b00001
};
//Ú
const uint8_t rus_tverd[8]  = {
  0b11000,
  0b01000,
  0b01000,
  0b01110,
  0b01001,
  0b01001,
  0b01110,
  0b00000
};
//Û
const uint8_t rus_Y[8]  = {
  0b10001,
  0b10001,
  0b10001,
  0b11101,
  0b10011,
  0b10011,
  0b11101,
  0b00000
};
//Ü
const uint8_t rus_myagk[8]  = {
  0b10000,
  0b10000,
  0b10000,
  0b11110,
  0b10001,
  0b10001,
  0b11110,
  0b00000
};
//Ý
const uint8_t rus_EE[8]  = {
  0b01110,
  0b10001,
  0b00001,
  0b00111,
  0b00001,
  0b10001,
  0b01110,
  0b00000
};
//Þ
const uint8_t rus_YU[8]  = {
  0b10010,
  0b10101,
  0b10101,
  0b11101,
  0b10101,
  0b10101,
  0b10010,
  0b00000
};
//ß
const uint8_t rus_YA[8]  = {
  0b01111,
  0b10001,
  0b10001,
  0b01111,
  0b00101,
  0b01001,
  0b10001,
  0b00000
};
const uint8_t rus_b[8]  = {
  0b00011,
  0b01100,
  0b10000,
  0b11110,
  0b10001,
  0b10001,
  0b01110,
  0b00000
};//á
const uint8_t rus_v[8]  = {
  0b00000,
  0b00000,
  0b11110,
  0b10001,
  0b11110,
  0b10001,
  0b11110,
  0b00000
};//â
const uint8_t rus_g[8]  = {
  0b00000,
  0b00000,
  0b11110,
  0b10000,
  0b10000,
  0b10000,
  0b10000,
  0b00000
};//ã
const uint8_t rus_d[8]  = {
  0b00000,
  0b00000,
  0b00110,
  0b01010,
  0b01010,
  0b01010,
  0b11111,
  0b10001
};//ä
const uint8_t rus_yo[8]  = {
  0b01010,
  0b00000,
  0b01110,
  0b10001,
  0b11111,
  0b10000,
  0b01111,
  0b00000
};//¸
const uint8_t rus_zh[8]  = {
  0b00000,
  0b00000,
  0b10101,
  0b10101,
  0b01110,
  0b10101,
  0b10101,
  0b00000
};//æ
const uint8_t rus_z[8]  = {
  0b00000,
  0b00000,
  0b01110,
  0b10001,
  0b00110,
  0b10001,
  0b01110,
  0b00000
};//ç
const uint8_t rus_i[8]  = {
  0b00000,
  0b00000,
  0b10001,
  0b10011,
  0b10101,
  0b11001,
  0b10001,
  0b00000
};//è
const uint8_t rus_ii[8]  = {
  0b01010,
  0b00100,
  0b10001,
  0b10011,
  0b10101,
  0b11001,
  0b10001,
  0b00000
};//é
const uint8_t rus_k[8]  = {
  0b00000,
  0b00000,
  0b10010,
  0b10100,
  0b11000,
  0b10100,
  0b10010,
  0b00000
};//ê
const uint8_t rus_l[8]  = {
  0b00000,
  0b00000,
  0b00111,
  0b01001,
  0b01001,
  0b01001,
  0b10001,
  0b00000
};//ë
const uint8_t rus_m[8]  = {
  0b00000,
  0b00000,
  0b10001,
  0b11011,
  0b10101,
  0b10001,
  0b10001,
  0b00000
};//ì
const uint8_t rus_n[8]  = {
  0b00000,
  0b00000,
  0b10001,
  0b10001,
  0b11111,
  0b10001,
  0b10001,
  0b00000
};//í
const uint8_t rus_p[8]  = {
  0b00000,
  0b00000,
  0b11111,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b00000
};//ï
const uint8_t rus_t[8]  = {
  0b00000,
  0b00000,
  0b11111,
  0b00100,
  0b00100,
  0b00100,
  0b00100,
  0b00000
};//ò
const uint8_t rus_f[8]  = {
  0b00000,
  0b00000,
  0b00100,
  0b01110,
  0b10101,
  0b01110,
  0b00100,
  0b00000
};//ô
const uint8_t rus_ts[8]  = {
  0b00000,
  0b00000,
  0b10010,
  0b10010,
  0b10010,
  0b10010,
  0b11111,
  0b00001
};//ö
const uint8_t rus_ch[8]  = {
  0b00000,
  0b00000,
  0b10001,
  0b10001,
  0b01111,
  0b00001,
  0b00001,
  0b00000
};//÷
const uint8_t rus_sh[8]  = {
  0b00000,
  0b00000,
  0b10101,
  0b10101,
  0b10101,
  0b10101,
  0b11111,
  0b00000
};//ø
const uint8_t rus_sch[8]  = {
  0b00000,
  0b00000,
  0b10101,
  0b10101,
  0b10101,
  0b10101,
  0b11111,
  0b00001
};//ù
const uint8_t rus_tverd_mal[8]  = {
  0b00000,
  0b00000,
  0b11000,
  0b01000,
  0b01110,
  0b01001,
  0b01110,
  0b00000
};//ú
const uint8_t rus_y[8]  = {
  0b00000,
  0b00000,
  0b10001,
  0b10001,
  0b11101,
  0b10011,
  0b11101,
  0b00000
};//û
const uint8_t rus_myagk_mal[8]  = {
  0b00000,
  0b00000,
  0b10000,
  0b10000,
  0b11110,
  0b10001,
  0b11110,
  0b00000
};//ü
const uint8_t rus_ee[8]  = {
  0b00000,
  0b00000,
  0b01110,
  0b10001,
  0b00111,
  0b10001,
  0b01110,
  0b00000
};//ý
const uint8_t rus_yu[8]  = {
  0b00000,
  0b00000,
  0b10010,
  0b10101,
  0b11101,
  0b10101,
  0b10010,
  0b00000
};//þ
const uint8_t rus_ya[8]  = {
  0b00000,
  0b00000,
  0b01111,
  0b10001,
  0b01111,
  0b00101,
  0b01001,
  0b00000
};//ÿ


void lcdPinsLow()
{
    LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
    LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
    LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
    LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_RS_GPIO_Port->BRR |= LCD_RS_Pin;
	LCD_EN_GPIO_Port->BRR |= LCD_EN_Pin;
}

void lcdDelay(uint32_t delay) {
//	taskENTER_CRITICAL();
	TIM2->CNT = 0;
	while(TIM2->CNT < delay);
//	taskEXIT_CRITICAL();
//	HAL_Delay(1);
//	for(uint16_t i=delay*8192;i>0;i--);
//	Delay_100us(delay);
}

void lcdInit() {
	HAL_Delay(10);
	lcdSet4bitMode();
//	lcdSetState(LCD_ENABLE, CURSOR_DISABLE, NO_BLINK);
//	lcdClear();
//	lcdSend(0x06, 0);
}

void lcdSetUserChar(uint8_t char_num, uint8_t * char_data) {
	uint8_t i;
	lcdSend(((1<<6) | (char_num * 8) ), COMMAND);
	for (i=0;i<=7;i++) {
		lcdSend(char_data[i], DATA);
	}
	lcdSend((1<<7), COMMAND);
}

void lcdSetXY(uint8_t x, uint8_t y)  {
	if (y==0) {
		lcdSend( ((1<<7) | (x)), COMMAND);
	} else {
		lcdSend( ((3<<6) | (x)), COMMAND);
	}
}

void lcdOut(char * txt) {
	while(*txt) {
		lcdSend(*txt, DATA);
		txt++;
	}
}

void lcdClear(void) {
	lcdSend(0x01, COMMAND);
}

void lcdSetState(uint8_t state, uint8_t cur_state, uint8_t cur_mode)  {
	if (state==LCD_DISABLE)  {
		lcdSend(0x08, COMMAND);
	} else {
		if (cur_state==CURSOR_DISABLE) {
			if (cur_mode==NO_BLINK)  {
				lcdSend(0x0C, COMMAND);
			} else {
				lcdSend(0x0D, COMMAND);
			}
		} else  {
			if (cur_mode==NO_BLINK)  {
				lcdSend(0x0E, COMMAND);
			} else {
				lcdSend(0x0F, COMMAND);
			}
		}
	}
}

void lcdStrobe(void)
{
	taskENTER_CRITICAL();
	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
	lcdDelay(30); //400
	LCD_EN_GPIO_Port->BRR |= LCD_EN_Pin;
	lcdDelay(10); //100
	taskEXIT_CRITICAL();
}

//void lcdSet4bitMode(void)
//{
//	lcdPinsLow();
//	HAL_Delay(50);
//
//	//0b0010 x3
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//
//	lcdStrobe();
//	//0x11xx
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//	lcdDelay(45);
//
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//	//0x1100
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//	lcdDelay(45);
//
//	//clear
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BSRR |= LCD_D4_Pin;
//	lcdStrobe();
//	HAL_Delay(2);
//
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//	LCD_EN_GPIO_Port->BSRR |= LCD_EN_Pin;
//	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
//	LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
//	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
//	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
//	lcdStrobe();
//}

void lcdSet4bitMode(void)
{
	lcdPinsLow();
	//0b0011 x3
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BSRR |= LCD_D4_Pin;
	lcdStrobe();
	HAL_Delay(45);
	lcdStrobe();
	HAL_Delay(5);
	lcdStrobe();
	HAL_Delay(2);

	//0b0010
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0010 1000
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0000 1000
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0000 0001 - clean
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BSRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0000 0110
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0000 1100
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b1000 0000
	LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();

	//0b0000 0010
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
	LCD_D7_GPIO_Port->BRR |= LCD_D7_Pin;
	LCD_D6_GPIO_Port->BRR |= LCD_D6_Pin;
	LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	LCD_D4_GPIO_Port->BRR |= LCD_D4_Pin;
	lcdStrobe();
}

void lcdSend(uint8_t byte, uint8_t dc)  {
	lcdPinsLow();
	if (dc) { //send data, RS -> 1
		LCD_RS_GPIO_Port->BSRR |= LCD_RS_Pin;
	}

	if (byte & 0x10) {
		LCD_D4_GPIO_Port->BSRR |= LCD_D4_Pin;
	}
	if (byte & 0x20) {
		LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	}
	if (byte & 0x40) {
		LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
	}
	if (byte & 0x80) {
		LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	}
	lcdStrobe();

	lcdPinsLow();
	if (dc) { //send data, RS -> 1
		LCD_RS_GPIO_Port->BSRR |= LCD_RS_Pin;
	}
	if (byte & 0x01) {
		LCD_D4_GPIO_Port->BSRR |= LCD_D4_Pin;
	}
	if (byte & 0x02) {
		LCD_D5_GPIO_Port->BSRR |= LCD_D5_Pin;
	}
	if (byte & 0x04) {
		LCD_D6_GPIO_Port->BSRR |= LCD_D6_Pin;
	}
	if (byte & 0x08) {
		LCD_D7_GPIO_Port->BSRR |= LCD_D7_Pin;
	}
	lcdStrobe();
}
