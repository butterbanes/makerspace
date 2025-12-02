# makefile for witty hello world
PROG=app
PORT=8080
SRCS=main.cpp Makerspace.cpp userView.cpp 
OBJS=${SRCS:S/cpp$/o/g}
CXXFLAGS=-Wall -std=c++20  -I/usr/local/include -I${.CURDIR}/view
LDFLAGS=-L/usr/local/lib -lwt -lwthttp

.PHONY: all clean start stop

all: ${PROG}

${PROG}: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

Makerspace.o: Makerspace.h Makerspace.cpp
userView.o: view/userView.h view/userView.cpp

clean: 
	@rm -f ${PROG} ${OBJS} *.core

start: ${PROG}
	./${PROG} --docroot . --http-address 0.0.0.0 --http-port ${PORT} &

stop: 
	@pkill ${PROG}
