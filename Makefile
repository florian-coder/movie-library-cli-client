build:
	g++ client.cpp requests.cpp helper.cpp buffer.cpp -o client
	
run:
	./client

clean:
	rm client