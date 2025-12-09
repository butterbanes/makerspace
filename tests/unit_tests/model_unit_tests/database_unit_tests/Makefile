# Makefile for Database Class unit tests.
CXX=$(shell which clang++)
CXXFLAGS=-Wall -Wextra -g -std=c++17
PROG=utest
SRCS=main.cpp ../../../../src/model/lib/database.cpp database_unit_tests.cpp \
	../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/certification.cpp
OBJS=main.o database.o database_unit_tests.o user.o certification.o
GTEST_DIR = /usr/local
WT_DIR = ../../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include -I../../../../src/model/include
LDFLAGS=-L${GTEST_DIR}/lib -lgtest -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp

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
