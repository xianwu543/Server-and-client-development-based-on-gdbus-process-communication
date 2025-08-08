all: service client

service:
	cd Service && make

client:
	cd Client && make

clean:
	cd Service && make clean
	cd Client && make clean