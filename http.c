#include"request.h"

#define PORT 8080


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
                    
                    handleRequest(request, method, client_fd, path, ip);
                }
            }
            close(client_fd);
        }
    }
    close(server_fd);
    return 0;
}