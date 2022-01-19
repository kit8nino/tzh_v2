#include "ntc_table.h"
/* Таблица суммарного значения АЦП в зависимости от температуры. От большего значения к меньшему
   Для построения таблицы использованы следующие парамертры:
     R1(T1): 10кОм(25°С)
     Таблица R/T характеристик: EPCOS R/T:7003; B25/100:3625K
     Схема включения: A
     Ra: 10кОм
     Напряжения U0/Uref: 3.3В/3.3В
*/
const unsigned long termo_table[] = {
		242208, 241705, 241194, 240673, 240142, 239602, 239052, 238492,
		    237923, 237343, 236754, 236150, 235535, 234911, 234276, 233630,
		    232974, 232308, 231631, 230944, 230246, 229532, 228808, 228072,
		    227326, 226569, 225802, 225024, 224234, 223435, 222624, 221797,
		    220959, 220111, 219252, 218382, 217501, 216610, 215709, 214797,
		    213874, 212935, 211986, 211027, 210058, 209078, 208089, 207090,
		    206081, 205062, 204034, 202991, 201938, 200876, 199805, 198726,
		    197638, 196541, 195436, 194323, 193202, 192067, 190924, 189774,
		    188617, 187452, 186281, 185104, 183920, 182730, 181534, 180326,
		    179112, 177894, 176670, 175441, 174209, 172972, 171731, 170486,
		    169238, 167980, 166719, 165455, 164189, 162921, 161650, 160379,
		    159105, 157831, 156556, 155274, 153992, 152709, 151427, 150145,
		    148864, 147584, 146305, 145028, 143752, 142471, 141193, 139917,
		    138644, 137373, 136106, 134842, 133581, 132325, 131072, 129818,
		    128568, 127323, 126083, 124848, 123618, 122393, 121174, 119961,
		    118753, 117547, 116346, 115152, 113965, 112785, 111611, 110444,
		    109284, 108132, 106987, 105844, 104710, 103583, 102463, 101352,
		    100249, 99154, 98067, 96988, 95918, 94851, 93794, 92745,
		    91704, 90673, 89650, 88635, 87630, 86633, 85646, 84663,
		    83690, 82725, 81770, 80823, 79886, 78957, 78038, 77128,
		    76226, 75330, 74444, 73566, 72697, 71837, 70986, 70145,
		    69312, 68488, 67672, 66863, 66062, 65271, 64488, 63713,
		    62948, 62191, 61442, 60702, 59971
		};

// Функция вычисляет значение температуры в десятых долях градусов Цельсия
// в зависимости от суммарного значения АЦП.
short int calc_temperature(temperature_table_entry_type adcsum) {
  temperature_table_index_type l = 0;
  temperature_table_index_type r = (sizeof(termo_table) / sizeof(termo_table[0])) - 1;
  temperature_table_entry_type thigh = TEMPERATURE_TABLE_READ(r);

  // Проверка выхода за пределы и граничных значений
  if (adcsum <= thigh) {
    #ifdef TEMPERATURE_UNDER
      if (adcsum < thigh)
        return TEMPERATURE_UNDER;
    #endif
    return TEMPERATURE_TABLE_STEP * r + TEMPERATURE_TABLE_START;
  }
  temperature_table_entry_type tlow = TEMPERATURE_TABLE_READ(0);
  if (adcsum >= tlow) {
    #ifdef TEMPERATURE_OVER
      if (adcsum > tlow)
        return TEMPERATURE_OVER;
    #endif
    return TEMPERATURE_TABLE_START;
  }

  // Двоичный поиск по таблице
  while ((r - l) > 1) {
    temperature_table_index_type m = (l + r) >> 1;
    temperature_table_entry_type mid = TEMPERATURE_TABLE_READ(m);
    if (adcsum > mid) {
      r = m;
    } else {
      l = m;
    }
  }
  temperature_table_entry_type vl = TEMPERATURE_TABLE_READ(l);
  if (adcsum >= vl) {
    return l * TEMPERATURE_TABLE_STEP + TEMPERATURE_TABLE_START;
  }
  temperature_table_entry_type vr = TEMPERATURE_TABLE_READ(r);
  temperature_table_entry_type vd = vl - vr;
  short int res = TEMPERATURE_TABLE_START + r * TEMPERATURE_TABLE_STEP;
  if (vd) {
    // Линейная интерполяция
    res -= ((TEMPERATURE_TABLE_STEP * (long)(adcsum - vr) + (vd >> 1)) / vd);
  }
  return res;
}
