CC = gcc
CFLAGS = -Wall -O3
LIBS = $(shell pkg-config --libs --cflags libcurl)
SRCS = main.c responseparse.c curlaux.c cvector.c
OBJS = $(SRCS:.c=.o)
TARGET = ccrawl

all: $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm $(OBJS) $(TARGET)