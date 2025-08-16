/////////////////////////////////////////////////////
//
// Description: stb style library, header only.
// Source:      https://codeberg.org/m4ya/betterC
//

#ifndef _BETTER_C_H
#define _BETTER_C_H

// @Note you'll likely want these three.
#ifdef BETTER_C_ALL
#  define BETTER_C_IMPLEMENTATION
#  define BETTER_C_TYPES
#  define BETTER_C_ASSERT
#endif // BETTER_C_ALL


/////////////////////////////////////////////////////
//
// :includes
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#ifdef _WIN32
#  define  WIN32_LEAN_AND_MEAN
#  define  _WINUSER_
#  define  _WINGDI_
#  define  _IMM_
#  define  _WINCON_
#  include <windows.h>
#  include <direct.h>
#  define  MKDIR(p) _mkdir(p)
#  define  CHDIR _chdir
#else
#  include <unistd.h>
#  include <alloca.h>
#  include <fcntl.h>
#  include <sys/wait.h>
#  include <sys/stat.h>
#  ifndef BETTER_C_ASSERT
#    include <assert.h>
#  endif // BETTER_C_ASSERT
#  define MKDIR(p) mkdir(p, 0777)
#  define CHDIR chdir
#endif // WIN32 | UNIX

/////////////////////////////////////////////////////
//
// :types
//
#ifdef BETTER_C_TYPES
#ifndef _STDBOOL_H
#define _STDBOOL_H
#  define bool _Bool
#  define true 1
#  define false 0
#endif // _STDBOOL_H
typedef int64_t s64;
typedef int32_t s32;
typedef int16_t s16;
typedef char s8;
typedef long double f128;
typedef double f64;
typedef float f32;
typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;
typedef uintptr_t uptr;
#define global static
#endif // BETTER_C_TYPES

/////////////////////////////////////////////////////
//
// @Note Tweak.
//
#ifndef BETTER_C_MAX_FMT_BUFFERS
#  define BETTER_C_MAX_FMT_BUFFERS 16
#endif // BETTER_C_MAX_FMT_BUFFERS
#ifndef BETTER_C_MAX_FMT_BUFFER
#  define BETTER_C_MAX_FMT_BUFFER 128
#endif // BETTER_C_MAX_FMT_BUFFERS
#ifndef BETTER_C_PATH_BUFFER
#  define BETTER_C_PATH_BUFFER 1024
#endif

/////////////////////////////////////////////////////
//
// @macros
//
#define asm __asm__
#define interrupt(c) asm("int"#c)
#define __btrC_syscall4(rc, reg0, reg1, reg2, reg3) \
  asm __volatile__ ("syscall" : "=a"(rc) : "a"(reg0), "D"(reg1), "S"(reg2), "d"(reg3) : "rcx", "r11", "memory")
#define __btrC_syscall5(rc, reg0, reg1, reg2, reg3, reg4) \
	 asm __volatile__ ("syscall" : "=a"(rc) : "a"(reg0), "D"(reg1), "S"(reg2), "d"(reg3), "r"(reg4): "rcx", "r11", "memory")

#ifdef BETTER_C_ALL
#  define ANSI_COLOR_RED     "\x1b[31m"
#  define ANSI_COLOR_GREEN   "\x1b[32m"
#  define ANSI_COLOR_YELLOW  "\x1b[33m"
#  define ANSI_COLOR_BLUE    "\x1b[34m"
#  define ANSI_COLOR_MAGENTA "\x1b[35m"
#  define ANSI_COLOR_CYAN    "\x1b[36m"
#  define ANSI_COLOR_RESET   "\x1b[0m"
#endif // BETTER_C_ALL

#define BETTER_CTODO(s, ...)                                                           \
    do {                                                                               \
      printf("%s::"s":%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" ", __FILE__, __LINE__);\
      printf(__VA_ARGS__);                                                             \
      printf("\n");                                                                    \
    } while (0)

#define BETTER_CLOG(s, ...)                                                            \
    do {                                                                               \
      printf("%s::"s":%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" ", __FILE__, __LINE__);\
      printf(__VA_ARGS__);                                                             \
      printf("\n");                                                                    \
    } while (0)

#define BETTER_CERROR(s, ...)                                                                                           \
    do {                                                                                                                \
      printf("====[ "ANSI_COLOR_RED"ERROR"ANSI_COLOR_RESET" ]==================================================================================..." "\n");\
      printf("%s::"s":%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" ", __FILE__, __LINE__);                                                                   \
      printf(__VA_ARGS__);                                                                                              \
      printf("\n");                                                                                                     \
      printf("===============================================================================================..." "\n");\
    } while (0)

// @Note https://github.com/tsoding/nob.h
#define da_reserve(da, expected_capacity)                                         \
    do {                                                                          \
      if ((expected_capacity) > (da)->capacity)                                   \
      {                                                                           \
        if ((da)->capacity == 0)                                                  \
          (da)->capacity = 256;                                                   \
                                                                                  \
        while ((expected_capacity) > (da)->capacity)                              \
          (da)->capacity *= 2;                                                    \
                                                                                  \
        (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items));\
        assert((da)->items != NULL && "You ran out of RAM!");                     \
      }                                                                           \
    } while (0)

#define da_append(da, item)               \
    do {                                  \
      da_reserve((da), (da)->count + 1);  \
      (da)->items[(da)->count++] = (item);\
    } while (0)

#define Str(s)          strnew(s)
#define Strs(...)       strsnew(__VA_ARGS__, NULL)
#define fmt(s, ...)     strfmt(s, __VA_ARGS__, NULL)
#define mkd(...)        mkdirs((char *[]){ __VA_ARGS__, NULL })
#define cmd(...)        cmd_run((char *[]){ __VA_ARGS__, NULL })
#define cmd2(s, ...)    cmd_run2(s, (char *[]){ __VA_ARGS__, NULL })
#define da_free(da)     free((da).items)
#define bytes_free(s)   free((void *)s.data)
#define string_free(s)  free((void *)(s).ptr)
#define strings_free(s) free((s).items)
#ifdef BETTER_C_ASSERT
#  define assert(x) ((void)((x) || (__assert_fail(#x, __FILE__, __LINE__, __func__),0)))
#endif

// @structures
typedef struct btrC_Rawbytes {
  unsigned char *data;
  long long int size;
} btrC_Rawbytes;

typedef struct btrC_String {
  char *ptr;
  long long int length;
} btrC_String;

typedef struct btrC_Strings {
  btrC_String *items;
  unsigned long long int count;
  unsigned long long int capacity;
} btrC_Strings;

#ifndef _WIN32
typedef struct btrC_files {
    char **paths;
    unsigned int count;
    unsigned int capacity;
} btrC_files;

typedef struct btrC_dirstream {
  int tell;
  int fd;
  int buf_pos;
  int buf_end;
  volatile int lock[1];
  char buf[2048];
} btrC_dirstream;

typedef struct btrC_dirent {
	unsigned int d_ino;
	int d_off;
	unsigned short d_reclen;
	unsigned char d_type;
	char d_name[256];
} btrC_dirent;
#endif // _WIN32

/////////////////////////////////////////////////////
// @Note declarations.
//
// :math
// 
double   f64sing(double n);
float    f32sign(float n);
long int i64sign(long int n);
int      i32sign(int n);
int      i32abs(int n);
void     i32swap(int *n, int *m);
bool     i32pwr2(int n);
/////////////////////////////////////////////////////
//
// :string
//
btrC_String  string_new(char *ptr);
btrC_Strings strings_new(char *first, ...);
char*        strfmt(char *text, ...);
void         strfree(char *s);
void         strsout(char **s);
long int     strslen(char *const s[]);
long int     strscount(char *const s[]);
char*        strnoext(char *s);
char*        strnoext2(char *s, int n);
long int     strcindex(char *s, char c); // @Note Returns index of the first character occurrence.
char*        strcreplace(char *s, char c, char r);
char*        strrcreplace(char *s, char c, char r);
char*        strrcreplace2(char *s, char e, char c, char r);
char**       strsplit(char *s, char c); // @Note allocates memory! use strsfree() when done.
void         strsfree(char **s);
char*        strstostr(char **s); // @Note allocates memory! use free() or strfree() when done.
char**       strscatstrs(char **s0, char **s1); // @Note allocates memory! use strsfree() when done.
/////////////////////////////////////////////////////
//
// :fs
//
void            mkdir_check(char *dir);
void            mkdirs(char **dirs);
bool            changedir(char *dir);
btrC_Rawbytes   file_bytes(char *path);  // @Note allocates memory! use free(*.data).
btrC_String     file_string(char *path); // @Note allocates memory! use string_free().
int             file_print(char *path);
int             file_printhex(char *path);
void            file_write(char *path, char *data); // @Warning deprecated
long long int   file_create(char *path, long long int size, unsigned char *data);
long long int   file_load_create(char *dst, btrC_Rawbytes *bytes, char *src);
bool            file_copy(char *dst, char *src);
bool            file_copy_many(char *base, char **srcs);
long long int   file_append(char *path, long long int size, char *data);
long long int   file_size(char *path);
#ifndef _WIN32
btrC_dirstream* file_opendir(char *path);
int             file_closedir(btrC_dirstream *dir);
#endif // _WIN32
/////////////////////////////////////////////////////
//
// :system
//
#ifndef _WIN32
void catenv(char *env, char *new);
static __inline long btrC_syscall4(long reg0, long reg1, long reg2, long reg3);
static __inline long btrC_syscall5(long reg0, long reg1, long reg2, long reg3, long reg4);
#endif // _WIN32
/////////////////////////////////////////////////////
//
// :nob.h
//
int cmd_run(char *cmd[]);
int cmd_run_str(char *cmd);
/////////////////////////////////////////////////////
//
// :misc
//
void vnfree(unsigned int n, ...);

#ifdef BETTER_C_ASSERT
  void __assert_fail(const char *expr, const char *file, int line, const char *func);
#endif

#if !(__GCC__ && __clang__)
extern inline void __popcountdi2(void) { return; } // @Note tcc hack.
                                                   // TODO: actually implement this?
#endif // ! (__GCC__ & __clang__)

#ifdef BETTER_C_IMPLEMENTATION
/////////////////////////////////////////////////////
// @Note definitions.
//
// @math
//
double f64sign(double n)
{
  long int ln = 0;

  ln = *(long int*)&n;

  return (double) ((!!ln) | (ln >> 63)); 
}

float f32sign(float n)
{
  int in = 0;

  in = *(int *)&n;

  return (float) ((!!in) | (in >> 31));
}

long int i64sign(long int n)
{
  return ((!!n) | (n >> 63));
}

int i32sign(int n)
{
  return ((!!n) | (n >> 31));
}

int i32abs(int n)
{
  int const mask = (n >> sizeof(int)) * 8 - 1;

  return (n + mask) ^ mask;
}

void i32swap(int *n, int *m)
{
  *n ^= (*m);
  *m ^= (*n);
  *n ^= (*m);

  return;
}

bool i32pwr2(int n)
{
  return (n & (n - 1)) == 0;
}
/////////////////////////////////////////////////////
//
// @string
//
btrC_String strnew(char *ptr)
{
  long long int length = strlen(ptr);
  btrC_String s = (btrC_String){ .ptr = ptr, .length = length};
  return s;
}

btrC_Strings strsnew(char *first, ...)
{
  btrC_Strings s = {0};
  btrC_String temp = {0};

  char *arg;

  va_list args;
  va_start(args, first);

  temp.ptr = first;
  temp.length = strlen(first);
  da_append(&s, temp);

  while ( (arg = va_arg(args, char*)) != NULL )
  {
    temp.ptr = arg;
    temp.length = strlen(arg);
    da_append(&s, temp);
  }

  va_end(args);

  return s;
}

char *strfmt(char *text, ...) // @Note from raylib.
{
  static char buffers[BETTER_C_MAX_FMT_BUFFERS][BETTER_C_MAX_FMT_BUFFER] = { 0 };
  static int index = 0;
  va_list args     = {0};
  char *current    = NULL;
  char *truncate   = NULL;
  int bytes        = 0;

  current = buffers[index];
  memset(current, 0, BETTER_C_MAX_FMT_BUFFER);

  va_start(args, text);
  bytes = vsnprintf(current, BETTER_C_MAX_FMT_BUFFER, text, args);
  va_end(args);

  if (bytes >= BETTER_C_MAX_FMT_BUFFER)
  {
#ifdef BETTER_C_DEBUG
    BETTER_CERROR("betterC", "static buffer overwrite!");
#endif
    truncate = buffers[index] + BETTER_C_MAX_FMT_BUFFER - 4;
    sprintf(truncate, "...");
  }

  index += 1;
  if (index >= BETTER_C_MAX_FMT_BUFFERS)
  {
#ifdef BETTER_C_DEBUG
    BETTER_CERROR("betterC", "static buffers overwrite!");
#endif
    index = 0;
  }

  return current;
}

void strfree(char *s)
{
  free(s);

  return;
}

void strsout(char **s)
{
  char **s_begin = NULL;

  s_begin = s;
  while (*s != NULL)
  {
    printf("'%s'\n", *s);
    ++s;
  }
  s = s_begin;

  return;
}

long int strslen(char *const s[])
{
  long int i = 0;
  long int length = 0;
  do {
    length += strlen(s[i]);
    ++i;
  } while (*(s + i) != NULL);
  return length;
}

char *strnoext(char *s)
{
  char *ext = NULL;

  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: invalid string");
    return NULL;
  }

  ext = strrchr(s, '.');

  if (ext == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: '.' not found");
    return NULL;
  }

  *ext = '\0';

  return s;
}

long int strscount(char *const s[])
{
  char * const*ptr = NULL;
  long int count = 0;

  if (s == NULL)
    return 0;

  ptr = s;

  while (*ptr != NULL)
  {
    ++count;
    ++ptr;
  }

  return count;
}

char *strnoext2(char *s, int n)
{
  char *ext = NULL;
  char *tmp = NULL;

  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: invalid string");
    return NULL;
  }

  while (n)
  {
    tmp = ext;

    ext = strrchr(s, '.');

    if (tmp != NULL)
      *tmp = '.';

    if (ext == NULL)
    {
      BETTER_CERROR("betterC", "(i8 *)null: '.' not found");
      return NULL;
    }

    *ext = '\0';

    --n;
  }

  *ext = '\0';

  return ext;
}


long int strcindex(char *s, char c)
{
  char *s_begin = NULL;

  s_begin = s;

  for (long int i = 0; *s != '\0'; ++i)
  {
    if (*s == c) 
    {
      s = s_begin;
      return i;
    }
    ++s;
  }

  s = s_begin;

  return -1;
}

char *strcreplace(char *s, char c, char r)
{
  char *end = NULL;

  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: invalid string");
    return NULL;
  }

  end = strchr(s, c);

  if (end == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: '%c' not found", c);
    return NULL;
  }

  *end = r;

  return end;
}

char *strrcreplace(char *s, char c, char r)
{
  char *end = NULL;

  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: invalid string");
    return NULL;
  }

  end = strrchr(s, c);

  if (end == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: '%c' not found", c);
    return NULL;
  }

  *end = r;

  return end;
}

char *strrcreplace2(char *s, char e, char c, char r)
{
  char *end = NULL;

  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: invalid string");
    return NULL;
  }

  end = s;

  end = strchr(s, e);

  while (*end != c)
    --end;

  if (end == NULL)
  {
    BETTER_CERROR("betterC", "(i8 *)null: '%c' not found", c);
    return NULL;
  }

  *end = r;

  return end;
}

char **strsplit(char *s, char c)
{
  char *s_begin                 = NULL;
  char *s_nospace               = NULL;
  char **splits                 = NULL;
  unsigned long long int count  = 0;
  unsigned long long int length = 0;
  unsigned long long int size   = 0;

  length = strlen(s);

  s_nospace = alloca(sizeof(char*) * (length + 1));

  s_begin = s;
  while (*s != '\0')
  {
    *s_nospace = *s;

    if (*s == c)
    {
      *s_nospace = '\0';
      ++count;
    }

    ++s;
    ++s_nospace;
  }
  *s_nospace = '\0';
  s          = s_begin;
  s_nospace  = s_nospace - length;

  count += 1;

  splits = malloc(sizeof(char *) * (count + 1));

  size = strlen(s_nospace);

  *splits = malloc(sizeof(char *) * size);

  memcpy(*splits, s_nospace, size);

  while (s != s_begin + length - 1)
  {
    if (*s_nospace == '\0')
    {
      ++splits;
      size = strlen(s_nospace + 1);
      *splits = malloc(sizeof(char) * size);
      memcpy(*splits, s_nospace + 1, size);
    }

    ++s_nospace;
    ++s;
  }
  *splits = NULL; // end
  s       = s_begin;
  splits  = splits - count + 1;

  return splits;
}

void strsfree(char **s)
{
  char **s_begin = NULL;

  s_begin = s;

  while(*s != NULL)
  {
    free(*s);
    *s = NULL;
    ++s;
  }

  free(s_begin);

  return;
}

char *strstostr(char **s)
{
  long int length = 0;
  char **s_begin = NULL;
  char *new = NULL;

  s_begin = s;

  new = malloc(sizeof(char) * (strslen(s) + 1));

  while (*s_begin != NULL)
  {
    length = strlen(*s_begin);
    memcpy(new + strlen(new), *s_begin, sizeof(char) * (length + 1));
    ++s_begin;
  }

  return new;
}

char **strscatstrs(char **s0, char **s1)
{
  char **cs0      = NULL;
  char **cs1      = NULL;
  char **new      = NULL;
  char **begin    = NULL;
  long int length = 0;

  if (s0 == NULL && s1 == NULL)
    return NULL;

  new = (char **)malloc(sizeof(char *) * (strscount(s0) + strscount(s1) + 1));

  begin = new;
  cs0 = s0;
  cs1 = s1;

  while (cs0 != NULL && *cs0 != NULL)
  {
    length = strlen(*cs0);
    *new = (char *)malloc(sizeof(char) * (length + 1));
    memcpy(*new, *cs0, sizeof(char) * (length + 1));
    ++new;
    ++cs0;
  }

  while (cs1 != NULL && *cs1 != NULL)
  {
    length = strlen(*cs1);
    *new = (char *)malloc(sizeof(char) * (length + 1));
    memcpy(*new, *cs1, sizeof(char) * (length + 1));
    ++new;
    ++cs1;
  }

  *new = NULL;

  return begin;
}
/////////////////////////////////////////////////////
//
// @fs
//
void mkdir_check(char *dir)
{
  int rc = 0;

  rc = MKDIR(dir);

  if (rc == 0)
    BETTER_CLOG("betterC", "Creating directory '%s'.", dir);

  return;
}

void mkdirs(char **dirs)
{
  for (int paths = 0; dirs[paths] != NULL; ++paths)
  {
    int len = strlen( dirs[paths] );
    char buffer[len + 1];

    memset(buffer, 0, len + 1);

    for (int i = 0; dirs[paths][i] != '\0'; ++i)
    {
      if (dirs[paths][i - 1] == '/')
      {
        memcpy(buffer, dirs[paths], i);
        if (strcmp(buffer, "./") != 0) mkdir_check(buffer);
      }
    }

    memcpy(buffer, dirs[paths], len);
    mkdir_check(buffer);
  }
  return;
}

bool changedir(char *dir)
{
  int rc = false;

  rc = CHDIR(dir);

  if (rc != 0)
    BETTER_CERROR("betterC", "Failed to change directory");
  else 
    BETTER_CLOG("betterC", "Working directory: '%s'", dir);

  return (rc == 0);
}

btrC_Rawbytes file_bytes(char *path)
{
  FILE *f;
  btrC_Rawbytes file = {0};
  long long int size = 0;

  f = fopen(path, "rb");

  if (!f)
  { BETTER_CERROR("betterC", "Failed to load file");
    return (btrC_Rawbytes) {0}; }

  size = file_size(path) + 1;

  file.data = (unsigned char*)malloc(sizeof(unsigned char) * (size + 1));
  file.size = fread(file.data, sizeof(unsigned char), (size + 1), f);

  fclose(f);

  return file;
}

btrC_String file_string(char *path)
{
  FILE *f;
  btrC_String s = {0};
  long long int i = 0;
  long long int size = 0;
  char c;

  f = fopen(path, "r");
  if (f == NULL) return (btrC_String){0};

  size = file_size(path);
  s.length = size;
  s.ptr = (char *)malloc(sizeof(char *) * size + 4);

  while( (c = fgetc(f)) != EOF )
  {
    s.ptr[i] = c;
    ++i;
  }

  fclose(f);
  return s;
}

int file_print(char *path)
{
  FILE *f = NULL;
  char c;

  f = fopen(path, "r");

  if (f == NULL)
  { BETTER_CERROR("betterC", "(i8 *)null: empty path");
    return 1; }

  while ((c = fgetc(f)) != EOF)
    printf("%c", c);

  fclose(f);
  return 0;
}

int file_printhex(char *path)
{
  btrC_Rawbytes bytes = {0};
  long long int i = 0;

  if (path == NULL)
  { BETTER_CERROR("betterC", "(i8 *)null: empty path");
    return 1; }

  bytes = file_bytes(path);

  if (bytes.data == NULL)
  { BETTER_CERROR("betterC", "(u8 *)null: empty data");
    return 1; }

  while (i != bytes.size)
  {
    if (i % 10 == 0)
      printf("\n");

    if (*(bytes.data + i) <= 0xF)
      printf(" \\0x0%X", *(bytes.data + i));
    else
      printf(" \\0x%X", *(bytes.data + i));

    ++i;
  }
  printf("\n");

  bytes_free(bytes);

  return 0;
}

void file_write(char *path, char *data)
{
  FILE *f = NULL;

  f = fopen(path, "w");

  fprintf(f, "%s", data);

  fclose(f);
}

long long int file_create(char *path, long long int size, unsigned char *data)
{
  FILE *f = NULL;
  long long int bytes = 0;

  f = fopen(path, "wb");

  bytes = fwrite(data, sizeof(unsigned char), size, f);

  if (!bytes)
  { BETTER_CERROR("betterC", "No bytes were written to file");
    return -1; }

  fclose(f);

  return bytes;
}

long long int file_load_create(char *dst, btrC_Rawbytes *bytes, char *src)
{
  if (!src)
  { BETTER_CERROR("betterC", "(i8 *)null: Source is empty");
    return -1; }

  if (!dst)
  { BETTER_CERROR("betterC", "(i8 *)null: Destination is empty");
    return -1; }

  if (bytes->data)
  {
    memset(bytes->data, 0, bytes->size);
    free(bytes->data);
  }

  *bytes = file_bytes(src);

  if (!bytes->data)
    return -1;

  return ( file_create(dst, bytes->size, bytes->data) );
}

bool file_copy(char *dst, char *src)
{
  btrC_Rawbytes file = {0};

  file_load_create(dst, &file, src);

  if (!file.data)
    return false;

  bytes_free(file);

  return true;
}

bool file_copy_many(char *base, char **srcs)
{
  char **files = NULL;
  char full[BETTER_C_PATH_BUFFER] = {0};
  char *finaldir = NULL;
  long long int base_length = 0;
  long long int files_length = 0;
  btrC_Rawbytes content = {0};

  base_length = strlen(base);
  files = srcs;

  memcpy(full, base, sizeof(char) * (base_length + 1));
  *(full + base_length) = '/';

  while (*files != NULL)
  {
    files_length = strlen(*files);

    if (base_length + files_length + 4 >= 1024)
    { BETTER_CERROR("betterC", "Stack Overflow: base_length + files_length + 4 >= 1024");
      return false; }

    memcpy(full + base_length + 1, *files, sizeof(char) * (files_length + 1));

    finaldir = strrchr(full, '/');
    *finaldir = '\0';
    mkdirs((char *[]){ full, NULL });
    *finaldir = '/';

    content = file_bytes(*files);
    file_create(full, content.size, content.data);

    memset(content.data, 0, sizeof(char) * content.size);
    bytes_free(content);

    BETTER_CLOG("betterC", "'%s' -> '%s'", *files, full);

    ++files;
  }

  return true;
}

long long int file_append(char *path, long long int size, char *data)
{
  FILE *f = NULL;
  long long int bytes = 0;

  f = fopen(path, "ab");

  bytes = fwrite(data, sizeof(unsigned char), size, f);

  fclose(f);

  return bytes;
}

long long int file_size(char *path)
{
  FILE *f = fopen(path, "rb");
  long long int size = 0;
  fseek(f, 0, SEEK_END);

  if ( ( size = ftell(f) ) < 1)
    return -1;

  fclose(f);

  return size;
}

#ifndef _WIN32
btrC_dirstream *file_opendir(char *path)
{
  int fd;
  btrC_dirstream *dir;

  fd = open(path, O_RDONLY|O_DIRECTORY|O_CLOEXEC);

  if (fd < 0)
  { BETTER_CERROR("betterC", "Failed to open directory");
    return 0; }

  dir = calloc(1, sizeof *dir);

  dir->fd = fd;

  return dir;
}

btrC_dirent *file_readdir(btrC_dirstream *directory)
{
  int length = 0;
  btrC_dirent *entity;
	
  if (directory->buf_pos >= directory->buf_end)
  {
    __btrC_syscall4(length, 217, directory->fd, directory->buf, sizeof(directory->buf));

    if (length <= 0)
      return NULL;

    directory->buf_end = length;
    directory->buf_pos = 0;
  }

  entity = (void *)(directory->buf + directory->buf_pos);
  directory->buf_pos += entity->d_reclen;
  directory->tell = entity->d_off;

	return entity;
}

btrC_files file_loadfiles(char *path)
{
  unsigned int counter = 0;
  btrC_dirent *entity = NULL;
  btrC_dirstream *dir = NULL;
  btrC_files fs = {0};

  dir = file_opendir(path);

  if (dir != NULL)
  {
    while ((entity = file_readdir(dir)) != NULL)
      if ((strcmp(entity->d_name, ".") != 0) && (strcmp(entity->d_name, "..") != 0))
        ++counter;

    fs.capacity = counter;
    fs.paths = (char **)malloc(sizeof(char *) * fs.capacity);

    for (unsigned int i = 0; i < fs.capacity; i++)
      fs.paths[i] = (char *)malloc(sizeof(char) * 2048);

    file_closedir(dir);

    // TODO: file_scandir()
    // file_scandir(path, &fs);

    if (fs.count != fs.capacity)
      printf("Read files count do not match capacity allocated\n");
  }
  else
    printf("[temp] Failed to open\n");

  return fs;
}

// TODO: file_scandir()

int file_closedir(btrC_dirstream *dir)
{
  int rc = 0;

  rc = close(dir->fd);
  free(dir);

  return rc;
}
#endif // _WIN32
/////////////////////////////////////////////////////
//
// @system
//
#ifndef _WIN32
void catenv(char *env, char *new)
{
  char *old = NULL;
  char *result = NULL;
  long long int oldlen = 0;
  long long int newlen = 0;

  old = getenv(env);

  if (old != NULL)
  {
    oldlen = strlen(old);
    newlen = strlen(new);
    result = alloca( sizeof(char) * (oldlen + newlen + 2) );
    memcpy(result, old, oldlen + 1);
    *(result + oldlen) = ' ';
    memcpy(result + oldlen + 1, new, newlen + 1);
  }
  else
  {
    newlen = strlen(new);
    result = alloca( sizeof(char) * (newlen + 1) );
    memcpy(result, new, newlen + 1);
  }

  BETTER_CLOG("betterC", "Working environment: %s='%s'", env, result);

  setenv(env, result, 1);
}

static __inline long btrC_syscall4(long reg0, long reg1, long reg2, long reg3)
{
  unsigned long ret = 0;
  __btrC_syscall4(ret, reg0, reg1, reg2, reg3);
  return ret;
}

static __inline long btrC_syscall5(long reg0, long reg1, long reg2, long reg3, long reg4)
{
  unsigned long ret = 0;
  __btrC_syscall5(ret, reg0, reg1, reg2, reg3, reg4);
  return ret;
}
#endif // _WIN32
/////////////////////////////////////////////////////
//
// @nob.h
//
int cmd_run(char *cmd[])
{
#ifdef _WIN32
  printf(__FILE__"::betterC:%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" Exec ", __LINE__);

  for (int i = 0; cmd[i] != NULL; ++i)
    printf("%s ", cmd[i]);

  printf("\n");

  STARTUPINFO siStartInfo;
  ZeroMemory(&siStartInfo, sizeof(siStartInfo));
  siStartInfo.cb = sizeof(STARTUPINFO);

  siStartInfo.hStdError = NULL;
  siStartInfo.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  siStartInfo.hStdInput = NULL;
  siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

  PROCESS_INFORMATION piProcInfo;
  ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

  // @Note string array to string.
  long int cmdsize = strslen(cmd) + 1;
  char cmdstr[cmdsize];
  memset(cmdstr, 0, cmdsize);
  for (long int i = 0; cmd[i] != NULL; ++i)
  {
    strcat(cmdstr, cmd[i]);
    strcat(cmdstr, " ");
  }

  // @Note spawn cmd process.
  BOOL bSuccess = CreateProcessA(NULL, cmdstr, NULL, NULL, FALSE, 0, NULL, NULL, &siStartInfo, &piProcInfo);

  if (!bSuccess)
  { BETTER_CERROR("betterC", "Failed to start process!");
    exit(1); }

  CloseHandle(piProcInfo.hThread);

  return 0;
#else
  int rc = 0;
  pid_t pid = 0;

  printf(__FILE__"::betterC:%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" Exec ", __LINE__);
  for (int i = 0; cmd[i] != NULL; ++i)
    printf("%s ", cmd[i]);

  printf("\n");

  pid = fork();

  if (pid == 0)
  {
    if (execv(*cmd, cmd + 1) < 0)
    { BETTER_CERROR("betterC", "Failed to start process!");
      exit(1); }
  }
  else
  {
    waitpid(pid, &rc, 0);

    if (WIFEXITED(rc))
      return WEXITSTATUS(rc);
    else
      return 1;
  }

  return 1;
#endif // WIN32 | UNIX
}

#ifdef BETTER_C_ALL
int cmd_run_str(char *cmd)
{
  bool skip                     = false;
  char *cmd_begin               = NULL;
  char *cmd_nospace             = NULL;
  char **arguments              = NULL;
  unsigned long long int count  = 0;
  unsigned long long int length = 0;

  length = strlen(cmd);

  cmd_nospace = alloca(sizeof(char) * (length + 1));

  cmd_begin = cmd;
  while (*cmd != '\0')
  {
    *cmd_nospace = *cmd;

    if (*cmd == '\'')
      skip = !skip;

    if (*cmd == ' ' && !skip)
    {
      *cmd_nospace = '\0';
      ++count;
    }

    ++cmd;
    ++cmd_nospace;
  }
  *cmd_nospace = '\0';
  cmd          = cmd_begin;
  cmd_nospace  = cmd_nospace - length;

  count += 1;

  arguments = alloca(sizeof(char *) * (count + 1));

  *arguments = cmd_nospace;

  while (cmd != cmd_begin + length)
  {
    if (*cmd_nospace == '\0')
    {
      ++arguments;
      *arguments = alloca(sizeof(char *));
      *arguments = cmd_nospace + 1;
      if (**arguments == '\'')
      {
        **arguments =  ' ';
        strrcreplace(*arguments, '\'', ' ');
      }
    }

    ++cmd_nospace;
    ++cmd;
  }
  *(arguments + 1) = NULL; // end
  cmd              = cmd_begin;
  arguments        = arguments - count + 1;

  cmd_run(arguments);
  return 0;
}
#endif // BETTER_C_ALL

int cmd_run2(char **s, char *cmd[]) // TODO: better name
{
  char **arguments = NULL;
  int rc = 0;

  if (s == NULL && cmd == NULL)
    return 1;

  arguments = strscatstrs(cmd, s);

  rc = cmd_run(arguments);

  strsfree(arguments);

  return rc;
}
/////////////////////////////////////////////////////
//
// @misc
//
void vnfree(unsigned int n, ...)
{
  va_list args;
  va_start(args, n);
  for (unsigned int i = 0; i < n; i++)
      free(va_arg(args, void*));
  va_end(args);
}

#ifdef BETTER_C_ASSERT
void __assert_fail(const char *expr, const char *file, int line, const char *func)
{
  fprintf(stderr, "Assertion failed: %s (%s: %s: %d)\n", expr, file, func, line);
  abort();
}
#endif
#endif   // BETTER_C_IMPLEMENTATION
#endif  // _BETTER_C_H

 // - Hello person reading this, I hope that you had a wonderful day || afternoon || night!
//           - G.
