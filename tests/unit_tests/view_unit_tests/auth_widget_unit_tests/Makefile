# Makefile for AuthWidget Class unit tests.
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17

SRCS=main.cpp \
     auth_widget_unit_tests.cpp \
     ../../../../src/view/authWidget.cpp \
     ../../../../src/view/registrationWidget.cpp \
     ../../../../src/view/userDetailsModel.cpp \
     ../../../../src/view/Makerspace.cpp \
     ../../../../src/view/view/adminView.cpp \
     ../../../../src/view/view/userView.cpp \
     ../../../../src/model/lib/authSession.cpp \
     ../../../../src/model/lib/admin.cpp \
     ../../../../src/model/lib/certification.cpp \
     ../../../../src/model/lib/user.cpp \
     ../../../../src/model/lib/database.cpp

OBJS=main.o \
     auth_widget_unit_tests.o \
     authWidget.o \
     registrationWidget.o \
     userDetailsModel.o \
     Makerspace.o \
     adminView.o \
     userView.o \
     authSession.o \
     admin.o \
     certification.o \
     user.o \
     database.o

GTEST_DIR = /usr/local
WT_DIR = ../../../../src/libs/witty

CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include \
           -I../../../../src/model/include \
           -I../../../../src/view \
           -I../../../../src/view/view	

LDFLAGS=-L${GTEST_DIR}/lib -lgtest \
        -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

.PHONY: all clean
all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

authWidget.o: ../../../../src/view/authWidget.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

registrationWidget.o: ../../../../src/view/registrationWidget.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

userDetailsModel.o: ../../../../src/view/userDetailsModel.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

Makerspace.o: ../../../../src/view/Makerspace.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

adminView.o: ../../../../src/view/view/adminView.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

userView.o: ../../../../src/view/view/userView.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

authSession.o: ../../../../src/model/lib/authSession.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

admin.o: ../../../../src/model/lib/admin.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

certification.o: ../../../../src/model/lib/certification.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

user.o: ../../../../src/model/lib/user.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

database.o: ../../../../src/model/lib/database.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

auth_widget_unit_tests.o: auth_widget_unit_tests.cpp auth_widget_unit_tests.h

clean:
	rm -f *.o utest

