/*
 * TLS Client - A minimal HTTPS client demonstrating secure network communication.
 *
 * Connects to a remote host over TLS, performs handshake, sends HTTP GET,
 * and prints the response. Uses OpenSSL for TLS and POSIX sockets for TCP.
 *
 * Usage: ./tls_client <hostname> <port>
 * Example: ./tls_client example.com 443
 *
 * C11, Linux. Build: make
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netdb.h>

#include <openssl/ssl.h>
#include <openssl/err.h>

/* ---------------------------------------------------------------------------
 * Create TCP socket and connect to host:port. Returns socket fd or -1 on error.
 * --------------------------------------------------------------------------- */
static int tcp_connect(const char *host, const char *port)
{
    struct addrinfo hints;
    struct addrinfo *result = NULL;
    int fd = -1;
    int ret;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    ret = getaddrinfo(host, port, &hints, &result);
    if (ret != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(ret));
        return -1;
    }

    for (struct addrinfo *rp = result; rp != NULL; rp = rp->ai_next) {
        fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (fd < 0)
            continue;
        if (connect(fd, rp->ai_addr, (socklen_t)rp->ai_addrlen) == 0)
            break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(result);

    if (fd < 0) {
        fprintf(stderr, "Could not connect to %s:%s (%s)\n", host, port, strerror(errno));
        return -1;
    }
    return fd;
}

/* ---------------------------------------------------------------------------
 * Initialize OpenSSL and create client TLS context.
 * --------------------------------------------------------------------------- */
static SSL_CTX *create_ssl_ctx(void)
{
    SSL_CTX *ctx;

    SSL_library_init();
    SSL_load_error_strings();
    OpenSSL_add_all_algorithms();

    ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        return NULL;
    }
    return ctx;
}

/* ---------------------------------------------------------------------------
 * Perform TLS handshake and print version + cipher suite.
 * --------------------------------------------------------------------------- */
static int do_handshake(SSL *ssl, int sockfd)
{
    if (SSL_connect(ssl) != 1) {
        fprintf(stderr, "TLS handshake failed: ");
        ERR_print_errors_fp(stderr);
        return -1;
    }

    printf("--- TLS session ---\n");
    printf("Version: %s\n", SSL_get_version(ssl));
    printf("Cipher:  %s\n", SSL_get_cipher(ssl));
    printf("-------------------\n\n");
    (void)sockfd;
    return 0;
}

/* ---------------------------------------------------------------------------
 * Send HTTP GET request for / with Host header and Connection: close.
 * --------------------------------------------------------------------------- */
static int send_http_get(SSL *ssl, const char *host)
{
    char req[512];
    int len = snprintf(req, sizeof(req),
                      "GET / HTTP/1.1\r\n"
                      "Host: %s\r\n"
                      "Connection: close\r\n"
                      "\r\n",
                      host);
    if (len < 0 || (size_t)len >= sizeof(req))
        return -1;
    if (SSL_write(ssl, req, (size_t)len) != (size_t)len) {
        fprintf(stderr, "SSL_write failed\n");
        return -1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 * Read and print response until connection closes or error.
 * --------------------------------------------------------------------------- */
static void print_response(SSL *ssl)
{
    char buf[1024];
    int n;

    printf("--- HTTP response ---\n");
    while ((n = SSL_read(ssl, buf, sizeof(buf))) > 0)
        fwrite(buf, 1, (size_t)n, stdout);
    if (n < 0) {
        int err = SSL_get_error(ssl, n);
        if (err != SSL_ERROR_ZERO_RETURN)
            fprintf(stderr, "SSL_read error: %d\n", err);
    }
    printf("---------------------\n");
}

/* ---------------------------------------------------------------------------
 * Main: parse args, connect over TCP, then TLS, send GET, print response.
 * --------------------------------------------------------------------------- */
int main(int argc, char *argv[])
{
    const char *host;
    const char *port;
    int sockfd = -1;
    SSL_CTX *ctx = NULL;
    SSL *ssl = NULL;
    int ret = EXIT_FAILURE;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <port>\n", argv[0]);
        fprintf(stderr, "Example: %s example.com 443\n", argv[0]);
        return EXIT_FAILURE;
    }
    host = argv[1];
    port = argv[2];

    /* Create TCP connection */
    sockfd = tcp_connect(host, port);
    if (sockfd < 0)
        goto cleanup;

    /* Create TLS context and SSL object */
    ctx = create_ssl_ctx();
    if (ctx == NULL)
        goto cleanup;

    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        goto cleanup;
    }
    SSL_set_fd(ssl, sockfd);

    /* TLS handshake and session info */
    if (do_handshake(ssl, sockfd) != 0)
        goto cleanup;

    /* Send HTTP GET and print response */
    if (send_http_get(ssl, host) != 0)
        goto cleanup;
    print_response(ssl);

    ret = EXIT_SUCCESS;

cleanup:
    if (ssl != NULL) {
        SSL_shutdown(ssl);
        SSL_free(ssl);
    }
    if (ctx != NULL)
        SSL_CTX_free(ctx);
    if (sockfd >= 0)
        close(sockfd);
    return ret;
}