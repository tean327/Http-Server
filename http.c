#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
#include"ipv4.h"
#include"FileLoader.h"
#include"contentType.h"

#define PORT 8080

int createServerSocket(int port);
int acceptClient(int server_fd, uint32_t *ip);
int isClientAllowed(uint32_t ip);
void sendResponse(int fd, int code, const char *status, const char* contentType, const void *body, size_t size);
void sendImage(int fd, int code, const char *status, const Image* img);
void sendHTML(int fd, int code, const char *status, const char* body);
void readRequest(int fd, char buff[]);
int parseRequest(const char *req, char *method, char *path);
int isAdmin(uint32_t ip);

void handleRequest(int client_fd, char* path, uint32_t ip);

int main(void)
{
    int server_fd = createServerSocket(PORT);
    if (server_fd < 0)
    {
        printf("createServerSocket failed\n");
        return 1;
    }
    printf("Listening on port %d ...\n", PORT);

    while(1)
    {
        printf("===================================================================\n");
        uint32_t ip = 0;
        int client_fd = acceptClient(server_fd, &ip);   // blocks here until a client connects
        if (client_fd < 0)
        {
            printf("acceptClient failed\n");
        }
        else
        {
            char buf[16];
            ipv4_to_string(ip, buf);

            if(!isClientAllowed(ip))
            {
                printf("%s REFUSED\n", buf);
                sendResponse(client_fd, 403, "Forbidden", TEXT, "403 Forbidden\n", 15);
            }
            else 
            {
                char method[8]; // GET, QUERY, HEAD, POST, PUT, DELETE, OPTIONS, TRACE or PATCH   
                char path[256];
                char request[2048];

                readRequest(client_fd, request);

                if(!parseRequest(request, method, path))
                    sendResponse(client_fd, 400, "Bad Request", TEXT,"400 Bad Request\n", 16);
                else
                {    
                    printf("[%s] %s %s\n", buf, method, path);
                    printf("client: %s (0x%x)\n", buf, ip);
                    
                    handleRequest(client_fd, path, ip);
                }
            }
            close(client_fd);
        }
    }
    close(server_fd);
    return 0;
}

void handleRequest(int client_fd, char* path, uint32_t ip)
{
    char firstPartPath[50];

    sscanf(path, "/%255[^/]", firstPartPath);

    if (strcmp(path, "/admin") == 0)
    {
        if (isAdmin(ip))
            sendResponse(client_fd, 200, "OK", TEXT, "Admin panel\n", 12);
        else
            sendResponse(client_fd, 403, "Forbidden", TEXT, "403 Admin is local only\n", 24);
    }
    else if(strcmp(path, "/img") == 0)
    {
        Image* img = loadBMP("img/PhotoAnniv2013.bmp");
        if(!img)
        {
            sendResponse(client_fd, 500, "Internal Server Error", TEXT, "500 Internal Server Error\n", 26);
        }
        else
        {
            sendResponse(client_fd, 200, "OK", BMP, img->data, img->fileSize);
            sendImage(client_fd, 200, "OK", img);
            free(img->data);
            free(img);
        }
    }
    else if(strcmp(firstPartPath, "img") == 0)
    {
        char *pathSansSlash = path + 1;
        Image* img = loadBMP(pathSansSlash);
        if(!img)
        {
            sendResponse(client_fd, 500, "Internal Server Error", TEXT, "500 Internal Server Error\n", 26);
        }
        else
        {
            sendResponse(client_fd, 200, "OK", BMP, img->data, img->fileSize);
            sendImage(client_fd, 200, "OK", img);
            free(img->data);
            free(img);
        }
    }
    else if(strcmp(path, "/html") == 0)
    {
        const char *page =  "<!DOCTYPE html>\n"
                            "<html>\n"
                            "<head>\n"
                            "  <meta charset=\"utf-8\">\n"
                            "  <title>My C server</title>\n"
                            "  <link rel=\"stylesheet\" href=\"/style.css\">\n"
                            "</head>\n"
                            "<body>\n"
                            "  <h1 class=\"center\">Hello from my C server !</h1>\n"
                            "  <img src=\"/img\" class=\"center\">\n"
                            "</body>\n"
                            "</html>\n";

        sendResponse(client_fd, 200, "OK", HTML, page, strlen(page));
    }
    else if(strcmp(path, "/style.css") == 0)
    {
        const char *css =  "body { background-color: black; }\n"
                            "h1 { color: lightgrey; font-size: 4em;}\n"
                            ".center { display: block; margin-left: auto; margin-right: auto; width: 50%;}\n";

        sendResponse(client_fd, 200, "OK", CSS, css, strlen(css));
    }
    else 
        sendResponse(client_fd, 200, "OK", TEXT, "Hello from my C server !\n", 25);
}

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

void sendImage(int fd, int code, const char *status, const Image* img)
{
    char header[256];
    int lenHeader =  snprintf(header, 256,"HTTP/1.1 %d %s\r\nContent-Type: image/bmp\r\nContent-Length: %d\r\nConnection: close\r\n\r\n", code, status, img->fileSize);
    send(fd, header, lenHeader, 0);
    send(fd, img->data, img->fileSize, 0);
}

void sendHTML(int fd, int code, const char *status, const char* body)
{
    char header[256];
    int lenHeader =  snprintf(header, 256,"HTTP/1.1 %d %s\r\nContent-Type: text/html\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n", code, status, strlen(body));
    send(fd, header, lenHeader, 0);
    send(fd, body, strlen(body), 0);
}

void readRequest(int fd, char buff[])
{
    recv(fd,buff, 2048, 0);
}

int parseRequest(const char *req, char *method, char *path)
{
    return sscanf(req, "%7s %255s", method, path) == 2;
}

int isAdmin(uint32_t ip)
{
    return is_in_subnet(ip, ipv4_pack(127,0,0,0), mask_from_prefix(8));
}