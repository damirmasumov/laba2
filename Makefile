CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I.
TARGET_APP = lab2_app
TARGET_TEST = lab2_test

all: $(TARGET_APP) $(TARGET_TEST)

$(TARGET_APP): main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET_APP) main.cpp -lws2_32

$(TARGET_TEST): tests/test_main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET_TEST) tests/test_main.cpp

run: $(TARGET_APP)
	./$(TARGET_APP)

test: $(TARGET_TEST)
	./$(TARGET_TEST)

clean:
	rm -f $(TARGET_APP) $(TARGET_TEST)