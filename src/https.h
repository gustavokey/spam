#ifndef HTTPS_H_INCLUDED
#define HTTPS_H_INCLUDED

static inline bool https_reconnect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx);
static inline s32  https_reconnect_over_tcp(s32 sockfd, s8 *ip, s32 port, struct sockaddr_in *server);
static inline s32  https_create_get_request(s8 request[], s8 host[], s8 urlpath[], s8 ip[]);
static inline s32  https_connect_over_ssl(s32 sockfd, SSL **ssl, SSL_CTX **ctx);
static inline s32  https_connect_over_tcp(s8 *ip, s32 port, struct sockaddr_in *server);
static inline s32  https_resolve_hostname(s8 *hostname , s8 *ip);
static inline s32  https_split_url_into_host_urlpath(s8 url[], s8 host[], s8 urlpath[]);
extern inline s32  https_download(s8 *url, s8 *path);

#endif // HTTPS_H_INCLUDED
