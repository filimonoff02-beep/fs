#include "fs_string.h"

/**
 * @brief Форматирует строку согласно заданному формату.
 *
 * @param[out] str Выходная строка.
 * @param[in] format Форматная строка.
 * @param[in] ... Аргументы для форматирования.
 * @return Количество записанных символов.
 */
int fs_sprintf(char *str, const char *format, ...) {
  flags flag_list = {0};
  va_list va;
  va_start(va, format);

  char *str_beginning = str;
  while (*format) {
    if (*format != '%') {
      *str++ = *format++;
    } else {
      format++;
      fs_memset(&flag_list, 0, sizeof(flags));
      format = fs_ParseFlags(format, &flag_list);
      format = fs_ParseWidth(format, &flag_list, va);
      format = fs_ParsePrecision(format, &flag_list, va);
      format = fs_ParseLenght(format, &flag_list);

      flag_list.specifier = *format;
      format++;

      char buff[BUFF_SIZE] = {'\0'};

      fs_ProcessValue(flag_list, buff, va);
      int i = 0;
      while (buff[i]) {
        *str = buff[i];
        i++;
        str++;
      }

      if (flag_list.specifier == 'n') {
        int *return_ar = va_arg(va, int *);
        *return_ar = str - str_beginning;
      }
    }
  }
  *str = '\0';
  va_end(va);
  if (fs_strcmp(str_beginning, "0x0") == 0) {
#if defined __linux__
    fs_strcpy(str_beginning, "(nil)");
    str = str_beginning + 5;
#endif
  }
  return str - str_beginning;
}

/**
 * @brief Парсит флаги формата.
 *
 * @param[in] format Форматная строка.
 * @param[out] flag_list Структура флагов.
 * @return Указатель на следующий символ после флагов.
 */
const char *fs_ParseFlags(const char *format, flags *flag_list) {
  while (*format == '-' || *format == '+' || *format == ' ' || *format == '0' ||
         *format == '#') {
    switch (*format) {
      case '0':
        flag_list->zero = true;
        break;
      case '-':
        flag_list->minus = true;
        break;
      case '+':
        flag_list->plus = true;
        break;
      case ' ':
        flag_list->space = true;
        break;
      case '#':
        flag_list->hash = true;
        break;
    }
    format++;
  }
  return format;
}

/**
 * @brief Парсит ширину формата.
 *
 * @param[in] format Форматная строка.
 * @param[out] flag_list Структура флагов.
 * @param[in] va Список аргументов.
 * @return Указатель на следующий символ после ширины.
 */
const char *fs_ParseWidth(const char *format, flags *flag_list, va_list va) {
  if (*format == '*') {
    format++;
    flag_list->width = va_arg(va, int);
  } else if (fs_isdigit(*format)) {
    char tmp[BUFF_SIZE] = {'\0'};
    int i = 0;
    while (fs_isdigit(*format)) {
      tmp[i] = *format;
      i++;
      format++;
    }
    flag_list->width = fs_atoi(tmp);
  }
  return format;
}

/**
 * @brief Парсит точность формата.
 *
 * @param[in] format Форматная строка.
 * @param[out] flag_list Структура флагов.
 * @param[in] va Список аргументов.
 * @return Указатель на следующий символ после точности.
 */
const char *fs_ParsePrecision(const char *format, flags *flag_list,
                               va_list va) {
  if (*format == '.') {
    flag_list->set_precision = true;
    format++;
  }

  if (*format == '*') {
    format++;
    flag_list->precision = va_arg(va, int);
  }

  if (fs_isdigit(*format)) {
    char tmp[BUFF_SIZE] = {'\0'};
    int i = 0;
    while (fs_isdigit(*format)) {
      tmp[i] = *format;
      i++;
      format++;
    }
    flag_list->precision = fs_atoi(tmp);
  }
  return format;
}

/**
 * @brief Парсит длину формата.
 *
 * @param[in] format Форматная строка.
 * @param[out] flag_list Структура флагов.
 * @return Указатель на следующий символ после длины.
 */
const char *fs_ParseLenght(const char *format, flags *flag_list) {
  switch (*format) {
    case 'h':
      flag_list->length = 'h';
      format++;
      break;
    case 'l':
      flag_list->length = 'l';
      format++;
      break;
    case 'L':
      flag_list->length = 'L';
      format++;
      break;
  }
  return format;
}

/**
 * @brief Обрабатывает значение согласно флагам и спецификатору.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_ProcessValue(flags flag_list, char *buff, va_list va) {
  if (flag_list.specifier == 'd' || flag_list.specifier == 'i')
    fs_IntParser(flag_list, buff, va);
  else if (flag_list.specifier == 'u')
    fs_UnsignParser(flag_list, buff, va);
  else if (flag_list.specifier == 'o')
    fs_OctalParser(flag_list, buff, va);
  else if (flag_list.specifier == 'x' || flag_list.specifier == 'X')
    fs_HexParser(flag_list, buff, va);
  else if (flag_list.specifier == '%')
    buff[0] = '%';
  else if (flag_list.specifier == 'c')
    fs_CharParser(flag_list, buff, va);
  else if (flag_list.specifier == 's')
    fs_StringParser(flag_list, buff, va);
  else if (flag_list.specifier == 'p')
    fs_PointerParser(flag_list, buff, va);
  else if (flag_list.specifier == 'f')
    fs_FloatParser(flag_list, buff, va);
  else if (flag_list.specifier == 'e' || flag_list.specifier == 'E')
    fs_MantissParser(flag_list, buff, va);
  else if (flag_list.specifier == 'g' || flag_list.specifier == 'G')
    fs_FloatgGParser(flag_list, buff, va);
  if (flag_list.specifier == 'G' || flag_list.specifier == 'E' ||
      flag_list.specifier == 'X')
    fs_to_upper_string(buff);
}

/**
 * @brief Преобразует целое число в строку.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_IntParser(flags flag_list, char *buff, va_list va) {
  int64_t value = va_arg(va, int64_t);
  switch (flag_list.length) {
    case 0:
      value = (int32_t)value;
      break;
    case 'h':
      value = (int16_t)value;
      break;
  }
  fs_IntNumberToString(value, buff, 10);
  fs_ApplyPrecision(buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Преобразует целое число в строку в заданной системе счисления.
 *
 * @param[in] value Целое число для преобразования.
 * @param[out] return_ar Буфер для записи значения.
 * @param[in] base Основание системы счисления.
 */
void fs_IntNumberToString(int64_t value, char *return_ar, int base) {
  char tmp[BUFF_SIZE] = {'\0'};
  int index = BUFF_SIZE - 2;
  bool negative = value < 0 ? 1 : 0;
  value = negative ? -value : value;

  if (value == 0) tmp[index] = '0';

  while (value > 0) {
    index--;
    tmp[index] = "0123456789abcdef"[value % base];
    value /= base;
  }

  int i = 0;
  while (tmp[index]) {
    if (negative && i == 0) return_ar[i++] = '-';
    return_ar[i] = tmp[index];
    index++;
    i++;
  }
}

/**
 * @brief Применяет точность к строке.
 *
 * Если точность больше длины строки, добавляет ведущие нули.
 * Если точность равна 0 и спецификатор целочисленный, удаляет ведущий ноль.
 *
 * @param[in,out] buff Строка для обработки.
 * @param[in] flag_list Структура флагов.
 */
void fs_ApplyPrecision(char *buff, flags flag_list) {
  char tmp[BUFF_SIZE] = {'\0'};
  int sign = 0;
  int length = fs_strlen(buff);

  if (buff[0] == '-') {
    tmp[0] = '-';

    length--;
    sign = 1;
  }

  if (flag_list.precision > length) {
    int index = sign;
    while (index < flag_list.precision - length + sign) {
      tmp[index] = '0';
      index++;
    }
    int i = sign;
    while (buff[i]) {
      tmp[index] = buff[i];
      i++;
      index++;
    }
    fs_strcpy(buff, tmp);
  }

  if (flag_list.set_precision && flag_list.precision == 0 &&
      fs_IntSpecCheck(flag_list.specifier) && buff[0] == '0')
    buff[0] = '\0';
}

/**
 * @brief Проверяет, является ли спецификатор целочисленным.
 *
 * @param[in] c Спецификатор для проверки.
 * @return 1, если спецификатор целочисленный; 0 в противном случае.
 */
bool fs_IntSpecCheck(char c) {
  char specifs[] = {'d', 'i', 'o', 'u', 'x', 'X'};
  bool result = false;
  fs_size_t i = 0;
  while (i < sizeof(specifs) && !result) {
    if (specifs[i] == c) {
      result = true;
    }
    i++;
  }
  return result;
}

/**
 * @brief Применяет флаги к строке.
 *
 * Добавляет знак плюс или пробел, выравнивает строку по ширине.
 *
 * @param[in,out] buff Строка для обработки.
 * @param[in] flag_list Структура флагов.
 */
void fs_ApplyFlags(char *buff, flags flag_list) {
  char tmp[BUFF_SIZE + 1] = {'\0'};
  if (flag_list.plus && flag_list.specifier != 'u') {
    tmp[0] = buff[0] == '-' ? buff[0] : '+';
    fs_strcpy(tmp + 1, buff[0] == '-' ? buff + 1 : buff);
    fs_strcpy(buff, tmp);
  } else if (flag_list.space && buff[0] != '-' && flag_list.specifier != 'u') {
    tmp[0] = ' ';
    fs_strcpy(tmp + 1, buff);
    fs_strcpy(buff, tmp);
  }

  if (flag_list.width > (int)fs_strlen(buff)) {
    int index = flag_list.width - fs_strlen(buff);
    if (!flag_list.minus) {
      fs_memset(tmp, flag_list.zero ? '0' : ' ', index);
      fs_strcpy(tmp + index, buff);
    } else {
      fs_strcpy(tmp, buff);
      fs_memset(tmp + fs_strlen(tmp), ' ', index);
    }
    fs_strcpy(buff, tmp);
  }
}

/**
 * @brief Преобразует беззнаковое целое число в строку.
 *
 * @param[in] value Беззнаковое целое число для преобразования.
 * @param[out] return_ar Буфер для записи значения.
 * @param[in] base Основание системы счисления.
 */
void fs_UnsignNumberToString(uint64_t value, char *return_ar, int base) {
  char buff[BUFF_SIZE + 1] = {'\0'};
  int index = BUFF_SIZE - 1;

  if (value == 0) {
    buff[index] = '0';
    index--;
  }

  while (value && index) {
    buff[index] = "0123456789abcdef"[value % base];
    index--;
    value /= base;
  }

  int i = 0;
  while (buff[index + 1]) {
    return_ar[i] = buff[index + 1];
    index++;
    i++;
  }
}

/**
 * @brief Обрабатывает беззнаковое целое число.
 *
 * Преобразует значение в строку и применяет точность и флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_UnsignParser(flags flag_list, char *buff, va_list va) {
  uint64_t value = va_arg(va, uint64_t);
  switch (flag_list.length) {
    case 'h':
      value = (uint16_t)value;
      break;
    case 'l':
      value = (uint64_t)value;
      break;
    case 0:
      value = (uint32_t)value;
      break;
  }
  fs_UnsignNumberToString(value, buff, 10);
  fs_ApplyPrecision(buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Обрабатывает восьмеричное число.
 *
 * Преобразует значение в строку, добавляет префикс '0' и применяет точность и
 * флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_OctalParser(flags flag_list, char *buff, va_list va) {
  buff[0] = '0';
  fs_IntNumberToString(va_arg(va, int64_t), buff + flag_list.hash, 8);
  fs_ApplyPrecision(buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Проверяет, состоит ли строка только из нулей.
 *
 * @param[in] buff Строка для проверки.
 * @return 1, если строка состоит только из нулей; 0 в противном случае.
 */
bool fs_CheckAllZeroes(const char *buff) {
  bool result = true;
  int i = 0;
  while (buff[i] && result) {
    if (buff[i] != '0') result = false;
    i++;
  }
  return result;
}

/**
 * @brief Обрабатывает шестнадцатеричное число.
 *
 * Преобразует значение в строку, добавляет префикс '0x' при необходимости и
 * применяет точность и флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_HexParser(flags flag_list, char *buff, va_list va) {
  uint64_t value = va_arg(va, uint64_t);
  switch (flag_list.length) {
    case 0:
      value = (uint32_t)value;
      break;
    case 'h':
      value = (uint16_t)value;
      break;
    case 'l':
      value = (uint64_t)value;
      break;
  }
  fs_UnsignNumberToString(value, buff, 16);
  fs_ApplyPrecision(buff, flag_list);
  if (flag_list.hash) fs_0xPrefAdd(buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Добавляет префикс '0x' к шестнадцатеричному числу.
 *
 * @param[in,out] buff Строка для обработки.
 * @param[in] flag_list Структура флагов.
 */
void fs_0xPrefAdd(char *buff, flags flag_list) {
  if (!fs_CheckAllZeroes(buff) || flag_list.specifier == 'p') {
    fs_memmove(buff + 2, buff, fs_strlen(buff));
    buff[0] = '0';
    buff[1] = 'x';
  }
}

/**
 * @brief Обрабатывает символ.
 *
 * Преобразует символ в строку и применяет флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_CharParser(flags flag_list, char *buff, va_list va) {
  if (flag_list.length == 'l') {
    wchar_t w_c = va_arg(va, wchar_t);
    fs_FormatWchar(flag_list, buff, w_c);
  } else {
    char c;
    c = va_arg(va, int);
    fs_FormatChar(flag_list, buff, c);
  }
}

/**
 * @brief Форматирует широкий символ.
 *
 * Преобразует широкий символ в строку и выравнивает по ширине.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] w_c Широкий символ для форматирования.
 */
void fs_FormatWchar(flags flag_list, char *buff, wchar_t w_c) {
  const wchar_t w_str[2] = {w_c, L'\0'};
  char tmp[BUFF_SIZE] = {'\0'};
  wcstombs(tmp, w_str, BUFF_SIZE);
  if (!flag_list.minus && flag_list.width) {
    for (fs_size_t i = 0; i < flag_list.width - fs_strlen(tmp); i++)
      buff[i] = ' ';
    fs_strcat(buff, tmp);
  } else if (flag_list.width) {
    fs_strcpy(buff, tmp);
    for (int i = fs_strlen(buff); i < flag_list.width; i++) buff[i] = ' ';
  } else
    fs_strcpy(buff, tmp);
}

/**
 * @brief Форматирует обычный символ.
 *
 * Записывает символ в буфер и выравнивает по ширине.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] c Символ для форматирования.
 */
void fs_FormatChar(flags flag_list, char *buff, char c) {
  if (!flag_list.minus && flag_list.width) {
    int i = 0;
    while (i < flag_list.width) {
      buff[i] = ' ';
      if (i == flag_list.width - 1) buff[i] = c;
      i++;
    }
  } else if (flag_list.width) {
    buff[0] = c;
    int i = 1;
    while (i < flag_list.width) {
      buff[i] = ' ';
      i++;
    }
  } else
    buff[0] = c;
}

/**
 * @brief Обрабатывает строку.
 *
 * Преобразует строку в буфер и применяет флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_StringParser(flags flag_list, char *buff, va_list va) {
  if (flag_list.length == 'l') {
    const wchar_t *wstr = va_arg(va, wchar_t *);
    fs_FormatWideString(flag_list, buff, wstr);
  } else {
    const char *str = va_arg(va, char *);
    fs_FormatString(flag_list, buff, str);
  }
}

/**
 * @brief Форматирует обычную строку.
 *
 * Обрезает строку по точности и выравнивает по ширине.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] str Строка для форматирования.
 */
void fs_FormatString(flags flag_list, char *buff, const char *str) {
  char tmp[BUFF_SIZE] = {'\0'};
  fs_strcpy(tmp, str);
  if (flag_list.set_precision) tmp[flag_list.precision] = '\0';
  int length = fs_strlen(tmp);
  int shift = flag_list.width - length;
  if (flag_list.minus && shift > 0) {
    fs_strcpy(buff, tmp);
    fs_memset(buff + length, ' ', shift);
  } else if (shift > 0) {
    fs_memset(buff, ' ', shift);
    fs_strcpy(buff + shift, tmp);
  } else
    fs_strcpy(buff, tmp);
}

/**
 * @brief Форматирует широкую строку.
 *
 * Преобразует широкую строку в обычную, обрезает по точности и выравнивает по
 * ширине.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] wstr Широкая строка для форматирования.
 */
void fs_FormatWideString(flags flag_list, char *buff, const wchar_t *wstr) {
  char tmp[BUFF_SIZE] = {'\0'};
  char str[BUFF_SIZE] = {'\0'};
  wcstombs(str, wstr, BUFF_SIZE);
  fs_strcpy(tmp, str);
  if (flag_list.set_precision) tmp[flag_list.precision] = '\0';
  int len = fs_strlen(tmp);
  int shift = flag_list.width - len;
  if (flag_list.minus && shift > 0) {
    fs_strcpy(buff, tmp);
    fs_memset(buff + len, ' ', shift);
  } else if (shift > 0) {
    fs_memset(buff, ' ', shift);
    fs_strcpy(buff + shift, tmp);
  } else
    fs_strcpy(buff, tmp);
}

/**
 * @brief Обрабатывает указатель.
 *
 * Преобразует указатель в шестнадцатеричное число и добавляет префикс '0x'.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_PointerParser(flags flag_list, char *buff, va_list va) {
  fs_UnsignNumberToString(va_arg(va, uint64_t), buff, 16);
  fs_ApplyPrecision(buff, flag_list);
  fs_0xPrefAdd(buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Обрабатывает число с плавающей точкой.
 *
 * Преобразует число в строку и применяет флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_FloatParser(flags flag_list, char *buff, va_list va) {
  long double value = 0;
  if (flag_list.length == 'L')
    value = va_arg(va, long double);
  else
    value = va_arg(va, double);
  if (!flag_list.set_precision) flag_list.precision = 6;
  fs_DoubleToStringConverter(value, buff, flag_list);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Преобразует число с плавающей точкой в строку.
 *
 * @param[in] value Число для преобразования.
 * @param[out] return_ar Буфер для записи значения.
 * @param[in] flag_list Структура флагов.
 */
void fs_DoubleToStringConverter(long double value, char *return_ar,
                                 flags flag_list) {
  char buff[BUFF_SIZE] = {'\0'};
  int index = BUFF_SIZE - 2;
  bool negative = value < 0 ? 1 : 0;
  value = negative ? value * -1 : value;
  long double whole = 0, fraction = modfl(value, &whole);
  if (flag_list.precision == 0) {
    whole = round(value);
    fraction = 0;
  }
  char fractions[BUFF_SIZE] = {'\0'};
  for (int i = 0; i < flag_list.precision; i++) {
    fraction = fraction * 10;
    fractions[i] = (int)fraction + '0';
  }
  long long right = roundl(fraction), left = whole;
  if (!right) {
    int i = 0;
    while (i < flag_list.precision) {
      buff[index] = '0';
      index--;
      i++;
    }
  } else {
    int i = fs_strlen(fractions);
    while (right || i > 0) {
      buff[index] = (int)(right % 10 + 0.05) + '0';
      right /= 10;
      index--;
      i--;
    }
  }
  if ((flag_list.set_precision && flag_list.precision != 0) || (int)fraction ||
      (!flag_list.set_precision && value == 0) || fs_strlen(fractions))
    buff[index--] = '.';
  if (!left) {
    buff[index] = '0';
    index--;
  } else
    while (left) {
      buff[index] = (int)(left % 10) + '0';
      left /= 10;
      index--;
    }
  int i = 0;
  while (buff[index + 1]) {
    if (negative && i == 0) {
      return_ar[i] = '-';
      i++;
    }
    return_ar[i] = buff[index + 1];
    index++;
    i++;
  }
}

/**
 * @brief Обрабатывает число в экспоненциальной форме.
 *
 * Преобразует число в строку в экспоненциальной форме и применяет флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_MantissParser(flags flag_list, char *buff, va_list va) {
  long double value = 0;
  if (flag_list.length == 'L')
    value = va_arg(va, long double);
  else
    value = va_arg(va, double);
  int power = 0;
  char sign = (int)value == 0 ? '-' : '+';
  if ((int)value - value)
    while ((int)value == 0) {
      power++;
      value *= 10;
    }
  else
    sign = '+';
  while ((int)value / 10 != 0) {
    power++;
    value /= 10;
  }
  if (!flag_list.set_precision) flag_list.precision = 6;
  fs_DoubleToStringConverter(value, buff, flag_list);
  fs_AddMantiss(buff, power, sign);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Добавляет экспоненциальную часть к строке.
 *
 * @param[in,out] str Строка для обработки.
 * @param[in] power Показатель степени.
 * @param[in] sign Знак показателя степени.
 */
void fs_AddMantiss(char *str, int power, char sign) {
  int length = fs_strlen(str);
  str[length] = 'e';
  str[length + 1] = sign;
  str[length + 3] = power % 10 + '0';
  power /= 10;
  str[length + 2] = power % 10 + '0';
  str[length + 4] = '\0';
}

/**
 * @brief Обрабатывает число в общей форме.
 *
 * Преобразует число в строку в общей или экспоненциальной форме и применяет
 * флаги.
 *
 * @param[in] flag_list Структура флагов.
 * @param[out] buff Буфер для записи значения.
 * @param[in] va Список аргументов.
 */
void fs_FloatgGParser(flags flag_list, char *buff, va_list va) {
  long double value = 0;
  if (flag_list.length == 'L')
    value = va_arg(va, long double);
  else
    value = va_arg(va, double);
  if (!flag_list.set_precision) flag_list.precision = 6;
  if (flag_list.precision == 0) flag_list.precision = 1;
  int mem_precision = flag_list.precision;
  long double m_val = value;
  int power = 0;
  if ((int)value - value)
    while ((int)m_val == 0) {
      power++;
      m_val *= 10;
    }
  if (power > 4) {
    flag_list.precision = 0;
    fs_DoubleToStringConverter(m_val, buff, flag_list);
  } else {
    flag_list.precision = 10;
    fs_DoubleToStringConverter(value, buff, flag_list);
  }
  fs_ApplyGgPrecision(buff, mem_precision);
  if (power > 4) fs_AddMantiss(buff, power, '-');
  fs_LastZeroesRemover(buff);
  fs_ApplyFlags(buff, flag_list);
}

/**
 * @brief Удаляет последние нули после запятой.
 *
 * @param[in,out] buff Строка для обработки.
 */
void fs_LastZeroesRemover(char *buff) {
  int length = fs_strlen(buff);
  char *dot = fs_strchr(buff, '.');
  if (dot) {
    int flag = 0;
    int i = length - 1;
    while (buff[i] != '.' && !flag) {
      if (buff[i] == '0')
        buff[i] = '\0';
      else
        flag = 1;
      i--;
    }
    if (dot[1] == '\0') dot[0] = '\0';
  }
}

/**
 * @brief Применяет точность для общей формы.
 *
 * Обрезает строку до заданной точности, учитывая значимые цифры.
 *
 * @param[in,out] buff Строка для обработки.
 * @param[in] precision Желаемая точность.
 */
void fs_ApplyGgPrecision(char *buff, int precision) {
  int sig_digs = 0;
  int flag = 0;
  fs_size_t length = fs_strlen(buff);
  int not_zero_found = 0;
  fs_size_t i = 0;
  while (i < fs_strlen(buff) && !flag) {
    if (!((buff[i] == '0' && !not_zero_found) || buff[i] == '.')) {
      not_zero_found = 1;
      if (fs_isdigit(buff[i])) sig_digs++;
      if (sig_digs == precision && i + 1 < length) {
        int next = buff[i + 1] == '.' ? 2 : 1;
        buff[i] = buff[i + next] - '0' > 5 ? (char)(buff[i] + 1) : buff[i];
        buff[i + 1] = '\0';
        flag = 1;
      }
    }
    i++;
  }
}
