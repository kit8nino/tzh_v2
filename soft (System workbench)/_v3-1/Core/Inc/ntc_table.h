/*
 * ntc_table.h
 *
 *  Created on: 17 янв. 2022 г.
 *      Author: 4710707
 */

#ifndef INC_NTC_TABLE_H_
#define INC_NTC_TABLE_H_

//#include "stm32f1xx_hal.h"
// Значение температуры, возвращаемое если сумма результатов АЦП больше первого значения таблицы
#define TEMPERATURE_UNDER -300
// Значение температуры, возвращаемое если сумма результатов АЦП меньше последнего значения таблицы
#define TEMPERATURE_OVER 600
// Значение температуры соответствующее первому значению таблицы
#define TEMPERATURE_TABLE_START -300
// Шаг таблицы
#define TEMPERATURE_TABLE_STEP 5

#define pgm_read_dword(addr) (*(const unsigned long *)(addr))

// Тип каждого элемента в таблице, если сумма выходит в пределах 16 бит - uint16_t, иначе - uint32_t
typedef unsigned long temperature_table_entry_type;
// Тип индекса таблицы. Если в таблице больше 256 элементов, то uint16_t, иначе - uint8_t
typedef unsigned char temperature_table_index_type;
// Метод доступа к элементу таблицы, должна соответствовать temperature_table_entry_type
#define TEMPERATURE_TABLE_READ(i) pgm_read_dword(&termo_table[i])

short int calc_temperature(temperature_table_entry_type adcsum);


#endif /* INC_NTC_TABLE_H_ */
