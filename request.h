#ifndef REQUEST_H_
#define REQUEST_H_

#include"server.h"
#include"FileLoader.h"
#include"contentType.h"
#include"imgEffect.h"

void handleRequest(const char* request, const char* method, int client_fd, char* path, uint32_t ip);
void handleGetRequest(int client_fd, char* path, uint32_t ip);
void handlePostRequest(const char* request, int client_fd, char* path, uint32_t ip);

#endif