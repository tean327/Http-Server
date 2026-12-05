#ifndef REQUEST_H_
#define REQUEST_H_

#include"server.h"
#include"FileLoader.h"
#include"contentType.h"
#include"imgEffect.h"

/// @brief this function is used to redirect on a function to handle the request based on the request method
/// @param request the full request
/// @param method the request method
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip address (ipv4)
void handleRequest(const char* request, const char* method, int client_fd, char* path, uint32_t ip);

/// @brief handle the get request
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip
void handleGetRequest(int client_fd, char* path, uint32_t ip);

/// @brief handle the post request
/// @param request the full request
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip address
void handlePostRequest(const char* request, int client_fd, char* path, uint32_t ip);

#endif