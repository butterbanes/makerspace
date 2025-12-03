# makefile for witty hello world
PROG=app.exe
PORT=8080
SRCS=main.cpp Makerspace.cpp view/userView.cpp view/adminView.cpp authWidget.cpp registrationWidget.cpp userDetailsModel.cpp ../model/lib/database.cpp ../model/lib/user.cpp ../model/lib/admin.cpp ../model/lib/certification.cpp ../model/lib/authSession.cpp
OBJS=$(SRCS:.cpp=.o)
CXX=clang++
CXXFLAGS=-Wall -std=c++20  -I../libs/witty/include -I./view -I../model/include -D_WIN32_WINNT=0x0601
LDFLAGS=-L../libs/witty/lib -lwt -lwthttp -lwtdbo -lwtdbosqlite3

.PHONY: all clean start stop

all: ${PROG}

${PROG}: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

%.o: %.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

Makerspace.o: Makerspace.h Makerspace.cpp
view/userView.o: view/userView.h view/userView.cpp
view/adminView.o: view/adminView.h view/adminView.cpp
authWidget.o: authWidget.h authWidget.cpp registrationWidget.h
registrationWidget.o: registrationWidget.h registrationWidget.cpp userDetailsModel.h
userDetailsModel.o: userDetailsModel.h userDetailsModel.cpp
../model/lib/database.o: ../model/include/database.h ../model/lib/database.cpp
../model/lib/user.o: ../model/include/user.h ../model/lib/user.cpp
../model/lib/admin.o: ../model/include/admin.h ../model/lib/admin.cpp
../model/lib/certification.o: ../model/include/certification.h ../model/lib/certification.cpp
../model/lib/authSession.o: ../model/include/authSession.h ../model/lib/authSession.cpp

clean:
	-$(RM) ${PROG} ${OBJS}

start: ${PROG}
	./${PROG} --docroot . --http-address 0.0.0.0 --http-port ${PORT}

stop: 
	@pkill ${PROG}

