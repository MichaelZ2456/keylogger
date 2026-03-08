CC = gcc
CFLAGS = -Wall -Wextra -O2

all: rsa_keylogger.exe decrypt_rsa.exe

rsa_keylogger.exe: main.c rsa.c
	$(CC) $(CFLAGS) main.c rsa.c -o rsa_keylogger.exe -mconsole

decrypt_rsa.exe: decrypt_rsa.c rsa.c
	$(CC) $(CFLAGS) decrypt_rsa.c rsa.c -o decrypt_rsa.exe -mconsole

clean:
	del *.exe *.txt

.PHONY: all clean