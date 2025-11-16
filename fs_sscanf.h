#ifndef fs_SSCANF_H
#define fs_SSCANF_H

typedef enum width_t { NONE_WIDTH, WIDTH_NUMBER, WIDTH_AST } width_t;

typedef enum lenght_t {
  NONE_LENGHT,
  LENGHT_SHORT,
  LENGHT_LONG,
  LENGHT_LONG_LONG,
  LENGHT_DOUBLE,
  LENGHT_LONG_DOUBLE
} lenght_t;

typedef struct token {
  void *addr;
  width_t width;
  unsigned int width_n;
  lenght_t lenght_t;
  char buff[512];
  char spec;
} token;

int fs_sscanf(const char *str, const char *format, ...);

// Helper functions

int fs_CheckStringEOF(const char *src);
void fs_WriteCharToBuff(char **str, const char *chars, char *buff,
                         int16_t width, int start_ind);
int fs_isspace(char c);
void fs_UnsignConverter(token *tokens_ar, unsigned long long int result,
                         int sign);
void fs_IntConverter(token *tokens_ar, long long int result, int sign);
void fs_FloatConverter(token *tokens_ar, long double result);
int fs_isalpha(char c);

// Token parsing

token fs_ParseTokensFSTR(char **fstr, va_list *va);
void fs_ParseWidthFSTR(char **fstr, token *tokens_ar);
void fs_ParseLenghtFSTR(char **fstr, token *tokens_ar);
void fs_ParseSpecFSTR(char **fstr, token *tokens_ar);
int fs_ParseNumberFSTR(char **fstr);
void fs_SkipSpaces(char **str);
void fs_SkipChars(char **src, int *fail, const token *tokens_ar);

// Write to memory

void fs_WriteTokensToMem(char **src, token *tokens, int tok_len, int *result);
void fs_WriteCharToMem(char **str, int *result, token *tokens_ar, int *fail);
void fs_WriteIntToMem(char **str, int *fail_flag, int *result,
                       token *tokens_ar);
void fs_WriteUnspecIntToMem(char **str, int *fail_flag, int *result,
                             token *tokens_ar);
void fs_WriteFloatToMem(char **str, int *result, token *tokens_ar);
void fs_WriteStrToMem(char **str, const int *fail_flag, int *result,
                       token *tokens_ar);
void fs_WriteUnsignIntToMem(char **str, int *fail_flag, int *result,
                             token *tokens_ar);
void fs_WriteHexOctToMem(char **str, int *fail_flag, int *result,
                          token *tokens_ar, int base);

#endif