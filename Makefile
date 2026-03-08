# TLS Client - Makefile
# Build: make
# Clean: make clean

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2
LDFLAGS = -lssl -lcrypto

TARGET = tls_client
SRC    = tls_client.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)
