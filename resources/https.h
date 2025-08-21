/////////////////////////////////////////////////////
// 
// Description: https library, stb style, header only.
// Source:      https://codeberg.org/m4ya/https.h
//

#ifndef _HTTPS_H_INCLUDE
#define _HTTPS_H_INCLUDE

// LINUX
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
// OPENSSL
#include <openssl/ssl.h>
#include <openssl/err.h>

#define HOST_SIZE         526
#define URLPATH_SIZE      1024
#define REQUEST_SIZE      2048
#define RESPONSE_SIZE     8192
#define PORT              443
#define CERTIFICATES_PATH "/etc/ssl/certs"

#if !(intern && global)
#  define intern static
#  define global static
#endif // intern : global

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

global const s8 *StringFileTypes[] = {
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
intern inline s8*  https_error_string_ssl(void);
intern inline bool https_reconnect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx, s8 *host);
intern inline s32  https_reconnect_over_tcp(s32 sockfd, s8 *ip, s32 port, struct sockaddr_in *server);
intern inline s32  https_header_content_type(s8 response[]);
intern inline s32  https_create_get_request(s8 request[], s8 host[], s8 urlpath[], s8 ip[]);
intern inline bool https_connect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx, s8 *host);
intern inline s32  https_connect_over_tcp(s8 *ip, s32 port, struct sockaddr_in *server);
intern inline s32  https_resolve_hostname(s8 *hostname , s8 *ip);
intern inline s32  https_split_url_into_host_urlpath(s8 *url, s8 host[], s8 urlpath[]);
extern inline s32  https_download(s8 *url, s8 *path); // @Note returns filetype, you can use it like this: 'printf("Type of file downloaded: %s\n", StringFileTypes[ https_download() ])'

#ifdef HTTPS_IMPLEMENTATION
/////////////////////////////////////////////////////
//
// +functions
// 
intern inline s8 *https_error_string_ssl(void)
{
  return ERR_error_string(ERR_get_error(), NULL);
}

intern inline bool https_reconnect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx, s8 *host)
{
  SSL_set_shutdown(*ssl, SSL_RECEIVED_SHUTDOWN | SSL_SENT_SHUTDOWN);
  SSL_shutdown(*ssl);
  SSL_free(*ssl);
  SSL_CTX_free(*ctx);

  *ctx = NULL;
  *ssl = NULL;

  return https_connect_over_ssl(sockfd, ssl, ctx, host);
}

intern inline s32 https_reconnect_over_tcp(s32 sockfd, s8 *ip, s32 port, struct sockaddr_in *server)
{
  close(sockfd);

  return https_connect_over_tcp(ip, port, server);
}

intern inline bool https_connect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx, s8 *host)
{
  s32 rc = 0;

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

intern inline s32 https_connect_over_tcp(s8 *ip, s32 port, struct sockaddr_in *server)
{
  s32 sockfd = 0;
  s32 rc = 0;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server->sin_family = AF_INET;
  server->sin_addr.s_addr = inet_addr(ip);
  server->sin_port = htons(port);

  rc = connect(sockfd, (struct sockaddr *)server, sizeof(*server));

  if (rc) return -1;

  return sockfd;
}

intern inline s32 https_header_content_type(s8 response[])
{
  s8 *ptype = NULL;

  ptype = (s8*)((u64)strstr(response, "Content-Type: ") | (u64)strstr(response, "content-type: "));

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

intern inline s32 https_create_get_request(s8 request[], s8 host[], s8 urlpath[], s8 ip[])
{

  // @Improvement build string like a normal person.
  strcpy(request, "GET ");
  strcat(request, urlpath);
  strcat(request, " HTTP/1.0");
  strcat(request, "\r\n");
  strcat(request, "Host: ");
  strcat(request, host);
  strcat(request, "\r\n");
  strcat(request, "Address: ");
  strcat(request, ip);
  strcat(request, "\r\n");
  strcat(request, "User-Agent: curl/8.15.0");
  strcat(request, "\r\n");
  strcat(request, "Accept: */*");
  strcat(request, "\r\n");
  strcat(request, "\r\n");

  return 0;
}

// @Note source: https://www.binarytides.com/hostname-to-ip-address-c-sockets-linux/
intern inline s32 https_resolve_hostname(s8 *hostname , s8 *ip)
{
  struct addrinfo hints     = {0};
  struct addrinfo *servinfo = NULL;
  struct addrinfo *p        = NULL;
  struct sockaddr_in *h     = NULL;
  s32    rc                 = 0;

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

intern inline s32 https_split_url_into_host_urlpath(s8 *url, s8 host[], s8 urlpath[])
{
  s8 *host_begin    = NULL;
  s8 *urlpath_begin = NULL;

  host_begin = url + 8;
  strncpy( host, host_begin, strcindex(host_begin, '/') );

  urlpath_begin = strchr(host_begin, '/');

  if (!urlpath_begin)
    return 1;

  memcpy( urlpath, urlpath_begin, sizeof(s8) * strlen(urlpath_begin) );

  return 0;
}

extern inline s32 https_download(s8 *url, s8 *path)
{
  struct sockaddr_in server        = {0};
  SSL_CTX* ctx                     = NULL;
  SSL*     ssl                     = NULL;
  s32      rc                      = 0;
  s32      sockfd                  = 0;
  s32      filetype                = 0;
  s64      response_length         = 0;
  s64      bytes                   = 0;
  s64      bytes_total             = 0;
  s64      i                       = 0;
  s8       ip[16]                  = {0};
  s8       request[REQUEST_SIZE]   = {0};
  s8       response[RESPONSE_SIZE] = {0};
  s8       host[HOST_SIZE]         = {0};
  s8       urlpath[URLPATH_SIZE]   = {0};
  s8*      redirect                = NULL;
  FILE*    f                       = NULL;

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
  https_create_get_request(request, host, urlpath, ip);

  BETTER_CLOG("https", "Attempting to send request header");

  rc = SSL_write(ssl, request, strlen(request));
  if (!rc)
  {
    BETTER_CERROR("https", "Failed: SSL_write() "ANSI_COLOR_RED">>"ANSI_COLOR_RESET" %s", https_error_string_ssl());
    return ERROR_HTTPS_SSL_CONNECTION; 
  }

  BETTER_CLOG("https", "Sended Request:");

  fwrite(request, strlen(request), sizeof(u8), stdout);

  /////////////////////////////////////////////////////
  //
  // @Note response (header).
  //
  while ( true )
  {
    response_length = SSL_read(ssl, (response + i), sizeof(u8) * 1);

    bytes += response_length;

    if (bytes >= RESPONSE_SIZE)
    {
      BETTER_CERROR("https", "(s8 [%d])response: stack overflow: bytes >= sizeof(response)", RESPONSE_SIZE);
      rc = -1;
      goto _defer;
    }

    if (response_length < 0)
    {
      BETTER_CERROR("https", "Failed: SSL_read() "ANSI_COLOR_RED">>"ANSI_COLOR_RESET" %s", https_error_string_ssl());
      rc = -11;
      goto _defer;
    }

    if (*(response + i) == '\n')
    {
      // @Note handle redirection.
      // @Improvement make this bulletproof.
      if ( *(response + i - 1) == '\r' &&
           *(response + i - 2) == '\n' &&
           *(response + i - 3) == '\r' )
      {
        BETTER_CLOG("https", "Received Response:");

        fwrite(response, strlen(response), sizeof(u8), stdout);

        redirect = strchr(response, ' ') + 1;
        if ( *(redirect + 0) == '3' &&
             *(redirect + 1) == '0' )
        {
          redirect = (char *)((u64)strstr(redirect, "Location: https://") | (u64)strstr(redirect, "location: https://")) + 10;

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

          memset(request, 0, REQUEST_SIZE);
          memset(response, 0, RESPONSE_SIZE);

          https_create_get_request(request, host, urlpath, ip);
          SSL_write(ssl, request, strlen(request));

          BETTER_CLOG("https", "Sended Request:");

          fwrite(request, strlen(request), sizeof(u8), stdout);

          i = -1;
          bytes = 0;
        }
        else
          break;
      }
    }

    ++i;
  }

  filetype = https_header_content_type(response);

  memset(response, 0, RESPONSE_SIZE);
  bytes = 0;

  /////////////////////////////////////////////////////
  //
  // @Note response (body).
  // 
  while ( (bytes = SSL_read(ssl, response, sizeof(u8) * 1)) > 0 )
  {
    fwrite(response, bytes, sizeof(u8), f);
    bytes_total += bytes;
  }

  BETTER_CLOG("https", "File Path: %s", path);
  BETTER_CLOG("https", "File Size: %.2lf MiB", ( ((f64)bytes_total) / (1024.0f * 1024.0f) ));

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
