#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>


//Server
int main(int argc, char const *argv[])
{
    int sock,client;
    int ret;
    struct sockaddr_in server_addr;
    char buff[64] = {0};
    int addr_len = sizeof(struct sockaddr_in);


    //创建一个socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket error");
        return -1;
    }

    client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == -1)
    {
        perror("client error");
        return -1;
    }

    server_addr.sin_family = AF_INET;           //ipv4地址
    server_addr.sin_port = htons(10001);        //端口号
    server_addr.sin_addr.s_addr = INADDR_ANY;   //接受所有客户端的链接请求
    ret = bind(sock, (const struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1)
    {
        perror("bind error");
        return -1;
    }

    ret = listen(sock, 10);
    if (ret == -1)
    {
        perror("listen error");
        return -1;
    }


    //等待客户端的链接请求
    client = accept(sock, (struct sockaddr *)&server_addr, &addr_len);
    if (client == -1)
    {
        perror("accept error");
        return -1;
    }

    //发送数据给客户端
    write(client, "连接成功", strlen("连接成功"));

    //接收客户端的数据
    read(client, buff, sizeof(buff));
    printf("%s\n", buff);
    while(!strstr(buff,"disconnect"))
    {
        read(client, buff, sizeof(buff));
        printf("%s\n", buff);
        write(client,"Received sucessfully,send disconnect to close sission!\r\n",//
                strlen("Received sucessfully,send disconnect to close sission!\r\n"));
    }
    //关闭客户端和服务的
    close(sock);

    return 0;

}



