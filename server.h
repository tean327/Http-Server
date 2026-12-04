#ifndef SERVER_H_
#define SERVER_H_

#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
#include"ipv4.h"

int createServerSocket(int port);
int acceptClient(int server_fd, uint32_t *ip);
int isClientAllowed(uint32_t ip);
void sendResponse(int fd, int code, const char *status, const char* contentType, const void *body, size_t size);
void readRequest(int fd, char buff[]);
int parseRequest(const char *req, char *method, char *path);
int parsePostRequest(const char* req, char** data);
int isAdmin(uint32_t ip);
char* getFileExtension(char* fileName);
int isPathValid(char* path);

#endif