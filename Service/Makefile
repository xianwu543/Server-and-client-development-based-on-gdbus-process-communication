CFLAGS_DEBUG = -Wall -g -std=c++11 `pkg-config --cflags gio-2.0` -fPIC
CFLAGS_RELEASE = -Wall -O2 -s -std=c++11 `pkg-config --cflags gio-2.0` -fPIC

LIBS = `pkg-config --libs gio-2.0` -lssl -lcrypto

all: server_debug server_release libtraining_debug libtraining_release

server_debug: src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp
	mkdir -p bin
	g++ $(CFLAGS_DEBUG) -Iinclude -o bin/server_debug src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp $(LIBS)

server_release: src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp
	mkdir -p bin
	g++ $(CFLAGS_RELEASE) -Iinclude -o bin/server_release src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp $(LIBS)

libtraining_debug: src/SharedMemory.cpp
	mkdir -p bin
	cp include/ITestService.h bin/
	cp include/ITestListener.h bin/
	g++ $(CFLAGS_DEBUG) -shared -Iinclude -o bin/libtraining_debug.so src/SharedMemory.cpp $(LIBS)

libtraining_release: src/SharedMemory.cpp
	mkdir -p bin
	cp include/ITestService.h bin/
	cp include/ITestListener.h bin/
	g++ $(CFLAGS_RELEASE) -shared -Iinclude -o bin/libtraining.so src/SharedMemory.cpp $(LIBS)

clean:
	rm -rf bin
