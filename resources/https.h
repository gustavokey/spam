/////////////////////////////////////////////////////
// 
// Description: https library, stb style, header only.
// Source:      https://codeberg.org/m4ya/https.h
//

#ifndef _HTTPS_H_INCLUDE
#define _HTTPS_H_INCLUDE

#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

/////////////////////////////////////////////////////
//
// @Note betterC functions and macros
//
#ifndef _BETTER_C_H
#include <unistd.h>
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define STRING_COLOR(s, c) ANSI_COLOR_##c s ANSI_COLOR_RESET
#define BETTER_CLOG(s, ...)                                                            \
    do {                                                                               \
      printf("%s::"s":%d "ANSI_COLOR_GREEN">>"ANSI_COLOR_RESET" ", __FILE__, __LINE__);\
      printf(__VA_ARGS__);                                                             \
      printf("\n");                                                                    \
    } while (0)

#define BETTER_CERROR(s, ...)                                                                                           \
    do {                                                                                                                \
      printf("====[ "ANSI_COLOR_RED"ERROR"ANSI_COLOR_RESET" ]==================================================================================..." "\n");\
      printf("%s::"s":%d "ANSI_COLOR_RED">>"ANSI_COLOR_RESET" ", __FILE__, __LINE__);                                                                     \
      printf(__VA_ARGS__);                                                                                              \
      printf("\n");                                                                                                     \
      printf("===============================================================================================..." "\n");\
    } while (0)

struct strreplace_options {
  char reverse;
};
#define strreplace(s, c, r, ...) _strreplace(s, c, r, (struct strreplace_options) { .reverse = -1, __VA_ARGS__ })
extern inline char* _strreplace(char *s, char c, char r, struct strreplace_options opts)
{
  char *end = NULL;
  if (s == NULL)
  {
    BETTER_CERROR("betterC", "(s8 *)null: invalid string");
    return NULL;
  }
  if (opts.reverse < 0)
  {
    end = strchr(s, c);
  }
  else if (opts.reverse == 1)
  {
    end = strrchr(s, c);
  }
  else if (opts.reverse >= 0)
  {
    end = s;
    end = strchr(s, opts.reverse);
    while (*end != c && end != s)
      --end;
  }
  if (end == NULL)
  {
    BETTER_CERROR("betterC", "(s8 *)null: '%c' not found", c);
    return NULL;
  }
  *end = r;
  return end;
}
extern inline void strconcat(char *dst, char *srcs[])
{
  char *end = NULL;
  char **psrcs = NULL;
  if (!(*srcs))
    return;
  psrcs = srcs;
  while (*psrcs != NULL)
  {
    end = strchr(dst, '\0');
    memcpy(dst + (end - dst), *psrcs, sizeof(unsigned char) * strlen(*psrcs));
    ++psrcs;
  }
  return;
}
extern inline long int strcindex(char *s, char c)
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
#endif // _BETTER_C_H
/////////////////////////////////////////////////////

#define HOST_SIZE         526
#define URLPATH_SIZE      1024
#define MESSAGE_SIZE      8192
#define PORT              443
#define CERTIFICATES_PATH "/etc/ssl/certs"

enum EnumFileTypes {
  FILETYPE_IMAGE_PNG,
  FILETYPE_IMAGE_JPG,
  FILETYPE_IMAGE_JPEG,
  FILETYPE_IMAGE_WEBP,
  FILETYPE_AUDIO,
  FILETYPE_DOCUMENT,
  FILETYPE_UNKNOW,

  FILETYPE_COUNT = FILETYPE_UNKNOW + 1,
};

enum HTTPS_Errors {
  ERROR_HTTPS_ARGS           = -1,
  ERROR_HTTPS_FILE           = -2,
  ERROR_HTTPS_MEMORY         = -3,
  ERROR_HTTPS_URL            = -4,
  ERROR_HTTPS_HOSTNAME       = -5,
  ERROR_HTTPS_TCP_CONNECTION = -6,
  ERROR_HTTPS_SSL_CONNECTION = -7,
};

static const char *StringFileTypes[] = {
  [FILETYPE_IMAGE_PNG]  = "FILETYPE_IMAGE_PNG",
  [FILETYPE_IMAGE_JPG]  = "FILETYPE_IMAGE_JPG",
  [FILETYPE_IMAGE_JPEG] = "FILETYPE_IMAGE_JPEG",
  [FILETYPE_IMAGE_WEBP] = "FILETYPE_IMAGE_WEBP",
  [FILETYPE_AUDIO]      = "FILETYPE_AUDIO",
  [FILETYPE_DOCUMENT]   = "FILETYPE_DOCUMENT",
  [FILETYPE_UNKNOW]     = "FILETYPE_UNKNOW",
};

/////////////////////////////////////////////////////
//
// -functions
// 
static inline char*  https_error_string_ssl(void);
static inline bool https_reconnect_over_ssl(int sockfd, SSL **ssl, SSL_CTX **ctx, char *host);
static inline int  https_reconnect_over_tcp(int sockfd, char *ip, int port, struct sockaddr_in *server);
static inline int  https_header_content_type(char response[]);
static inline int  https_create_get_request(char request[], char host[], char urlpath[], char ip[]);
static inline bool https_connect_over_ssl(int sockfd, SSL **ssl, SSL_CTX **ctx, char *host);
static inline int  https_connect_over_tcp(char *ip, int port, struct sockaddr_in *server);
static inline int  https_resolve_hostname(char *hostname , char *ip);
static inline int  https_split_url_into_host_urlpath(char *url, char host[], char urlpath[]);
extern inline int  https_download(char *url, char *path); // @Note returns filetype, you can use it like this: 'printf("Type of file downloaded: %s\n", StringFileTypes[ https_download() ])'

#ifdef HTTPS_IMPLEMENTATION
/////////////////////////////////////////////////////
//
// +functions
// 
static inline char *https_error_string_ssl(void)
{
  return ERR_error_string(ERR_get_error(), NULL);
}

static inline bool https_reconnect_over_ssl(int sockfd, SSL **ssl, SSL_CTX **ctx, char *host)
{
  SSL_set_shutdown(*ssl, SSL_RECEIVED_SHUTDOWN | SSL_SENT_SHUTDOWN);
  SSL_shutdown(*ssl);
  SSL_free(*ssl);
  SSL_CTX_free(*ctx);

  *ctx = NULL;
  *ssl = NULL;

  return https_connect_over_ssl(sockfd, ssl, ctx, host);
}

static inline int https_reconnect_over_tcp(int sockfd, char *ip, int port, struct sockaddr_in *server)
{
  close(sockfd);

  return https_connect_over_tcp(ip, port, server);
}

static inline bool https_connect_over_ssl(int sockfd, SSL **ssl, SSL_CTX **ctx, char *host)
{
  int rc = 0;

  OpenSSL_add_all_algorithms();
  SSL_load_error_strings();

  *ctx = SSL_CTX_new(TLS_client_method());

  if (!*ctx)
  {
    BETTER_CERROR("https", "Failed: SSL_CTX_new() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  rc = SSL_CTX_load_verify_locations(*ctx, "/etc/ssl/certs/ca-certificates.crt", "/etc/ssl/certs/");

  if (!rc)
  {
    BETTER_CERROR("https", "Failed: SSL_CTX_load_verify_locations() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  *ssl = SSL_new(*ctx);

  if (!*ssl)
  {
    BETTER_CERROR("https", "Failed: SSL_new() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  rc = SSL_set_fd(*ssl, sockfd);

  if (!rc)
  {
    BETTER_CERROR("https", "Failed: SSL_set_fd() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  rc = SSL_set_tlsext_host_name(*ssl, host);

  if (!rc)
  {
    BETTER_CERROR("https", "Failed: SSL_set_tlsext_host_name() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  rc = SSL_connect(*ssl);

  if (rc != 1)
  {
    BETTER_CERROR("https", "Failed: SSL_connect() "STRING_COLOR(">>", RED)" %s", https_error_string_ssl());
    return false;
  }

  return true;
}

static inline int https_connect_over_tcp(char *ip, int port, struct sockaddr_in *server)
{
  int sockfd = 0;
  int rc = 0;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server->sin_family = AF_INET;
  server->sin_addr.s_addr = inet_addr(ip);
  server->sin_port = htons(port);

  rc = connect(sockfd, (struct sockaddr *)server, sizeof(*server));

  if (rc) return -1;

  return sockfd;
}

static inline int https_header_content_type(char response[])
{
  char *ptype = NULL;

  ptype = (char*)((unsigned long int)strstr(response, "Content-Type: ") | (unsigned long int)strstr(response, "content-type: "));

  if (!ptype)
    return FILETYPE_UNKNOW;

  ptype += 14;

  strreplace(ptype, '\r', '\0');
  if (strcmp(ptype, "image/png") == 0)
  {
    strreplace(ptype, '\0', '\r');
    return FILETYPE_IMAGE_JPG;
  }
  else if (strcmp(ptype, "image/jpg") == 0)
  {
    strreplace(ptype, '\0', '\r');
    return FILETYPE_IMAGE_JPG;
  }
  else if (strcmp(ptype, "image/jpeg") == 0)
  {
    strreplace(ptype, '\0', '\r');
    return FILETYPE_IMAGE_JPEG;
  }
  else if (strcmp(ptype, "image/webp") == 0)
  {
    strreplace(ptype, '\0', '\r');
    return FILETYPE_IMAGE_WEBP;
  }
  strreplace(ptype, '\0', '\r');

  return FILETYPE_UNKNOW;
}

static inline int https_create_get_request(char request[], char host[], char urlpath[], char ip[])
{
  strconcat(request, (char *[]) { "GET ", urlpath, " HTTP/1.0\r\n", NULL });
  strconcat(request, (char *[]) { "Host: ", host, "\r\n", NULL });
  strconcat(request, (char *[]) { "Address: ", ip, "\r\n", NULL });
  strconcat(request, (char *[]) { "User-Agent: ", "Mozilla/5.0 (Windows NT 100; Win4; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/136.0.7103.48 Safari/537.36\r\n", NULL });
  strconcat(request, (char *[]) { "Accept: */*\r\n", NULL });
  strconcat(request, (char *[]) { "\r\n", NULL });

  return 0;
}

// @Note source: https://www.binarytides.com/hostname-to-ip-address-c-sockets-linux/
static inline int https_resolve_hostname(char *hostname , char *ip)
{
  struct addrinfo hints     = {0};
  struct addrinfo *servinfo = NULL;
  struct addrinfo *p        = NULL;
  struct sockaddr_in *h     = NULL;
  int    rc                 = 0;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;

  rc = getaddrinfo(hostname , "https", &hints, &servinfo);

  if (rc) 
  {
    return rc;
  }

  for (p = servinfo; p != NULL; p = p->ai_next) 
  {
    h = (struct sockaddr_in *) p->ai_addr;
    strcpy(ip, inet_ntoa(h->sin_addr));
  }

  freeaddrinfo(servinfo);

  return 0;
}

static inline int https_split_url_into_host_urlpath(char *url, char host[], char urlpath[])
{
  char *host_begin    = NULL;
  char *urlpath_begin = NULL;

  host_begin = url + 8;
  strncpy( host, host_begin, strcindex(host_begin, '/') );

  urlpath_begin = strchr(host_begin, '/');

  if (!urlpath_begin)
    return 1;

  memcpy( urlpath, urlpath_begin, sizeof(char) * strlen(urlpath_begin) );

  return 0;
}

extern inline int https_download(char *url, char *path)
{
  struct sockaddr_in server      = {0};
  SSL_CTX* ctx                   = NULL;
  SSL*     ssl                   = NULL;
  int      rc                    = 0;
  int      sockfd                = 0;
  int      filetype              = 0;
  long int response_length       = 0;
  long int bytes                 = 0;
  long int bytes_total           = 0;
  long int i                     = 0;
  char     ip[16]                = {0};
  char     message[MESSAGE_SIZE] = {0}; // @Note one buffer to send and receive
  char     host[HOST_SIZE]       = {0};
  char     urlpath[URLPATH_SIZE] = {0};
  char*    redirect              = NULL;
  FILE*    f                     = NULL;

  if (!url || !path)
    return ERROR_HTTPS_ARGS;

  f = fopen(path, "wb");

  if (!f)
  {
    BETTER_CERROR("https", "Failed: invalid path to file");
    return ERROR_HTTPS_FILE;
  }

  rc = https_split_url_into_host_urlpath(url, host, urlpath);

  if (rc)
  {
    BETTER_CERROR("https", "Failed: url path missing after hostname: '%s'", url);
    return ERROR_HTTPS_URL;
  }

  printf("\n");
  printf("  url: %s\n"
         "  |\n"
         "  |--> %s\n"
         "  |\n"
         "  +--> %s\n\n", url, host, urlpath );

  rc = https_resolve_hostname(host, ip);

  if (rc)
  {
    BETTER_CERROR("https", "Failed: couldn't resolve hostname: '%s'", gai_strerror(rc));
    return ERROR_HTTPS_HOSTNAME;
  }

  BETTER_CLOG("https", "Resolved hostname from '%s' to '%s'", host, ip);

  /////////////////////////////////////////////////////
  //
  // @Note connect.
  //
  BETTER_CLOG("https", "Connecting to tcp server...");

  sockfd = https_connect_over_tcp(ip, PORT, &server);

  if (sockfd < 0)
  {
    BETTER_CERROR("https", "Failed: couldn't connect => ip:'%s'", ip);
    return ERROR_HTTPS_TCP_CONNECTION;
  }

  BETTER_CLOG("https", "Connected to server ip: %s", ip);

  BETTER_CLOG("https", "Upgrading to ssl connection...");

  rc = https_connect_over_ssl(sockfd, &ssl, &ctx, host);

  if (!rc)
  {
    rc = ERROR_HTTPS_SSL_CONNECTION;
    goto _defer;
  }

  BETTER_CLOG("https", "HTTPS connection succesfully established");

  /////////////////////////////////////////////////////
  //
  // @Note request.
  //
  https_create_get_request(message, host, urlpath, ip);

  BETTER_CLOG("https", "Attempting to send request header");

  rc = SSL_write(ssl, message, strlen(message));
  if (!rc)
  {
    BETTER_CERROR("https", "Failed: SSL_write() "ANSI_COLOR_RED">>"ANSI_COLOR_RESET" %s", https_error_string_ssl());
    return ERROR_HTTPS_SSL_CONNECTION; 
  }

  BETTER_CLOG("https", "Sended Request:");

  fwrite(message, strlen(message), sizeof(unsigned char), stdout);

  /////////////////////////////////////////////////////
  //
  // @Note response (header).
  //
  while ( true )
  {
    response_length = SSL_read(ssl, (message + i), sizeof(unsigned char) * 1);

    bytes += response_length;

    if (bytes >= MESSAGE_SIZE)
    {
      BETTER_CERROR("https", "(s8 [%d])message: stack overflow: bytes >= sizeof(message)", MESSAGE_SIZE);
      rc = ERROR_HTTPS_MEMORY;
      goto _defer;
    }

    if (response_length < 0)
    {
      BETTER_CERROR("https", "Failed: SSL_read() "ANSI_COLOR_RED">>"ANSI_COLOR_RESET" %s", https_error_string_ssl());
      rc = ERROR_HTTPS_SSL_CONNECTION;
      goto _defer;
    }

    if (*(message + i) == '\n')
    {
      // @Note handle redirection.
      // @Improvement make this bulletproof.
      if ( *(message + i - 1) == '\r' &&
           *(message + i - 2) == '\n' &&
           *(message + i - 3) == '\r' )
      {
        BETTER_CLOG("https", "Received Response:");

        fwrite(message, strlen(message), sizeof(unsigned char), stdout);

        redirect = strchr(message, ' ') + 1;
        if ( *(redirect + 0) == '3' &&
             *(redirect + 1) == '0' )
        {
          redirect = (char *)((unsigned long int)strstr(redirect, "Location: https://") | (unsigned long int)strstr(redirect, "location: https://")) + 10;

          memset(host, 0, HOST_SIZE);
          memset(urlpath, 0, URLPATH_SIZE);
          memset(ip, 0, 16);

          strreplace(redirect, '\r', '\0');
          https_split_url_into_host_urlpath(redirect, host, urlpath);
          printf("\n");
          printf("  redirected: %s\n"
                 "  |\n"
                 "  |--> %s\n"
                 "  |\n"
                 "  +--> %s\n\n", redirect, host, urlpath );

          strreplace(redirect, '\0', '\r');
          https_resolve_hostname(host, ip);

          BETTER_CLOG("https", "Resolved hostname from '%s' to '%s'", host, ip);

          BETTER_CLOG("https", "Reconnecting to tcp server");

          sockfd = https_reconnect_over_tcp(sockfd, ip, PORT, &server);

          if (sockfd < 0)
          {
            BETTER_CERROR("https", "Failed: tcp reconnection");
            rc = ERROR_HTTPS_TCP_CONNECTION;
            goto _defer;
          }

          BETTER_CLOG("https", "Upgrading to ssl connection");

          rc = https_reconnect_over_ssl(sockfd, &ssl, &ctx, host);

          if (!rc)
          {
            rc = ERROR_HTTPS_SSL_CONNECTION;
            goto _defer;
          }

          memset(message, 0, MESSAGE_SIZE);

          https_create_get_request(message, host, urlpath, ip);
          SSL_write(ssl, message, strlen(message));

          BETTER_CLOG("https", "Sended Request:");

          fwrite(message, strlen(message), sizeof(unsigned char), stdout);

          i = -1;
          bytes = 0;
        }
        else
          break;
      }
    }

    ++i;
  }

  filetype = https_header_content_type(message);

  memset(message, 0, MESSAGE_SIZE);
  bytes = 0;

  /////////////////////////////////////////////////////
  //
  // @Note response (body).
  // 
  while ( (bytes = SSL_read(ssl, message, sizeof(unsigned char) * 1024)) > 0 )
  {
    fwrite(message, bytes, sizeof(unsigned char), f);
    bytes_total += bytes;
  }

  BETTER_CLOG("https", "File Path: %s", path);
  BETTER_CLOG("https", "File Size: %.2lf MiB", ( ((double)bytes_total) / (1024.0f * 1024.0f) ));

  fclose(f);

  rc = filetype;

  (void)sockfd;

_defer:
  SSL_set_shutdown(ssl, SSL_RECEIVED_SHUTDOWN | SSL_SENT_SHUTDOWN);
  SSL_shutdown(ssl);
  SSL_free(ssl);
  SSL_CTX_free(ctx);
  close(sockfd);

  return rc;
}
#endif // HTTPS_IMPLEMENTATION
#endif // _HTTPS_H_INCLUDE
