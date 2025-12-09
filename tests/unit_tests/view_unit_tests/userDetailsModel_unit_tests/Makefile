# Makefile for UserDetailsModel Class unit tests.
CXX=clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 \
           -I/usr/local/include \
           -I../../../../src/libs/witty/include \
           -I../../../../src/view/view \
           -I../../../../src/model/include
SRCS=main.cpp ../../../../src/view/userDetailsModel.cpp userDetailsModel_unit_tests.cpp \
	../../../../src/model/lib/authSession.cpp ../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/database.cpp ../../../../src/model/lib/certification.cpp
OBJS=main.o userDetailsModel.o userDetailsModel_unit_tests.o authSession.o user.o database.o certification.o
LDFLAGS  = -L/usr/local/lib -lgtest -pthread \
           -L../../../../src/libs/witty/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

userDetailsModel_unit_tests.o: userDetailsModel_unit_tests.h userDetailsModel_unit_tests.cpp
userDetailsModel.o: ../../../../src/view/userDetailsModel.h ../../../../src/view/userDetailsModel.cpp
user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp
authSession.o: ../../../../src/model/include/authSession.h ../../../../src/model/lib/authSession.cpp
database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp
certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp

clean: 
	@rm -f utest ${OBJS} *.core
