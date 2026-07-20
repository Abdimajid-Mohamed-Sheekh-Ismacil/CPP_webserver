#include <iostream>
#include "Flask.h"
#include "request.h"
#include "RenderTemplate.h"
#include <thread>


std::string response = "";

void handleclient(int clientfd)
{
       while(true)
        {
            char buffer[1024] = {0};
            int n = read(clientfd,buffer,sizeof(buffer));
            if(n <= 0)
            {
                close(clientfd);
                break;
            }

            Request req(buffer);
            if(req.path == "/")
            {
               response = renderTemplate("index.html",200);
                write(clientfd,response.c_str(),response.size());
            }
            else if(req.path == "/about")
            {
               response = renderTemplate("about.html",200);
               write(clientfd,response.c_str(),response.size());
            }
            else if(req.path == "/search")
            {
                response = renderTemplate("forbidden.html",403);
                write(clientfd,response.c_str(),response.size());
            }
            else  {
                std::string response = renderTemplate("Not found",404);
                write(clientfd,response.c_str(),response.size());
            }

        }

        close(clientfd);
}

int main()
{
    Flask server("0",5000);

    while(true)
    {
        int clientfd =server.Accept();  
        std::thread t(handleclient,clientfd);
        t.detach();
     
    }
}