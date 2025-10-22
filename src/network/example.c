#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

/*
//Client
int main(int argc, char const *argv[])
{
    int sock;
    int ret;
    struct sockaddr_in server_addr;
    char buff[64] = {0};

    //创建一个socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket error");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(10001);
    server_addr.sin_addr.s_addr = inet_addr("43.139.8.139");
    ret = connect(sock, (const struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1)
    {
        perror("connect error");
        return -1;
    }

    read(sock, buff, sizeof(buff));
    printf("%s\n", buff);

    while (1)
    {
        fgets(buff, sizeof(buff), stdin);
        write(sock, buff, strlen(buff));
    }
    

    close(sock);

    return 0;
}
*/


s