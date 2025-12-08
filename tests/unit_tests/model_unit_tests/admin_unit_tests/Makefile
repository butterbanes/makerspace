# Makefile for Admin Class unit tests.

CXX = clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 -I/usr/local/include
PROG=utest
WT_DIR = ../../../../src/libs/witty
LDFLAGS = -L/usr/local/lib \
           -lgtest -lgtest_main \
           -lwtdbosqlite3 -lwtdbo -lwthttp -lwt
SRCS = main.cpp \
        admin_unit_tests.cpp \
        ../../../../src/model/lib/admin.cpp \
        ../../../../src/model/lib/certification.cpp \
        ../../../../src/model/lib/user.cpp \
        ../../../../src/model/lib/database.cpp

OBJS = $(SRCS:.cpp=.o)

# -------------------------------
# BSD-MAKE COMPATIBLE BUILD RULES
# -------------------------------

.SUFFIXES: .cpp .o

VPATH = ../../../src/model/lib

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
