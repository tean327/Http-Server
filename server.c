#include"server.h"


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

int acceptClient(int server_fd, uint32_t *ip)
{
    struct sockaddr_in client;
    socklen_t len = sizeof(client);

    int fd = accept(server_fd, (struct sockaddr*)&client, &len);
    if (fd >= 0)
        *ip = swapIpv4(client.sin_addr.s_addr);

    return fd;
}

int isClientAllowed(uint32_t ip)
{
    return is_in_subnet(ip, ipv4_pack(127,0,0,0), mask_from_prefix(8))
        || is_private(ip);
}

void sendResponse(int fd, int code, const char *status, const char* contentType, const void *body, size_t size)
{
    char header[256];
    int lenHeader =  snprintf(header, 256,"HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n", code, status, contentType, size);
    send(fd, header, lenHeader, 0);
    send(fd, body, size, 0);
}

void readRequest(int fd, char buff[])
{
    recv(fd,buff, 2048, 0);
}

int parseRequest(const char *req, char *method, char *path)
{
    return sscanf(req, "%7s %255s", method, path) == 2;
}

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

int isAdmin(uint32_t ip)
{
    return is_in_subnet(ip, ipv4_pack(127,0,0,0), mask_from_prefix(8));
}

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

char* getFileExtension(char* fileName)
{
    int decallage = 0;
    while(fileName[decallage] != '.' && fileName[decallage] != '\0')
        decallage++;

    return fileName + decallage;
}