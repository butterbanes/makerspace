# Makefile for Admin Class unit tests.
CXX=$(shell which clang++)
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp ../../../../src/model/lib/admin.cpp admin_unit_tests.cpp \
	../../../../src/model/lib/certification.cpp \
	../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/database.cpp
OBJS=${SRCS:.cpp=.o}
GTEST_DIR = $(shell which gtest) 
WT_DIR = ../../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include -I../../../../src/model/include
LDFLAGS=-L${GTEST_DIR}/lib -lgtest -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp 

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

run: utest
	@echo "Running admin tests with Wt DLLs..."
	PATH=${WT_DIR}/bin:$$PATH ./utest

admin.o: ../../../src/model/lib/admin.cpp ../../../src/model/include/admin.h

clean:
	@rm -f ./utest ${OBJS}
