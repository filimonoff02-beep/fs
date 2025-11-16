#include "fs_string.h"

/**
 * @brief Читает данные из строки согласно формату.
 *
 * @param[in] str Входная строка для чтения.
 * @param[in] fstr Форматная строка.
 * @param[in] ... Аргументы для чтения.
 * @return Количество успешно прочитанных аргументов или код ошибки.
 */
int fs_sscanf(const char *str, const char *fstr, ...) {
  int eof_fl = fs_CheckStringEOF(str);
  int result = 0;
  if (!eof_fl) {
    va_list va;
    va_start(va, fstr);
    int tokens_num = 0;
    char *formstr = (char *)fstr;
    int length = (int)fs_strlen(formstr);
    char *src = (char *)str;
    token tokens[BUFF_SIZE];
    while (*formstr && formstr < fstr + length && tokens_num < BUFF_SIZE) {
      tokens[tokens_num] = fs_ParseTokensFSTR(&formstr, &va);
      tokens_num++;
    }
    fs_WriteTokensToMem(&src, tokens, tokens_num, &result);
    va_end(va);
  }
  return eof_fl ? eof_fl : result;
}

/**
 * @brief Проверяет, является ли символ пробельным.
 *
 * @param[in] c Символ для проверки.
 * @return 1, если символ является пробельным; 0 в противном случае.
 */
int fs_isspace(char c) { return (c == ' ' || c == '\n' || c == '\t'); }

/**
 * @brief Проверяет, является ли символ буквой.
 *
 * @param[in] c Символ для проверки.
 * @return 1, если символ является буквой; 0 в противном случае.
 */
int fs_isalpha(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

/**
 * @brief Проверяет, достигнут ли конец строки.
 *
 * Возвращает 0, если строка не пуста и содержит непробельные символы; -1 в
 * противном случае.
 *
 * @param[in] src Входная строка для проверки.
 * @return Код состояния строки.
 */
int fs_CheckStringEOF(const char *src) {
  int result = -1;
  int flag = 0;
  int i = 0;
  while (src[i] && !flag) {
    if (!fs_isspace(src[i]) && src[i] != '\0') {
      result = 0;
      flag = 1;
    }
    i++;
  }
  return result;
}

/**
 * @brief Парсит токены из форматной строки.
 *
 * @param[in,out] fstr Указатель на форматную строку.
 * @param[in] va Список аргументов.
 * @return Структура токена.
 */
token fs_ParseTokensFSTR(char **fstr, va_list *va) {
  token tokens_ar = {.addr = fs_NULL,
                     .lenght_t = NONE_LENGHT,
                     .spec = 0,
                     .width = NONE_WIDTH,
                     .width_n = 0};
  if (fs_isspace(**fstr)) {
    tokens_ar.spec = 'z';
    fs_SkipSpaces(fstr);
  }
  if (**fstr == '%' && !tokens_ar.spec) {
    (*fstr)++;
    if (**fstr == '%') {
      fs_memset(tokens_ar.buff, '\0', BUFF_SIZE - 1);
      tokens_ar.buff[0] = '%';
      (*fstr)++;
      tokens_ar.spec = 'b';
    } else {
      fs_ParseWidthFSTR(fstr, &tokens_ar);
      fs_ParseLenghtFSTR(fstr, &tokens_ar);
      fs_ParseSpecFSTR(fstr, &tokens_ar);
      if (tokens_ar.width != WIDTH_AST) tokens_ar.addr = va_arg(*va, void *);
    }
    if (tokens_ar.spec == 'p') tokens_ar.lenght_t = NONE_LENGHT;
  }
  if (fs_isalpha(**fstr) && !tokens_ar.spec) {
    fs_memset(tokens_ar.buff, '\0', BUFF_SIZE - 1);
    int i = 0;
    while (**fstr && !fs_isspace(**fstr) && **fstr != '%') {
      tokens_ar.buff[i++] = **fstr;
      (*fstr)++;
    }
    tokens_ar.spec = 'b';
  }
  return tokens_ar;
}

/**
 * @brief Пропускает символы из буфера `tokens_ar->buff` в строке `src`.
 *
 * @param[in,out] src Указатель на строку для обработки.
 * @param[out] fail Флаг ошибки.
 * @param[in] tokens_ar Структура токена.
 */
void fs_SkipChars(char **src, int *fail, const token *tokens_ar) {
  int check_len = fs_strspn(*src, tokens_ar->buff);
  int length = fs_strlen(tokens_ar->buff);
  if (length == 1 && **src == tokens_ar->buff[0]) {
    (*src) = (*src) + length;
  } else if (check_len != length)
    *fail = 1;
  else
    (*src) = (*src) + length;
}

/**
 * @brief Парсит ширину формата из форматной строки.
 *
 * @param[in,out] fstr Указатель на форматную строку.
 * @param[out] tokens_ar Структура токена.
 */
void fs_ParseWidthFSTR(char **fstr, token *tokens_ar) {
  if (**fstr == '*') {
    (*fstr)++;
    tokens_ar->width = WIDTH_AST;
  } else {
    int parse_width = fs_ParseNumberFSTR(fstr);
    if (parse_width) {
      tokens_ar->width = WIDTH_NUMBER;
      tokens_ar->width_n = parse_width;
    }
  }
}

/**
 * @brief Парсит число из форматной строки.
 *
 * @param[in,out] fstr Указатель на форматную строку.
 * @return Парсенное число.
 */
int fs_ParseNumberFSTR(char **fstr) {
  char tmp[BUFF_SIZE] = {'\0'};
  int result = 0, i = 0;
  while (**fstr >= '0' && **fstr <= '9') {
    tmp[i] = **fstr;
    (*fstr)++;
    i++;
  }
  result = fs_atoi(tmp);
  return result;
}

/**
 * @brief Парсит длину формата из форматной строки.
 *
 * @param[in,out] fstr Указатель на форматную строку.
 * @param[out] tokens_ar Структура токена.
 */
void fs_ParseLenghtFSTR(char **fstr, token *tokens_ar) {
  switch (**fstr) {
    case 'h':
      tokens_ar->lenght_t = LENGHT_SHORT;
      (*fstr)++;
      break;
    case 'l':
      tokens_ar->lenght_t = LENGHT_LONG;
      (*fstr)++;
      if (**fstr == 'l') {
        tokens_ar->lenght_t = LENGHT_LONG_LONG;
        (*fstr)++;
      }
      break;
    case 'L':
      tokens_ar->lenght_t = LENGHT_LONG_DOUBLE;
      (*fstr)++;
      break;
  }
}

/**
 * @brief Парсит спецификатор формата из форматной строки.
 *
 * @param[in,out] fstr Указатель на форматную строку.
 * @param[out] tokens_ar Структура токена.
 */
void fs_ParseSpecFSTR(char **fstr, token *tokens_ar) {
  tokens_ar->spec = (**fstr);
  (*fstr)++;
}

/**
 * @brief Записывает данные в память согласно токенам.
 *
 * Обрабатывает различные спецификаторы формата и записывает данные в
 * соответствующие области памяти.
 *
 * @param[in,out] src Указатель на строку для обработки.
 * @param[in] tokens Массив токенов.
 * @param[in] tok_len Количество токенов.
 * @param[out] result Количество успешно прочитанных аргументов.
 */
void fs_WriteTokensToMem(char **src, token *tokens, int tok_len, int *result) {
  const char *start = *src;
  int i = 0, fail = 0;
  while (i < tok_len && !fail) {
    char spec = tokens[i].spec;
    if (spec == 'c') fs_WriteCharToMem(src, result, (tokens + i), &fail);
    if (spec == 'd') fs_WriteIntToMem(src, &fail, result, (tokens + i));
    if (spec == 'i' || spec == 'p')
      fs_WriteUnspecIntToMem(src, &fail, result, (tokens + i));
    if (spec == 'g' || spec == 'G' || spec == 'f')
      fs_WriteFloatToMem(src, result, (tokens + i));
    if (spec == 's') fs_WriteStrToMem(src, &fail, result, (tokens + i));
    if (spec == 'u') fs_WriteUnsignIntToMem(src, &fail, result, (tokens + i));
    if (spec == 'x' || spec == 'X')
      fs_WriteHexOctToMem(src, &fail, result, (tokens + i), 16);
    if (spec == 'o') fs_WriteHexOctToMem(src, &fail, result, (tokens + i), 8);
    if (spec == 'n') *((int *)tokens[i].addr) = (*src) - start;
    if (spec == 'z') fs_SkipSpaces(src);
    if (spec == 'b') fs_SkipChars(src, &fail, (tokens + i));
    i++;
  }
}

/**
 * @brief Пропускает пробельные символы в строке.
 *
 * @param[in,out] src Указатель на строку для обработки.
 */
void fs_SkipSpaces(char **src) {
  while (**src && fs_isspace(**src)) (*src)++;
}

/**
 * @brief Записывает символ в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 * @param[out] fail Флаг ошибки.
 */
void fs_WriteCharToMem(char **str, int *result, token *tokens_ar, int *fail) {
  *fail = 1;
  int stop_flag = 0;
  while (**str && !stop_flag) {
    *fail = 0;
    if (tokens_ar->width == WIDTH_AST) {
      (*str)++;
      stop_flag = 1;
    } else {
      *(char *)tokens_ar->addr = **str;
      (*str)++;
      (*result)++;
      stop_flag = 1;
    }
  }
}

/**
 * @brief Записывает целое число в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] fail_flag Флаг ошибки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 */
void fs_WriteIntToMem(char **str, int *fail_flag, int *result,
                       token *tokens_ar) {
  long long int result_int = 0;
  char buff[BUFF_SIZE] = {'\0'};
  *fail_flag = 1;
  if (fs_strspn(*str, "0123456789+-")) {
    int sign = fs_strspn(*str, "+-");
    if (!(sign > 1 ||
          (sign && (tokens_ar->width_n <= 1 && tokens_ar->width)))) {
      buff[0] = **str;
      (*str)++;
      fs_WriteCharToBuff(str, "0123456789", buff, tokens_ar->width_n, 1);
      if (tokens_ar->width != WIDTH_AST) (*result)++;
      *fail_flag = 0;
    }
  }
  result_int = fs_atoi(buff);
  if (tokens_ar->spec == 'p' && tokens_ar->width != WIDTH_AST && !*fail_flag) {
    unsigned long long int mem =
        fs_strntollu(buff, fs_NULL, 16, fs_strlen(buff));
    *(int *)tokens_ar->addr = (int)mem;
  } else {
    if (tokens_ar->width != WIDTH_AST && !*fail_flag)
      fs_IntConverter(tokens_ar, result_int, 1);
  }
  if (tokens_ar->width != WIDTH_NUMBER)
    fs_WriteCharToBuff(str, "0123456789", fs_NULL, 0, 0);
}

/**
 * @brief Записывает неопределенное целое число в память.
 *
 * Обрабатывает как десятичные, так и шестнадцатеричные числа.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] fail_flag Флаг ошибки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 */
void fs_WriteUnspecIntToMem(char **str, int *fail_flag, int *result,
                             token *tokens_ar) {
  *fail_flag = 1;
  fs_SkipSpaces(str);
  if (fs_strspn(*str, "0x") == 2) {
    *fail_flag = 0;
    fs_WriteHexOctToMem(str, fail_flag, result, tokens_ar, 16);
  } else if (fs_strspn(*str, "0") == 1) {
    *fail_flag = 0;
    fs_WriteHexOctToMem(str, fail_flag, result, tokens_ar, 8);
  } else if (fs_strspn(*str, "+-0123456789")) {
    *fail_flag = 0;
    fs_WriteIntToMem(str, fail_flag, result, tokens_ar);
  }
}

/**
 * @brief Записывает символы в буфер.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[in] chars Строка допустимых символов.
 * @param[out] buff Буфер для записи.
 * @param[in] width Максимальная ширина для записи.
 * @param[in] start_ind Начальный индекс в буфере.
 */
void fs_WriteCharToBuff(char **str, const char *chars, char *buff,
                         int16_t width, int start_ind) {
  int stop_flag = 0;
  while (**str && fs_strspn(*str, chars) != 0 && !stop_flag) {
    if ((width && start_ind >= width) || (fs_isspace(**str)))
      stop_flag = 1;
    else {
      if (buff) buff[start_ind] = **str;
      (*str)++;
      start_ind++;
    }
  }
}

/**
 * @brief Записывает число с плавающей точкой в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 */
void fs_WriteFloatToMem(char **str, int *result, token *tokens_ar) {
  int check_legit = 0;
  if (tokens_ar->spec == 'f')
    check_legit = fs_strspn(*str, "0123456789+-");
  else
    check_legit = fs_strspn(*str, "0123456789eE+-NnaAifIF");
  if (check_legit) {
    int sign = fs_strspn(*str, "+-");
    if (!(sign > 1 ||
          (sign && (tokens_ar->width_n <= 1 && tokens_ar->width)))) {
      char buff[BUFF_SIZE] = {'\0'};
      int start_ind = 0;
      if (sign) {
        buff[0] = **str;
        start_ind = 1;
        (*str)++;
      }
      if (tokens_ar->spec == 'f')
        fs_WriteCharToBuff(str, ".0123456789+-", buff, tokens_ar->width_n,
                            start_ind);
      else
        fs_WriteCharToBuff(str, ".0123456789eE+-NnaAifIF", buff,
                            tokens_ar->width_n, start_ind);
      if (tokens_ar->width != WIDTH_AST) {
        long double result_float = fs_strtold(buff);
        (*result)++;
        fs_FloatConverter(tokens_ar, result_float);
      }
    }
  }
  if (tokens_ar->width != WIDTH_NUMBER) {
    if (tokens_ar->spec == 'f')
      fs_WriteCharToBuff(str, ".0123456789", fs_NULL, 0, 0);
    else
      fs_WriteCharToBuff(str, ".0123456789+-NaAifIFn", fs_NULL, 0, 0);
  }
}

/**
 * @brief Записывает строку в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[in] fail_flag Флаг ошибки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 */
void fs_WriteStrToMem(char **str, const int *fail_flag, int *result,
                       token *tokens_ar) {
  int success_read = 0;
  char buff[BUFF_SIZE] = {'\0'};
  unsigned int i = 0;
  while (**str != '\0' && !success_read && !(*fail_flag)) {
    if (!fs_isspace(**str)) {
      success_read = 1;
      int stop_flag = 0;
      while (**str != '\0' && !(*fail_flag) && !stop_flag) {
        buff[i] = **str;
        i++;
        if (tokens_ar->width == WIDTH_NUMBER && i >= tokens_ar->width_n)
          stop_flag = 1;
        else
          (*str)++;
        if (fs_isspace(**str)) {
          (*str)--;
          stop_flag = 1;
        }
      }
    }
    (*str)++;
  }
  if (tokens_ar->width != WIDTH_AST && success_read) {
    fs_strcpy((char *)tokens_ar->addr, buff);
    (*result)++;
  }
}

/**
 * @brief Записывает беззнаковое целое число в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] fail_flag Флаг ошибки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 */
void fs_WriteUnsignIntToMem(char **str, int *fail_flag, int *result,
                             token *tokens_ar) {
  *fail_flag = 1;
  fs_SkipSpaces(str);
  char buff[BUFF_SIZE] = {'\0'};
  if (fs_strspn(*str, "0123456789+-")) {
    int sign = fs_strspn(*str, "+-");
    if (!((sign > 1 ||
           (sign && (tokens_ar->width_n <= 1 && tokens_ar->width))))) {
      *fail_flag = 0;
      buff[0] = **str;
      (*str)++;
      fs_WriteCharToBuff(str, "0123456789", buff, tokens_ar->width_n, 1);
      if (tokens_ar->width != WIDTH_AST) (*result)++;
    }
  }
  unsigned long long int result_unsigned = fs_atoi(buff);
  if (tokens_ar->width != WIDTH_AST && !*fail_flag)
    fs_UnsignConverter(tokens_ar, result_unsigned, 1);
  if (tokens_ar->width != WIDTH_NUMBER)
    fs_WriteCharToBuff(str, "0123456789", fs_NULL, 0, 0);
}

/**
 * @brief Записывает шестнадцатеричное или восьмеричное число в память.
 *
 * @param[in,out] str Указатель на строку для обработки.
 * @param[out] fail_flag Флаг ошибки.
 * @param[out] result Количество успешно прочитанных аргументов.
 * @param[in] tokens_ar Структура токена.
 * @param[in] base Основание системы счисления (8 или 16).
 */
void fs_WriteHexOctToMem(char **str, int *fail_flag, int *result,
                          token *tokens_ar, int base) {
  int sign = 1;
  char *ptr = fs_NULL;
  if (tokens_ar->spec == 'p') base = 16;
  fs_SkipSpaces(str);
  if (**str == '-') {
    tokens_ar->width_n--;
    sign = -1;
    (*str)++;
  }
  if (base == 16 && **str == '0' && (*(*str + 1) == 'x' || *(*str + 1) == 'X'))
    tokens_ar->width_n -= 2;
  if (fs_strspn(*str, "0123456789abcdefABCDEF") > 0 ||
      fs_strspn(*str, "xX0123456789abcdefABCDEF") >= 2) {
    unsigned long long int result_unsigned =
        fs_strntollu(*str, &ptr, base,
                      tokens_ar->width ? tokens_ar->width_n : fs_strlen(*str));
    if (tokens_ar->width != WIDTH_AST) {
      *result += 1;
      if (tokens_ar->spec == 'p')
        *(int *)tokens_ar->addr = (int)result_unsigned;
      else
        fs_UnsignConverter(tokens_ar, result_unsigned, sign);
    }
  } else
    *fail_flag = 1;
  unsigned int read_symbols =
      (unsigned int)fs_strspn(*str, "xX0123456789abcdefABCDEF");
  if (tokens_ar->width != WIDTH_NUMBER)
    *str += read_symbols;
  else
    *str +=
        read_symbols < tokens_ar->width_n ? read_symbols : tokens_ar->width_n;
}

/**
 * @brief Преобразует беззнаковое целое число в соответствующий тип.
 *
 * @param[in] tokens_ar Структура токена.
 * @param[in] result Значение для преобразования.
 * @param[in] sign Знак числа (1 для положительного, -1 для отрицательного).
 */
void fs_UnsignConverter(token *tokens_ar, unsigned long long int result,
                         int sign) {
  if (tokens_ar->lenght_t == NONE_LENGHT) {
    *(unsigned int *)tokens_ar->addr = sign * (unsigned int)result;
  } else if (tokens_ar->lenght_t == LENGHT_SHORT) {
    *(unsigned short int *)tokens_ar->addr = sign * (unsigned short int)result;
  } else if (tokens_ar->lenght_t == LENGHT_LONG) {
    *(unsigned long int *)tokens_ar->addr = sign * (unsigned long int)result;
  } else if (tokens_ar->lenght_t == LENGHT_LONG_LONG) {
    *(unsigned long long int *)tokens_ar->addr =
        sign * (unsigned long long int)result;
  }
}

/**
 * @brief Преобразует знаковое целое число в соответствующий тип.
 *
 * @param[in] tokens_ar Структура токена.
 * @param[in] result Значение для преобразования.
 * @param[in] sign Знак числа (1 для положительного, -1 для отрицательного).
 */
void fs_IntConverter(token *tokens_ar, long long int result, int sign) {
  if (tokens_ar->spec != 'p') {
    if (tokens_ar->lenght_t == NONE_LENGHT) {
      *(int *)tokens_ar->addr = sign * (int)result;
    } else if (tokens_ar->lenght_t == LENGHT_SHORT) {
      *(short int *)tokens_ar->addr = sign * (short int)result;
    } else if (tokens_ar->lenght_t == LENGHT_LONG) {
      *(long int *)tokens_ar->addr = sign * (long int)result;
    } else if (tokens_ar->lenght_t == LENGHT_LONG_LONG) {
      *(long long int *)tokens_ar->addr = sign * (long long int)result;
    }
  }
}

/**
 * @brief Преобразует число с плавающей точкой в соответствующий тип.
 *
 * @param[in] tokens_ar Структура токена.
 * @param[in] result Значение для преобразования.
 */
void fs_FloatConverter(token *tokens_ar, long double result) {
  if (tokens_ar->lenght_t == NONE_LENGHT)
    *(float *)tokens_ar->addr = (float)result;
  if (tokens_ar->lenght_t == LENGHT_LONG)
    *(double *)tokens_ar->addr = (double)result;
  if (tokens_ar->lenght_t == LENGHT_LONG_DOUBLE)
    *(long double *)tokens_ar->addr = (long double)result;
}