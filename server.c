#include"server.h"

/// @brief create the server socket on a specific port
/// @param port the port on which you want to listen 
/// @return the server file descriptor if the server as been created, -1 instead
int createServerSocket(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;

    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if(bind(fd, (struct sockaddr*)&addr, sizeof(addr)) != 0 || listen(fd, 10) != 0)
    {
        close(fd);
        return -1;
    }

    return fd;
}

/// @brief accept the client into the server in order to get his info (the client file descriptor)
/// @param server_fd the server file descriptor
/// @param ip the client ip
/// @return the client file descriptor
int acceptClient(int server_fd, uint32_t *ip)
{
    struct sockaddr_in client;
    socklen_t len = sizeof(client);

    int fd = accept(server_fd, (struct sockaddr*)&client, &len);
    if (fd >= 0)
        *ip = swapIpv4(client.sin_addr.s_addr);

    return fd;
}

/// @brief Check if a client is allowed to enter the serveur based on his ip (if the ip is from this machine or it is a private ip)
/// @param ip the client ip
/// @return 1 if he can enter the server, 0 instead
int isClientAllowed(uint32_t ip)
{
    return is_in_subnet(ip, ipv4_pack(127,0,0,0), mask_from_prefix(8))
        || is_private(ip);
}

/// @brief This function is used to send an http response to the user. It works for all content type 
/// @param fd the client file descriptor
/// @param code the status code (200, 404, 03, 500...)
/// @param status the status itself (ex: File not found)
/// @param contentType the type of data you want to send to the user (c.f: ContentType.h)
/// @param body the data you want to send to ther user
/// @param size the number of char the data you send have
void sendResponse(int fd, int code, const char *status, const char* contentType, const void *body, size_t size)
{
    char header[256];
    int lenHeader =  snprintf(header, 256,"HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n", code, status, contentType, size);
    send(fd, header, lenHeader, 0);
    send(fd, body, size, 0);
}

/// @brief read the request and store it into a str
/// @param fd the client file descriptor
/// @param buff the buff where you want to store the request
void readRequest(int fd, char buff[])
{
    recv(fd,buff, 2048, 0);
}

/// @brief Parse a request to get the request method and the path of the request
/// @param req the request
/// @param method where to store the method
/// @param path where to store the path
/// @return returns 1 if both method and path has been found and 0 instead
int parseRequest(const char *req, char *method, char *path)
{
    return sscanf(req, "%7s %255s", method, path) == 2;
}

/// @brief This function is used to get the actual request of a user without all the http header
/// @param req the request
/// @param data a pointer to where you want to store the actual request
/// @return returns 1 if the actual request has been find and 0 if not
int parsePostRequest(const char* req, char** data)
{
    int length = strlen(req);
    int decallage = 0;

    int i = 0;
    while(i < length && (req[i] != '\r' || req[i+1] != '\n' || req[i+2] != '\r' || req[i+3] != '\n'))
    {
        i++;
        decallage++;
    }

    *data = (char*)req + decallage+4; //+4 pour éivter \n\r\n\r
    return i < length; //Si i est superieur ou equal a length cela veut dire qu'on a parcouru tout le str et que ducoup on a pas trouver le contenu
}

/// @brief Checks if the ip of the requester is inside this machine ip
/// @param ip the ip of the requester
/// @return returns one if the ip is admin and 0 if not
int isAdmin(uint32_t ip)
{
    return is_in_subnet(ip, ipv4_pack(127,0,0,0), mask_from_prefix(8));
}

/// @brief Checks if a file contains '..' if so the path is not valid. I do this in order for someone to not be able to acces my OS files (or other personnal one)
/// @param path The path where the request was done
/// @return returns 1 if the path is good. And 0 is it contains '..'
int isPathValid(char* path)
{
    int i = 0;
    while(path[i] != '\0')
    {
        if(path[i] == '.' && path[i+1] == '.')
            return 0;
        i++;
    }
    return 1;
}

/// @brief Get the file extension of a fileName. This func is used in order to know what will be the content-type sent as a response by the server
/// @param fileName The filename
/// @return An str of the file extension (ex: .bmp, .html, .c etc)
char* getFileExtension(char* fileName)
{
    int decallage = 0;
    while(fileName[decallage] != '.' && fileName[decallage] != '\0')
        decallage++;

    return fileName + decallage;
}