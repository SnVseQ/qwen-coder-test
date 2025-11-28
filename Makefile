CC = x86_64-w64-mingw32-gcc
CFLAGS = -Wall -Wextra -std=c99 -D_WIN32_WINNT=0x0600
LDFLAGS = -lntdll -lkernel32 -luser32 -ladvapi32 -lpsapi

TARGET = fileless_injection
SOURCE = fileless_injection.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET).exe $(SOURCE) $(LDFLAGS)

clean:
	rm -f $(TARGET).exe

.PHONY: all clean