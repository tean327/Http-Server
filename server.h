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

/// @brief create the server socket on a specific port
/// @param port the port on which you want to listen 
/// @return the server file descriptor if the server as been created, -1 instead
int createServerSocket(int port);

/// @brief accept the client into the server in order to get his info (the client file descriptor)
/// @param server_fd the server file descriptor
/// @param ip the client ip
/// @return the client file descriptor
int acceptClient(int server_fd, uint32_t *ip);

/// @brief Check if a client is allowed to enter the serveur based on his ip (if the ip is from this machine or it is a private ip)
/// @param ip the client ip
/// @return 1 if he can enter the server, 0 instead
int isClientAllowed(uint32_t ip);

/// @brief This function is used to send an http response to the user. It works for all content type 
/// @param fd the client file descriptor
/// @param code the status code (200, 404, 03, 500...)
/// @param status the status itself (ex: File not found)
/// @param contentType the type of data you want to send to the user (c.f: ContentType.h)
/// @param body the data you want to send to ther user
/// @param size the number of char the data you send have
void sendResponse(int fd, int code, const char *status, const char* contentType, const void *body, size_t size);

/// @brief read the request and store it into a str
/// @param fd the client file descriptor
/// @param buff the buff where you want to store the request
void readRequest(int fd, char buff[]);

/// @brief Parse a request to get the request method and the path of the request
/// @param req the request
/// @param method where to store the method
/// @param path where to store the path
/// @return returns 1 if both method and path has been found and 0 instead
int parseRequest(const char *req, char *method, char *path);

/// @brief This function is used to get the actual request of a user without all the http header
/// @param req the request
/// @param data a pointer to where you want to store the actual request
/// @return returns 1 if the actual request has been find and 0 if not
int parsePostRequest(const char* req, char** data);

/// @brief Checks if the ip of the requester is inside this machine ip
/// @param ip the ip of the requester
/// @return returns one if the ip is admin and 0 if not
int isAdmin(uint32_t ip);


/// @brief Get the file extension of a fileName. This func is used in order to know what will be the content-type sent as a response by the server
/// @param fileName The filename
/// @return An str of the file extension (ex: .bmp, .html, .c etc)
char* getFileExtension(char* fileName);

/// @brief Checks if a file contains '..' if so the path is not valid. I do this in order for someone to not be able to acces my OS files (or other personnal one)
/// @param path The path where the request was done
/// @return returns 1 if the path is good. And 0 is it contains '..'
int isPathValid(char* path);

#endif