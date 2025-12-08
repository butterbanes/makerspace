# Makefile for Makerspace Class unit tests.
CXX=clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 \
           -I/usr/local/include \
           -I../../../../src/libs/witty/include \
           -I../../../../src/view/view \
           -I../../../../src/model/include
SRCS=main.cpp Makerspace.cpp makerspace_unit_tests.cpp userView.cpp \
     ../../../src/model/lib/user.cpp \
     ../../../src/model/lib/certification.cpp \
     ../../../src/model/lib/database.cpp \
     ../../../src/model/lib/authSession.cpp \
     ../../../src/view/view/adminView.cpp \
     ../../../src/view/authWidget.cpp \
     ../../../src/view/registrationWidget.cpp \
     ../../../src/view/userDetailsModel.cpp

OBJS=main.o Makerspace.o makerspace_unit_tests.o userView.o user.o certification.o database.o authSession.o adminView.o authWidget.o registrationWidget.o userDetailsModel.o
PROG=utest
LDFLAGS  = -L/usr/local/lib -lgtest -pthread \
           -L../../../../src/libs/witty/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

Makerspace.o: ../../../../src/view/Makerspace.h ../../../../src/view/Makerspace.cpp
userView.o: ../../../../src/view/view/userView.h ../../../../src/view/view/userView.cpp
adminView.o: ../../../../src/view/view/adminView.h ../../../../src/view/view/adminView.cpp
authSession.o: ../../../../src/model/include/authSession.h ../../../../src/model/lib/authSession.cpp
database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp
user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp
authWidget.o: ../../../../src/view/authWidget.h ../../../../src/view/authWidget.cpp
registrationWidget.o: ../../../../src/view/registrationWidget.h ../../../../src/view/registrationWidget.cpp
userDetailsModel.o: ../../../../src/view/userDetailsModel.h ../../../../src/view/userDetailsModel.cpp
certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp
makerspace_unit_tests.o: makerspace_unit_tests.h makerspace_unit_tests.cpp

clean: 
	@rm -f utest ${OBJS} *.core makerspace.db makerspace.db-shm makerspace.db-wal
