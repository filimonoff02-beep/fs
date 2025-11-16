#ifndef fs_C_SHARP_FUNC
#define fs_C_SHARP_FUNC

void *fs_to_upper(const char *str);
void *fs_to_lower(const char *str);
void *fs_trim(const char *src, const char *trim_chars);
void *fs_insert(const char *src, const char *str, fs_size_t start_index);

#endif
