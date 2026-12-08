CXX = gcc -std=gnu11 -g
WARNINGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
PATH_PWD = ${shell pwd}
HEADERS_GLOBAL = -I${PATH_HOME}/utils
SOURCE_GLOBAL = ${wildcard ./utils/*.c}

.PHONY: build-client run-client build-server run-server

# --------------------------------------- #
# Source files and headers for TCP Client #
# --------------------------------------- #
HEADERS_TCP_CLIENT = ${HEADERS_GLOBAL} -I${PATH_PWD}/tcp_client/display -I${PATH_PWD}/tcp_client/chat
SOURCE_TCP_CLIENT = ${SOURCE_GLOBAL} ${wildcard ./tcp_client/display/*.c} ${wildcard ./tcp_client/chat/*.c}
build-client:
	${CXX} ${WARNINGS} ${HEADERS_TCP_CLIENT} ./tcp_client/main.c ${SOURCE_TCP_CLIENT} -o ./build/tcp_client
run-client: build-client
	clear
	valgrind --leak-check=full --leak-resolution=high --track-origins=yes -s ./build/tcp_client

# ---------------------------------------- #
# Source files and headers for TCP server. #
# ---------------------------------------- #
HEADERS_TCP_SERVER = ${HEADERS_GLOBAL} -I${PATH_PWD}/tcp_server/socket -I${PATH_PWD}/tcp_server/chat -I${PATH_PWD}/display
SOURCE_TCP_SERVER = ${SOURCE_GLOBAL} ${wildcard ./tcp_server/socket/*.c} ${wildcard ./tcp_server/chat/*.c} ${wildcard ./tcp_server/display/*.c}
build-server:
	${CXX} ${WARNINGS} ${HEADERS_TCP_SERVER} ./tcp_server/main.c ${SOURCE_TCP_SERVER} -o ./build/tcp_server
run-server: build-server
	valgrind --leak-check=full --leak-resolution=high --track-origins=yes -s ./build/tcp_server
