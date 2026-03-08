# TLS Client

A small C program that acts as an HTTPS client: it connects to a server over TLS, does the handshake, sends a GET request, and prints the response. I used OpenSSL for TLS and plain POSIX sockets for the TCP part. Everything is in one file, around 200 lines, so it’s easy to read through.

You pass a hostname and port on the command line (e.g. `example.com 443`). The program resolves the host, opens a TCP connection, wraps it with OpenSSL, performs the TLS handshake, prints the negotiated version and cipher, then sends a minimal HTTP GET and dumps the response to stdout.

---

## Build and run

You need `gcc` and OpenSSL (the dev package with headers). On Debian/Ubuntu that’s `libssl-dev`; on Fedora it’s `openssl-devel`; on Arch it’s `openssl`.

```bash
cd tls-client
make
./tls_client example.com 443
```

That’s it. You should see the TLS session info (version, cipher) and then the raw HTTP response. Other hosts work too, e.g. `www.google.com 443` or `api.github.com 443`.

To rebuild from scratch: `make clean` then `make`.

---

## What it’s doing

First it does a normal TCP connection: `getaddrinfo` to resolve the host, then `socket()` and `connect()`. Once the connection is up, it uses OpenSSL’s client API: create a context with `TLS_client_method()`, attach the socket with `SSL_set_fd()`, then `SSL_connect()` to run the handshake. After that, application data (the HTTP request and response) goes over the encrypted channel via `SSL_write()` and `SSL_read()`. At the end it shuts down the SSL session and closes the socket.

So the flow is: TCP connect → TLS handshake → send GET → read response → cleanup. No fancy HTTP parsing, just enough to show the TLS part working.

---

## Error handling

If something goes wrong (socket creation, connect, or TLS handshake), the program prints a message to stderr and exits with a non-zero status. So you get a clear failure instead of a silent hang or crash.

---

## License

Use it however you like; I’m not licensing it in any special way.
