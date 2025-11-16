#include "fs_string.h"

/**
 * @brief Преобразует строку в верхний регистр.
 *
 * @param str Входная строка, которую необходимо преобразовать.
 * @return Указатель на новую строку в верхнем регистре или fs_NULL в случае
 * ошибки.
 */
void *fs_to_upper(const char *str) {
  char *fs_upper_str = fs_NULL;
  if (str != fs_NULL) {
    fs_size_t length = fs_strlen(str);
    fs_upper_str = (char *)malloc(length + 1);
    if (fs_upper_str != fs_NULL) {
      fs_size_t counter = 0;
      while (counter < length) {
        fs_upper_str[counter] = fs_to_upper_single_char(str[counter]);
        counter++;
      }
      fs_upper_str[length] = '\0';
    }
  }
  return fs_upper_str;
}

/**
 * @brief Преобразует строку в нижний регистр.
 *
 * @param str Входная строка, которую необходимо преобразовать.
 * @return Указатель на новую строку в нижнем регистре или fs_NULL в случае
 * ошибки.
 */
void *fs_to_lower(const char *str) {
  char *fs_lower_str = fs_NULL;
  if (str != fs_NULL) {
    fs_size_t length = fs_strlen(str);
    fs_lower_str = (char *)malloc(length + 1);
    if (fs_lower_str != fs_NULL) {
      fs_size_t counter = 0;
      while (counter < length) {
        fs_lower_str[counter] = fs_to_lower_single_char(str[counter]);
        counter++;
      }
      fs_lower_str[length] = '\0';
    }
  }
  return fs_lower_str;
}

/**
 * @brief Вставляет строку `str` в позицию `start_index` строки `src`.
 *
 * @param[in] src Исходная строка.
 * @param[in] str Строка для вставки.
 * @param[in] start_index Индекс, в который будет вставлена строка `str`.
 * @return Указатель на новую строку с вставленной подстрокой или fs_NULL в
 * случае ошибки.
 */
void *fs_insert(const char *src, const char *str, fs_size_t start_index) {
  if (src == fs_NULL || str == fs_NULL) return fs_NULL;

  fs_size_t src_len = fs_strlen(src);
  if (start_index > src_len) return fs_NULL;

  char *paste = fs_NULL;

  fs_size_t str_len = fs_strlen(str);
  fs_size_t uni_len = src_len + str_len;
  paste = calloc(uni_len + 1, sizeof(char));
  if (paste) {
    fs_size_t i = 0, j = 0, m = 0;
    while (i < uni_len) {
      if (i < start_index || !str[m]) {
        paste[i] = src[j++];
      } else {
        paste[i] = str[m++];
      }
      i++;
    }
    paste[uni_len] = '\0';
  }
  return paste;
}

/**
 * @brief Обрезает строку `src`, удаляя символы из `trim_chars` с начала и
 * конца.
 *
 * Если `trim_chars` не указана или пуста, обрезает пробельные символы по
 * умолчанию.
 *
 * @param[in] src Исходная строка.
 * @param[in] trim_chars Строка символов для обрезки.
 * @return Указатель на новую обрезанную строку или fs_NULL в случае ошибки.
 */
void *fs_trim(const char *src, const char *trim_chars) {
  char *result = fs_NULL;
  if (src) {
    if (trim_chars && *trim_chars) {
      fs_size_t length = fs_strlen(src);
      fs_size_t chars_length = fs_strlen(trim_chars);
      fs_trim_left(&src, trim_chars, &length, chars_length);
      if (length) fs_trim_right(&src, trim_chars, &length, chars_length);
      result = (char *)malloc(sizeof(char) * (length + 1));
      if (result) {
        fs_size_t counter = 0;
        while (counter < length + 1) {
          if (counter < length)
            result[counter] = src[counter];
          else
            result[counter] = '\0';
          counter++;
        }
      }
    } else {
      result = fs_trim(src, " \t\n");
    }
  }
  return result;
}
