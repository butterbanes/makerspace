CXX      = clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 \
           -I/usr/local/include \
           -I../../../../src/libs/witty/include \
           -I../../../../src/view \
           -I../../../../src/model/include

LDFLAGS  = -L/usr/local/lib -lgtest -pthread \
           -L../../../../src/libs/witty/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

SRCS_TEST = main.cpp registWidget_unit_test.cpp

SRCS_APP  = ../../../../src/view/registrationWidget.cpp \
            ../../../../src/view/userDetailsModel.cpp \
            ../../../../src/model/lib/authSession.cpp \
            ../../../../src/model/lib/database.cpp \
            ../../../../src/model/lib/user.cpp \
            ../../../../src/model/lib/certification.cpp

OBJS = main.o registWidget_unit_test.o \
       registrationWidget.o userDetailsModel.o \
       authSession.o database.o user.o certification.o

.PHONY: all clean run

all: registrationwidget_tests

registrationwidget_tests: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)


main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

registWidget_unit_test.o: registWidget_unit_test.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


registrationWidget.o: ../../../../src/view/registrationWidget.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

userDetailsModel.o: ../../../../src/view/userDetailsModel.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

authSession.o: ../../../../src/model/lib/authSession.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

database.o: ../../../../src/model/lib/database.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

user.o: ../../../../src/model/lib/user.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

certification.o: ../../../../src/model/lib/certification.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o registrationwidget_tests

run: registrationwidget_tests
	./registrationwidget_tests


