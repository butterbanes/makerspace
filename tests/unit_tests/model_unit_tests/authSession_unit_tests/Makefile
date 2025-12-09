# Makefile for AuthSession Class unit tests.
CXX=$(shell which clang++)
CXXFLAGS=-Wall -Wextra -g -std=c++17
PROG=utest
SRCS=main.cpp ../../../../src/model/lib/authSession.cpp authSession_unit_tests.cpp \
	../../../../src/model/lib/database.cpp \
	../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/certification.cpp
OBJS=main.o authSession.o authSession_unit_tests.o database.o user.o certification.o
GTEST_DIR = /usr/local
WT_DIR = ../../../../src/libs/witty
CXXFLAGS = -Wall -Wextra -g -std=c++17 -I/usr/local/include
LDFLAGS = -L/usr/local/lib \
           -lgtest -lgtest_main \
           -lwtdbosqlite3 -lwtdbo -lwthttp -lwt

# -------------------------------
# BSD-MAKE COMPATIBLE BUILD RULES
# -------------------------------

.SUFFIXES: .cpp .o

VPATH = ../../../../src/model/lib

.cpp.o:
	$(CXX) $(CXXFLAGS) -Oz -Os -c $< -o $@

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} $(CXXFLAGS) -Oz -Os -o $@ ${OBJS} ${LDFLAGS}

run: utest
	PATH=${WT_DIR}/bin:$$PATH ./utest

clean:
	@rm -f *.o
	@rm -f ${PROG}
