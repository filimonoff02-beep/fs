#include "fs_string.h"

static int fs_ScienceNotationFinder(const char *buffer);
static long double fs_atof(const char *buffer);
static long double fs_ScienceNotattionApplyer(long double result,
                                               const char *buffer);
static int fs_SymbolSearcher(const char *buff, const char *pat);
static int fs_InfNanSearching(const char *buffer);
static long double fs_InfNanReturner(const char *buffer);

/**
 * @brief Преобразует строку в число типа long double.
 *
 * Если строка содержит "inf" или "nan", возвращает соответствующее специальное
 * значение. Если строка содержит научную запись, применяет экспоненциальное
 * преобразование.
 *
 * @param[in] buffer Входная строка для преобразования.
 * @return Преобразованное число типа long double.
 */
long double fs_strtold(const char *buffer) {
  long double result = 0.0;
  int includes_inf_nan = fs_InfNanSearching(buffer);

  if (!includes_inf_nan) {
    result = fs_atof(buffer);
    if (fs_ScienceNotationFinder(buffer))
      result = fs_ScienceNotattionApplyer(result, buffer);
  }
  return (includes_inf_nan) ? fs_InfNanReturner(buffer) : result;
}

/**
 * @brief Ищет в строке `buff` подстроку `pat`, игнорируя регистр.
 *
 * @param[in] buff Исходная строка для поиска.
 * @param[in] pat Подстрока для поиска.
 * @return 1, если подстрока найдена; 0 в противном случае.
 */
static int fs_SymbolSearcher(const char *buff, const char *pat) {
  int found = 0;
  int length = (int)fs_strlen(pat);
  int i = 0;
  while (buff[i] && !found) {
    int counter = 0;
    int j = 0;
    while ((j < length) && !found) {
      if ((buff[i] == (pat[j] - 'A') + 'a') ||
          (buff[i] == (pat[j] - 'a') + 'A') || pat[j] == buff[i]) {
        counter++;
        i++;
      }
      if (length == counter) {
        found = 1;
      }
      j++;
    }
    i++;
  }
  return found;
}

/**
 * @brief Проверяет, содержит ли строка "inf" или "nan".
 *
 * @param[in] buffer Входная строка для проверки.
 * @return 1, если строка содержит "inf" или "nan"; 0 в противном случае.
 */
static int fs_InfNanSearching(const char *buffer) {
  bool find_flag = false;

  int find_inf = fs_SymbolSearcher(buffer, "inf");
  int find_nan = fs_SymbolSearcher(buffer, "nan");

  if (find_inf || find_nan) find_flag = true;

  return find_flag;
}

/**
 * @brief Возвращает специальное значение для "inf" или "nan".
 *
 * @param[in] buffer Входная строка.
 * @return INFINITY, если строка содержит "inf"; NAN, если содержит "nan".
 */
static long double fs_InfNanReturner(const char *buffer) {
  int result = 0;
  int found = 0;
  int i = 0;
  while (buffer[i] && !found) {
    if (buffer[i] == 'i' || buffer[i] == 'I') {
      result = 1;
      found = 1;
    } else if (buffer[i] == 'n' || buffer[i] == 'N') {
      result = 2;
      found = 1;
    }
    i++;
  }
  return (result == 1) ? INFINITY : NAN;
}

/**
 * @brief Применяет экспоненциальное преобразование для научной записи.
 *
 * @param[in] result Исходное число.
 * @param[in] buffer Входная строка с научной записью.
 * @return Число после применения экспоненциального преобразования.
 */
static long double fs_ScienceNotattionApplyer(long double result,
                                               const char *buffer) {
  char sign = '+';
  int exponent = 0;
  char *ptr = (char *)buffer;
  while (*ptr) {
    if (*ptr == 'e' || *ptr == 'E') {
      sign = *(ptr + 1);

      exponent = fs_atoi(ptr + 2);
    }
    ptr++;
  }

  while (exponent) {
    if (sign == '-')
      result /= 10.0;
    else
      result *= 10.0;
    exponent--;
  }
  return result;
}

/**
 * @brief Проверяет, содержит ли строка научную запись.
 *
 * @param[in] buffer Входная строка для проверки.
 * @return 1, если строка содержит научную запись; 0 в противном случае.
 */
static int fs_ScienceNotationFinder(const char *buffer) {
  int result = 0;
  char *ptr = (char *)buffer;
  while (*ptr && !result) {
    if (fs_strspn(ptr, "eE")) result = 1;
    ptr++;
  }
  return result;
}

/**
 * @brief Преобразует строку в число типа long double без учета научной записи.
 *
 * @param[in] buffer Входная строка для преобразования.
 * @return Преобразованное число типа long double.
 */
static long double fs_atof(const char *buffer) {
  long double fractional_part = 0.0;
  char *ptr = (char *)buffer;
  int minus_flag = (*ptr == '-');
  if (*ptr == '-' || *ptr == '+') ptr++;
  double result = fs_atoi(ptr);
  while (fs_isdigit(*ptr)) ptr++;
  if (*ptr == '.') {
    ptr++;
    int trailing_zeros = fs_strspn(ptr, "0");
    fractional_part = fs_atoi(ptr);
    int temp_fractional = (int)fractional_part;
    while (temp_fractional) {
      fractional_part /= 10.0;
      temp_fractional /= 10;
    }
    while (trailing_zeros) {
      fractional_part /= 10.0;
      trailing_zeros--;
    }
  }
  result += fractional_part;
  return minus_flag ? -result : result;
}