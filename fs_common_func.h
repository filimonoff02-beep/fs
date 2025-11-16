#ifndef fs_COMMON_FUNC
#define fs_COMMON_FUNC

// Additional functions for Part 2 (sprintf)

int fs_atoi(const char *str);
void *fs_memmove(void *dest, const void *src, fs_size_t n);
char *fs_strcat(char *dest, const char *src);
int fs_strcmp(const char *str1, const char *str2);
char *fs_strcpy(char *dest, const char *src);
fs_size_t fs_strspn(const char *str1, const char *str2);
int fs_isdigit(char c);
void fs_to_upper_string(char *str);

// Additional functions for Part 4 (sscanf)

unsigned long long int fs_strntollu(const char *string, char **endptr,
                                     int basis, int n_byte);
long double fs_strtold(const char *buffer);

// Additional functions for Part 5

char fs_to_upper_single_char(char c);
char fs_to_lower_single_char(char c);
void fs_trim_left(const char **src, const char *trim_chars,
                   fs_size_t *src_len, const fs_size_t trim_chars_len);
void fs_trim_right(const char **src, const char *trim_chars,
                    fs_size_t *src_len, const fs_size_t trim_chars_len);

#endif
