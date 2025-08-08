CFLAGS_DEBUG = -Wall -g -std=c++11 `pkg-config --cflags gio-2.0`
CFLAGS_RELEASE = -Wall -O2 -s -std=c++11 `pkg-config --cflags gio-2.0`

LIBS = `pkg-config --libs gio-2.0` -L../Service/bin -ltraining

all: client_debug client_release test_client

client_debug: src/TestClient.cpp ../Service/bin/libtraining_debug.so
	mkdir -p bin
	g++ $(CFLAGS_DEBUG) -I../Service/include -o bin/client_debug src/TestClient.cpp -L../Service/bin -ltraining_debug `pkg-config --libs gio-2.0`
	
client_release: src/TestClient.cpp ../Service/bin/libtraining.so
	mkdir -p bin
	g++ $(CFLAGS_RELEASE) -I../Service/include -o bin/client_release src/TestClient.cpp $(LIBS)

test_client: src/test_client.cpp ../Service/bin/libtraining.so
	mkdir -p bin
	g++ $(CFLAGS_RELEASE) -I../Service/include -o bin/test_client src/test_client.cpp $(LIBS)

clean:
	rm -rf bin
# export LD_LIBRARY_PATH=/home/zxw/project/Service/bin:$LD_LIBRARY_PATH
