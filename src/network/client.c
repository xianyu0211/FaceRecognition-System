#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    int sock=0;
    int ret;
    int addr_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr = {0};
    char buff[64] = {0};
    char buff2[64]= {0};
    
    //创建一个socket
    sock = socket(AF_INET, SOCK_STREAM, 0);    
    if (sock == -1)
    {
        perror("socket error");
        return -1;
    }
    
    //配置目标端口号
    server_addr.sin_family = AF_INET;           //ipv4地址
    server_addr.sin_port = htons(10001);        //目标端口号
    server_addr.sin_addr.s_addr = inet_addr("192.168.136.130");   //目标主机IP地址
  
    //尝试链接
    ret = connect(sock, (const struct sockaddr*) &server_addr,sizeof(server_addr));
    if (ret == -1)
    {
        perror("connect error");
        return -1;
    }

    //从服务器读取数据
    read(sock, buff, sizeof(buff));
    printf("%s\n", buff);

    //发送数据给服务器
    fgets(buff2, sizeof(buff2), stdin);
    write(sock, "准备发送数据", strlen("准备发送数据"));
    while(!strstr(buff2,"done"))
    {
        fgets(buff2, sizeof(buff2), stdin);
        write(sock, buff2, strlen(buff2));
    }
    

    //关闭客户端
    close(sock);

    return 0;
}
