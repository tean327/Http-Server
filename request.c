#include"request.h"

/// @brief this function is used to redirect on a function to handle the request based on the request method
/// @param request the full request
/// @param method the request method
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip address (ipv4)
void handleRequest(const char* request, const char* method, int client_fd, char* path, uint32_t ip)
{
    if(strcmp("GET", method) == 0)
        handleGetRequest(client_fd, path, ip);
    else if(strcmp("POST", method) == 0)
        handlePostRequest(request, client_fd, path, ip);
}

/// @brief handle the get request
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip
void handleGetRequest(int client_fd, char* path, uint32_t ip)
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
                            "  <form action=\"/img/PhotoAnniv2013.bmp\" method=\"POST\"><input type=\"submit\" name=\"effect\" value=\"BLUR\" class=\"center\"></form>\n"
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
    else if(strcmp(firstPartPath, "serveur") == 0)
    {
        char fullPath[150] = "/home/etan-grimault";
        strcat(fullPath, path);
        if(!isPathValid(fullPath) && !isAdmin(ip))
        {
            sendResponse(client_fd, 403, "Forbidden", TEXT, "403 Path only accessible by admin\n", 24);
            
        }
        else
        {
            char* ext = getFileExtension(path);
            if(strcmp(ext, ".bmp") == 0)
            {
                Image* img = loadBMP(fullPath);
                if(!img)
                {
                    sendResponse(client_fd, 500, "Internal Server Error", TEXT, "500 Internal Server Error\n", 26);
                }
                else
                {
                    sendResponse(client_fd, 200, "OK", BMP, img->data, img->fileSize);
                    free(img->data);
                    free(img);
                }
            }
            else
            {
                printf("%s\n", fullPath);
                GenericFile* txt = loadGenericFile(fullPath);
                if(!txt)
                {
                    sendResponse(client_fd, 500, "Internal Server Error", TEXT, "500 Internal Server Error\n", 26);
                }
                else
                {
                    sendResponse(client_fd, 200, "OK", TEXT, txt->data, txt->fileSize);
                    free(txt->data);
                    free(txt);
                }
            }
        }
    }
    else 
        sendResponse(client_fd, 200, "OK", TEXT, "Hello from my C server !\n", 25);
}

/// @brief handle the post request
/// @param request the full request
/// @param client_fd the client file descriptor
/// @param path the path of the request
/// @param ip the client ip address
void handlePostRequest(const char* request, int client_fd, char* path, uint32_t ip)
{
    char *receivedData = NULL;
    if(parsePostRequest(request, &receivedData))
    {
        int decal = strlen(strstr(receivedData, "=")) + 2;
        if(decal)
            receivedData = receivedData+decal;

        if(strcmp(receivedData, "EMPTY HELLO") == 0)
        {
            emptyFile("/home/etan-grimault/serveur/hello");
        }
        else if(strcmp(receivedData, "BLUR") == 0)
        {
            if(strcmp(getFileExtension(path), ".bmp") == 0)
            {
                printf("helo\n");
                Image* img = loadBMP(path+1); //+1 pour enlever le '/' du début
                if(!img)
                    sendResponse(client_fd, 500, "Internal Server Error", TEXT, "500 Internal Server Error\n", 26);
                
                BlurBMP(img, 20);

                sendResponse(client_fd, 200, "OK", BMP, img->data, img->fileSize);
            } 
        }
        else
        {
            sendResponse(client_fd, 400, "Bad Request", TEXT,"400 Bad Request, don't have this command\n", 41);    
        }
    }
    else
    {
        sendResponse(client_fd, 400, "Bad Request", TEXT,"400 Bad Request\n", 16);
    }
}