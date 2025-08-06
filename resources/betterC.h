#ifndef _BETTER_C_H
#define _BETTER_C_H

// @Note you'll likely want these three
#ifdef BETTER_C_ALL
#  define BETTER_C_IMPLEMENTATION
#  define BETTER_C_TYPES
#  define BETTER_C_ASSERT
#  include <alloca.h>
#endif

// :includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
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
#  include <sys/wait.h>
#  include <sys/stat.h>
#  include <sys/random.h>
#  ifndef BETTER_C_ASSERT
#    include <assert.h>
#  endif
#  define MKDIR(p) mkdir(p, 0777)
#  define CHDIR chdir
#endif // WIN32 | UNIX

// :types
#ifdef BETTER_C_TYPES
#ifndef _STDBOOL_H
#define _STDBOOL_H
#  define bool _Bool
#  define true 1
#  define false 0
#endif // _STDBOOL_H
typedef long int i64;
typedef int i32;
typedef short i16;
typedef char i8;
typedef bool i1;
typedef long double f128;
typedef double f64;
typedef float f32;
typedef unsigned long int u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long int uptr;
#endif // BETTER_C_TYPES

// @tuning
#ifndef MAX_FMT_BUFFERS
#  define MAX_FMT_BUFFERS 16
#endif // MAX_FMT_BUFFERS
#ifndef MAX_FMT_BUFFER
#  define MAX_FMT_BUFFER 128
#endif // MAX_FMT_BUFFERS

// @macros
#define BETTER_CTODO(s, ...)                       \
    do {                                           \
      printf(__FILE__"::"s"::TODO => "__VA_ARGS__);\
      printf("\n");                                \
    } while (0)

#define BETTER_CLOG(s, ...)                  \
    do {                                     \
      printf(__FILE__"::"s" => "__VA_ARGS__);\
      printf("\n");                          \
    } while (0)

#define BETTER_CERROR(s, ...)                                                                                           \
    do {                                                                                                                \
      printf("====[ ERROR ]==================================================================================..." "\n");\
      printf(__FILE__"::"s" => "__VA_ARGS__);                                                                           \
      printf("\n");                                                                                                     \
      printf("===============================================================================================..." "\n");\
    } while (0)

#define da_reserve(da, expected_capacity)                                         \
    do {                                                                          \
      if ((expected_capacity) > (da)->capacity)                                   \
      {                                                                           \
        if ((da)->capacity == 0)                                                  \
        {                                                                         \
          (da)->capacity = 256;                                                   \
        }                                                                         \
        while ((expected_capacity) > (da)->capacity)                              \
        {                                                                         \
          (da)->capacity *= 2;                                                    \
        }                                                                         \
        (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items));\
        assert((da)->items != NULL && "You ran out of RAM!");                     \
      }                                                                           \
    } while (0)

#define da_append(da, item)               \
    do {                                  \
      da_reserve((da), (da)->count + 1);  \
      (da)->items[(da)->count++] = (item);\
    } while (0)

// :macros
#define asm(...) __asm__(__VA_ARGS__);

#define str(s)           strnew(s)
#define strs(...)        strsnew(__VA_ARGS__, NULL)
#define fmt(s, ...)      strfmt(s, __VA_ARGS__, NULL)
#define mkd(...)         mkdirs((char *[]){ __VA_ARGS__, NULL })
#define cmd(...)         cmd_run((char *[]){ __VA_ARGS__, NULL })
#define da_free(da)      free((da).items)
#define free_string(da)  free((void *)(da).ptr)
#define free_strings(da) free((da).items)
#ifdef BETTER_C_ASSERT
#  define assert(x) ((void)((x) || (__assert_fail(#x, __FILE__, __LINE__, __func__),0)))
#endif

// @structures
typedef struct string {
  char *ptr;
  unsigned long long int length;
} string;

typedef struct strings {
  string *items;
  unsigned long long int count;
  unsigned long long int capacity;
} strings;

// :math
double   f64sing(double n);
float    f32sign(float n);
long int i64sign(long int n);
int      i32sign(int n);
int      i32abs(int n);
void     i32swap(int *n, int *m);
bool     i32pwr2(int n);

// :string
string   string_new(char *ptr);
strings  strings_new(char *first, ...);
char*    strfmt(char *text, ...);
void     strsout(char **s);
long int strslen(char *const s[]);
char*    strnoext(char *s);
char*    strnoext2(char *s, int n);
long int strcindex(char *s, char c); // @Note Returns index of the first character occurrence
char*    strcreplace(char *s, char c, char r);
char*    strrcreplace(char *s, char c, char r);
char*    strrcreplace2(char *s, char e, char c, char r);
char**   strsplit(char *s, char c); // @Note allocates memory! use strsfree() when done
void     strsfree(char **s);
/////////////////////////////////////////////////////

// :fs
void          mkdir_check(char *dir);
void          mkdirs(char **dirs);
bool          changedir(char *dir);
string        file_string(char *path);
int           file_print(char *path);
void          file_write(char *path, char *data);
void          file_append(char *path, char *data);
long long int file_size(char *path);
/////////////////////////////////////////////////////

// :system
#ifndef _WIN32
void catenv(char *env, char *new);
#endif // _WIN32
/////////////////////////////////////////////////////

// :nob.h
int cmd_run(char *cmd[]);
int cmd_run_str(char *cmd);
/////////////////////////////////////////////////////

// :misc
void vnfree(unsigned char n, ...);

#ifdef BETTER_C_ASSERT
  void __assert_fail(const char *expr, const char *file, int line, const char *func);
#endif

// TODO: keygen for Windows
#ifndef _WIN32
int keygen(char *buffer, int size);
#endif // _WIN32
/////////////////////////////////////////////////////

#ifdef BETTER_C_IMPLEMENTATION
/////////////////////////////////////////////////////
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
  i32 const mask = (n >> sizeof(int)) * 8 - 1;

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

string strnew(char *ptr)
{
  int len = strlen(ptr);
  string s = (string){ .ptr = ptr, .length = len};
  return s;
}

strings strsnew(char *first, ...)
{
  strings s = {0};
  string temp = {0};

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

char *strfmt(char *text, ...) // from raylib
{
  static char buffers[MAX_FMT_BUFFERS][MAX_FMT_BUFFER] = { 0 };
  static int index = 0;
  va_list args     = {0};
  char *current    = NULL;
  char *truncate   = NULL;
  int bytes        = 0;

  current = buffers[index];
  memset(current, 0, MAX_FMT_BUFFER);

  va_start(args, text);
  bytes = vsnprintf(current, MAX_FMT_BUFFER, text, args);
  va_end(args);

  if (bytes >= MAX_FMT_BUFFER)
  {
#ifdef BETTER_C_DEBUG
    BETTER_CERROR("betterC", "static buffer overwrite!");
#endif
    truncate = buffers[index] + MAX_FMT_BUFFER - 4;
    sprintf(truncate, "...");
  }

  index += 1;
  if (index >= MAX_FMT_BUFFERS)
  {
#ifdef BETTER_C_DEBUG
    BETTER_CERROR("betterC", "static buffers overwrite!");
#endif
    index = 0;
  }

  return current;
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
    length += strlen(s[i]) + 1;
    ++i;
  } while (s[i] != NULL);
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
    *s == NULL;
    ++s;
  }

  free(*s);
  *s = NULL;

  free(s_begin);

  return;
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
  i32 rc = false;

  rc = CHDIR(dir);

  if (rc != 0)
    BETTER_CERROR("betterC", "Failed to change directory");
  else 
    BETTER_CLOG("betterC", "Working directory: '%s'", dir);

  return (rc == 0);
}

int file_print(char *path)
{
  FILE *f = fopen(path, "r");
  if (f == NULL) return -1;
  char c;

  while ((c = fgetc(f)) != EOF) printf("%c", c);

  fclose(f);
  return 0;
}

void file_write(char *path, char *data)
{
  FILE *f = fopen(path, "w");
  fprintf(f, "%s", data);
  fclose(f);
}

void file_append(char *path, char *data)
{
  FILE *f = fopen(path, "a");
  fprintf(f, "%s", data);
  fclose(f);
}

string file_string(char *path)
{
  FILE *f;
  string s = {0};
  unsigned long long int i = 0;
  unsigned long long int size = 0;
  char c;

  f = fopen(path, "r");
  if (f == NULL) return (string){0};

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

long long int file_size(char *path)
{
  FILE *f = fopen(path, "r");
  long long int size = 0;
  fseek(f, 0, SEEK_END);

  if ( ( size = ftell(f) ) < 1) return -1;

  fclose(f);
  return size;
}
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
    result = alloca( sizeof(i8) * (oldlen + newlen + 2) );
    memcpy(result, old, oldlen + 1);
    *(result + oldlen) = ' ';
    memcpy(result + oldlen + 1, new, newlen + 1);
  }
  else
  {
    newlen = strlen(new);
    result = alloca( sizeof(i8) * (newlen + 1) );
    memcpy(result, new, newlen + 1);
  }

  BETTER_CLOG("betterC", "Working environment: %s='%s'", env, result);

  setenv(env, result, 1);
}
#endif // _WIN32

/////////////////////////////////////////////////////
//
// @nob.h
//

int cmd_run(char *cmd[])
{
  printf(__FILE__"::betterC => Exec ");
  for (int i = 0; cmd[i] != NULL; ++i) printf("%s ", cmd[i]);
  printf("\n");

#ifdef _WIN32
  STARTUPINFO siStartInfo;
  ZeroMemory(&siStartInfo, sizeof(siStartInfo));
  siStartInfo.cb = sizeof(STARTUPINFO);

  siStartInfo.hStdError = NULL;
  siStartInfo.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  siStartInfo.hStdInput = NULL;
  siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

  PROCESS_INFORMATION piProcInfo;
  ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

  // @Note string array to string
  long int cmdsize = strslen(cmd) + 1;
  char cmdstr[cmdsize];
  memset(cmdstr, 0, cmdsize);
  for (long int i = 0; cmd[i] != NULL; ++i)
  {
    strcat(cmdstr, cmd[i]);
    strcat(cmdstr, " ");
  }

  // @Note spawn cmd process
  BOOL bSuccess = CreateProcessA(NULL, cmdstr, NULL, NULL, FALSE, 0, NULL, NULL, &siStartInfo, &piProcInfo);

  if (!bSuccess)
  {
    BETTER_CERROR("betterC", "Failed to start process!");
    return 1;
  }

  CloseHandle(piProcInfo.hThread);
#else
  if (fork() == 0)
  {
    if (execv(cmd[0], cmd + 1) < 0)
    {
      BETTER_CERROR("betterC", "Failed to start process!");
      return 1;
    }
  }
  else
  {
    wait(NULL);
  }
#endif // WIN32 | UNIX

 return 0;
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
/////////////////////////////////////////////////////
//
// @misc
//

void vnfree(unsigned char n, ...)
{
  va_list args;
  va_start(args, n);
  for (int i = 0; i < n; i++)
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

#ifndef _WIN32
int keygen(char *buffer, int size)
{
  if (size <= 0) return -1;

  const char chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  int chars_size = sizeof(chars) / sizeof(chars[0]);

  for (int i = 0; i < size; ++i)
  {
    char temp[1];
    getrandom(temp, 1, GRND_RANDOM);
    buffer[i] = chars[(unsigned char)temp[0] % (chars_size - 1)];
    buffer[i + 1] = '\0';
  }
  return 0;
}
#endif    // _WIN32
#endif   // BETTER_C_IMPLEMENTATION
#endif  // _BETTER_C_H

 // - Hello person reading this, I hope that you had a wonderful day || afternoon || night!
//           - G.
