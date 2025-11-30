main: source/server.c
	gcc -g -Wall -Werror -I include source/server.c source/http.c -o server
