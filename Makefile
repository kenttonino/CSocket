CXX = gcc -std=gnu11
WARNINGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
PATH_PWD = ${shell pwd}

.PHONY: build-client run-client build-server run-server

# --------------------------------------- #
# Source files and headers for TCP Client #
# --------------------------------------- #
build-client:
	${CXX} ${WARNINGS} ./tcp_client/main.c -o ./build/tcp_client
run-client: build-client
	./build/tcp_client

# ---------------------------------------- #
# Source files and headers for TCP server. #
# ---------------------------------------- #
HEADERS_TCP_SERVER = -I${PATH_HOME}/tcp_server/utils -I${PATH_PWD}/tcp_server/socket -I${PATH_CWD}/tcp_server/chat
SOURCE_TCP_SERVER = ${wildcard ./tcp_server/utils/*.c} ${wildcard ./tcp_server/socket/*.c} ${wildcard ./tcp_server/chat/*.c}
build-server:
	${CXX} ${WARNINGS} ${HEADERS_TCP_SERVER} ./tcp_server/main.c ${SOURCE_TCP_SERVER} -o ./build/tcp_server
run-server: build-server
	./build/tcp_server
