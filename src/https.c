#ifndef HTTPS_C_INCLUDE
#define HTTPS_C_INCLUDE

static inline s32 https_create_get_request(s8 request[], s8 host[], s8 urlpath[], s8 ip[])
{
  // TODO: build string like a normal person
  strcpy(request, "GET ");
  strcat(request, urlpath);
  strcat(request, " HTTP/1.0");
  strcat(request, "\r\n");
  strcat(request, "Host: ");
  strcat(request, host);
  strcat(request, "\r\n");
  strcat(request, "User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:141.0) Gecko/20100101 Firefox/141.0");
  strcat(request, "\r\n");
  strcat(request, "Filename: ");
  strcat(request, urlpath);
  strcat(request, "\r\n");
  strcat(request, "Address: ");
  strcat(request, ip);
  strcat(request, "\r\n");
  strcat(request, "Upgrade-Insecure-Requests: 1");
  strcat(request, "\r\n");
  strcat(request, "\r\n");

  return 0;
}

static inline bool https_reconnect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx)
{
  SSL_set_shutdown(*ssl, SSL_RECEIVED_SHUTDOWN | SSL_SENT_SHUTDOWN);
  SSL_shutdown(*ssl);
  SSL_free(*ssl);
  SSL_CTX_free(*ctx);

  *ctx = NULL;
  *ssl = NULL;

  return ( https_connect_over_ssl(sockfd, ssl, ctx) );
}

static inline s32 https_reconnect_over_tcp(s32 sockfd, s8 *ip, s32 port, struct sockaddr_in *server)
{
  close(sockfd);

  return https_connect_over_tcp(ip, port, server);
}

static inline s32 https_connect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx)
{
  s32 rc = 0;

  OpenSSL_add_all_algorithms();
  SSL_load_error_strings();
  *ctx = SSL_CTX_new(TLS_client_method());

  if (!*ctx) return -1;

  rc = SSL_CTX_load_verify_locations(*ctx, NULL, "/etc/ssl/certs/");

  if (!rc) return -2;

  *ssl = SSL_new(*ctx);

  return ( SSL_set_fd(*ssl, sockfd) && SSL_connect(*ssl) );
}

static inline s32 https_connect_over_tcp(s8 *ip, s32 port, struct sockaddr_in *server)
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

// @Note source: https://www.binarytides.com/hostname-to-ip-address-c-sockets-linux/
static inline s32 https_resolve_hostname(s8 *hostname , s8 *ip)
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
    BETTER_CERROR("spam", "Failed to resolve hostname: '%s'", gai_strerror(rc));
    return 1;
  }

  for (p = servinfo; p != NULL; p = p->ai_next) 
  {
    h = (struct sockaddr_in *) p->ai_addr;
    strcpy(ip, inet_ntoa(h->sin_addr));
  }

  freeaddrinfo(servinfo);

  return 0;
}

static inline s32 https_split_url_into_host_urlpath(s8 *url, s8 host[], s8 urlpath[])
{
  s8 *host_begin    = NULL;
  s8 *urlpath_begin = NULL;

  host_begin = url + 8;
  strncpy( host, host_begin, strcindex(host_begin, '/') );

  urlpath_begin = strchr(host_begin, '/');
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

  //bool     drained                 = false;
  //s64      tail                    = 0;

  if (!url || !path)
    return -1;

  https_split_url_into_host_urlpath(url, host, urlpath);
  printf("\n");
  printf("  url: %s\n"
         "  |\n"
         "  |--> %s\n"
         "  |\n"
         "  +--> %s\n\n", url, host, urlpath );

  https_resolve_hostname(host, ip);

  BETTER_CLOG("spam", "Resolved hostname from '%s' to '%s'", host, ip);

  // TCP
  BETTER_CLOG("spam", "Connecting to tcp server...");
  sockfd = https_connect_over_tcp(ip, PORT, &server);
  if (sockfd < 0)
  {
    BETTER_CERROR("spam", "Failed to connect => ip:'%s'", ip);
    return 1;
  }
  BETTER_CLOG("spam", "Connected to server ip: %s", ip);

  // SSL
  BETTER_CLOG("spam", "Upgrading to ssl connection...");
  rc = https_connect_over_ssl(sockfd, &ssl, &ctx);
  switch (rc)
  {
    case -1:
    {
      BETTER_CERROR("spam", "Failed to create ssl context");
      return 1;
    } break;
    case -2:
    {
      BETTER_CERROR("spam", "Failed to load certificates");
      return 2;
    } break;
    case 0:
    {
      BETTER_CERROR("spam", "Failed SSL_connect()");
      goto _defer;
    } break;
  }
  BETTER_CLOG("spam", "Session created succesfully");

  //////////////////////////////////////////////////////////////////////////
  //
  // <= request
  // 
  https_create_get_request(request, host, urlpath, ip);

  SSL_write(ssl, request, strlen(request));

  BETTER_CLOG("spam", "Sended Request:");
  fwrite(request, strlen(request), sizeof(u8), stdout);

  //////////////////////////////////////////////////////////////////////////
  //
  // => response (header)
  //
  while ( true )
  {
    response_length = SSL_read(ssl, (response + i), sizeof(u8) * 1);

    bytes += response_length;

    if (bytes >= RESPONSE_SIZE)
    {
      BETTER_CERROR("spam", "Maximum RESPONSE_SIZE reached: bytes >= %d", RESPONSE_SIZE);
      goto _defer;
    }

    if (response_length < 0)
    {
      BETTER_CERROR("spam", "Failed to read on ssl socket: SSL_read() < 0");
      goto _defer;
    }

#if 0
    if (*(response + i) == '\n')
    {
      redirect = strchr(response, ' ') + 1;
      if ( *(redirect + 0) == '3' &&
           *(redirect + 1) == '0' )
      {
        redirect = (char *)((u64)strstr(redirect, "Location: https://") | (u64)strstr(redirect, "location: https://")) + 10;

        if ( (redirect - 10) )
        {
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
          BETTER_CLOG("spam", "Resolved hostname from '%s' to '%s'", host, ip);

          while (!drained)
          {
            if (*response == '\r' || *response == '\n')
              ++tail;

            if (tail == 4)
              drained = true;

            response_length = SSL_read(ssl, (response + 0), sizeof(u8) * 1);
          }

          BETTER_CLOG("spam", "Reconnecting to tcp server");
          sockfd = https_reconnect_over_tcp(sockfd, ip, PORT, &server);
          if (sockfd < 0)
          {
            BETTER_CERROR("spam", "Failed tcp reconnection");
            goto _defer;
          }

          BETTER_CLOG("spam", "Upgrading to ssl connection");
          rc = https_reconnect_over_ssl(sockfd, &ssl, &ctx);
          if (!rc)
          {
            BETTER_CERROR("spam", "Failed ssl reconnection");
            goto _defer;
          }

          memset(request, 0, REQUEST_SIZE);
          memset(response, 0, RESPONSE_SIZE);

          https_create_get_request(request, host, urlpath, ip);
          SSL_write(ssl, request, strlen(request));

          BETTER_CLOG("spam", "Sended Request:");
          fwrite(request, strlen(request), sizeof(u8), stdout);

          i = -1;
          bytes = 0;
        }
      }
      else
      {
        while (!drained)
        {
          if (*response == '\r' || *response == '\n')
            ++tail;

          if (tail == 4)
            drained = true;

          response_length = SSL_read(ssl, (response + 0), sizeof(u8) * 1);
        }
      }
    }
#endif


#if 1
    if (*(response + i) == '\n')
    {
      if ( *(response + i - 1) == '\r' &&
           *(response + i - 2) == '\n' &&
           *(response + i - 3) == '\r' )
      {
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
          BETTER_CLOG("spam", "Resolved hostname from '%s' to '%s'", host, ip);

          BETTER_CLOG("spam", "Reconnecting to tcp server");
          sockfd = https_reconnect_over_tcp(sockfd, ip, PORT, &server);
          if (sockfd < 0)
          {
            BETTER_CERROR("spam", "Failed tcp reconnection");
            goto _defer;
          }

          BETTER_CLOG("spam", "Upgrading to ssl connection");
          rc = https_reconnect_over_ssl(sockfd, &ssl, &ctx);
          if (!rc)
          {
            BETTER_CERROR("spam", "Failed ssl reconnection");
            goto _defer;
          }

          memset(request, 0, REQUEST_SIZE);
          memset(response, 0, RESPONSE_SIZE);

          https_create_get_request(request, host, urlpath, ip);
          SSL_write(ssl, request, strlen(request));

          BETTER_CLOG("spam", "Sended Request:");
          fwrite(request, strlen(request), sizeof(u8), stdout);

          i = -1;
          bytes = 0;
        }
        else
          break;
      }
    }
#endif

    ++i;
  }

  BETTER_CLOG("spam", "Received Response:");
  fwrite(response, strlen(response), sizeof(u8), stdout);

  //////////////////////////////////////////////////////////////////////////
  //
  // => response (body)
  // 
  f = fopen(path, "wb");
  memset(response, 0, RESPONSE_SIZE);
  bytes = 0;

  while ( (bytes = SSL_read(ssl, response, sizeof(u8))) > 0 )
  {
    fwrite(response, bytes, sizeof(u8), f);
    bytes_total += bytes;
  }

  BETTER_CLOG("spam", "Path: %s", path);
  BETTER_CLOG("spam", "Size: %.2lf MiB", ( ((f64)bytes_total) / (1024.0f * 1024.0f) ));

  fclose(f);

  rc = 0;

  (void)sockfd;

_defer:
  SSL_set_shutdown(ssl, SSL_RECEIVED_SHUTDOWN | SSL_SENT_SHUTDOWN);
  SSL_shutdown(ssl);
  SSL_free(ssl);
  SSL_CTX_free(ctx);
  close(sockfd);

  return rc;
}

#endif // HTTPS_C_INCLUDE
