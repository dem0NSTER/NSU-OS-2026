all: server client

server: server.c
	cc -o server server.c -lsocket -lnsl

client: client.c
	cc -o client client.c -lsocket -lnsl

clean:
	rm -f server client
