#ifndef fs_SPRINTF_H
#define fs_SPRINTF_H

typedef struct {
  bool minus;
  bool plus;
  bool space;
  bool zero;
  bool hash;
  int precision;
  int set_precision;
  int width;
  char length;
  char specifier;
} flags;

int fs_sprintf(char *str, const char *format, ...);

// helper functions

void fs_IntNumberToString(int64_t value, char *return_ar, int base);
void fs_UnsignNumberToString(uint64_t value, char *return_ar, int base);
bool fs_IntSpecCheck(char c);
bool fs_CheckAllZeroes(const char *buff);
void fs_0xPrefAdd(char *buff, flags flag_list);
void fs_DoubleToStringConverter(long double value, char *return_ar,
                                 flags flag_list);
void fs_AddMantiss(char *str, int pow, char sign);
void fs_LastZeroesRemover(char *buff);

// parse format

const char *fs_ParseFlags(const char *format, flags *flag_list);
const char *fs_ParseWidth(const char *format, flags *flag_list, va_list va);
const char *fs_ParsePrecision(const char *format, flags *flag_list,
                               va_list va);
const char *fs_ParseLenght(const char *format, flags *flag_list);

// parse values

void fs_ProcessValue(flags flag_list, char *buff, va_list va);
void fs_IntParser(flags, char *buff, va_list va);
void fs_UnsignParser(flags flag_list, char *buff, va_list va);
void fs_OctalParser(flags flag_list, char *buff, va_list va);
void fs_HexParser(flags flag_list, char *buff, va_list va);
void fs_CharParser(flags flag_list, char *buff, va_list va);
void fs_StringParser(flags flag_list, char *buff, va_list va);
void fs_PointerParser(flags flag_list, char *buff, va_list va);
void fs_FloatParser(flags flag_list, char *buff, va_list va);
void fs_MantissParser(flags flag_list, char *buff, va_list va);
void fs_FloatgGParser(flags flag_list, char *buff, va_list va);

// format values

void fs_ApplyPrecision(char *buff, flags flag_list);
void fs_ApplyFlags(char *buff, flags flag_list);
void fs_ApplyGgPrecision(char *buff, int precision);
void fs_FormatChar(flags flag_list, char *buff, char c);
void fs_FormatWchar(flags flag_list, char *buff, wchar_t w_c);
void fs_FormatWideString(flags flag_list, char *buff, const wchar_t *wstr);
void fs_FormatString(flags flag_list, char *buff, const char *str);

#endif
