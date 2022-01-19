#ifndef __LCDLIB_H //LCDLIB
#define __LCDLIB_H

#include "stm32f1xx.h"
#include "main.h"
#include "cmsis_os.h"
#include "task.h"

#define		COMMAND  0
#define		DATA  !COMMAND
#define		LCD_DISABLE  0
#define		LCD_ENABLE  !LCD_DISABLE
#define		CURSOR_DISABLE  0
#define		CURSOR_ENABLE  !CURSOR_DISABLE
#define		NO_BLINK  0
#define		BLINK  !NO_BLINK


#define LCD_DELAY 100

const uint8_t rus_B[8];
const uint8_t rus_G[8];
const uint8_t rus_D[8];
const uint8_t rus_ZH[8];
const uint8_t rus_Z[8];
const uint8_t rus_I[8];
const uint8_t rus_II[8];
const uint8_t rus_L[8];
const uint8_t rus_P[8];
const uint8_t rus_U[8];
const uint8_t rus_F[8];
const uint8_t rus_TS[8];
const uint8_t rus_CH[8];
const uint8_t rus_SH[8];
const uint8_t rus_SCH[8];
const uint8_t rus_tverd[8];
const uint8_t rus_Y[8];
const uint8_t rus_myagk[8];
const uint8_t rus_EE[8];
const uint8_t rus_YU[8];
const uint8_t rus_YA[8];
const uint8_t rus_b[8];
const uint8_t rus_v[8];
const uint8_t rus_g[8];
const uint8_t rus_d[8];
const uint8_t rus_zh[8];
const uint8_t rus_z[8];
const uint8_t rus_i[8];
const uint8_t rus_ii[8];
const uint8_t rus_k[8];
const uint8_t rus_l[8];
const uint8_t rus_m[8];
const uint8_t rus_n[8];
const uint8_t rus_p[8];
const uint8_t rus_t[8];
const uint8_t rus_f[8];
const uint8_t rus_ts[8];
const uint8_t rus_ch[8];
const uint8_t rus_sh[8];
const uint8_t rus_sch[8];
const uint8_t rus_tverd_mal[8];
const uint8_t rus_y[8];
const uint8_t rus_myagk_mal[8];
const uint8_t rus_ee[8];
const uint8_t rus_yu[8];
const uint8_t rus_ya[8];

void lcdPinsLow();
void lcdInit();
void lcdSend(uint8_t byte, uint8_t dc);
void lcdStrobe(void);
void lcdSet4bitMode(void);
void lcdSetState(uint8_t state, uint8_t cur_state, uint8_t cur_mode);
void lcdClear(void);
void lcdOut(char * txt);
void lcdSetXY(uint8_t x, uint8_t y);
void lcdSetUserChar(uint8_t char_num, uint8_t * char_data);
void lcdDelay(uint32_t);

#endif // LCDLIB
