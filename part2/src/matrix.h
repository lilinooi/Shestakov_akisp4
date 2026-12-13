#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>
#include <stdint.h>

#if DEBUG
#define LOG(...) do { fprintf(stderr, "[DEBUG] " __VA_ARGS__); fputc('\n', stderr); } while (0)
#else
#define LOG(...) ((void)0)
#endif

void rotate_cw(const int32_t *src, int32_t *dst, size_t n);

int32_t *matrix_alloc(size_t n);
int      parse_size(const char *arg, size_t *n);
int      parse_int32(const char *arg, const char *prompt, int32_t *value);
void     matrix_fill_random(int32_t *m, size_t n, int32_t lo, int32_t hi);
int      matrix_read_console(int32_t *m, size_t n);
int32_t *matrix_read_file(const char *path, size_t *n);
void     matrix_print(const char *title, const int32_t *m, size_t n);

#endif
