#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_SIZE 200
#define BUFFER_SIZE MAX_SIZE * sizeof(char)

void read_text(char str[], int size, int flag);

int main(int argc, char* argv[])
{

    if (argc != 3)
    {
        printf("Wrong number of arguments!");
        return 1;
    }

    char buffer[MAX_SIZE] = {'\0'};

    // socket init
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in myaddr;

    myaddr.sin_family = AF_INET;
    myaddr.sin_port= htons(atoi(argv[2]));
    inet_pton(AF_INET, argv[1], &myaddr.sin_addr);


    // connecting
    int connectstatus = connect(sockfd, (struct sockaddr*) &myaddr, sizeof(myaddr));

    printf("Please give an equation: ");
    read_text(buffer, BUFFER_SIZE, 1);

    send(sockfd, buffer, BUFFER_SIZE, 0); // Send the equation

    recv(sockfd, buffer, BUFFER_SIZE, 0); // Receive the answer  
    printf("Server response: %s\n", buffer);

    close(sockfd);
    return 0;
}

void read_text(char str[], int size, int flag) // Inspired by Mr. Tselikas book
{
    int len;

    if(fgets(str, size, stdin) == NULL)
    {
        puts("\nError reading input");
        exit(EXIT_FAILURE);
    }
    len = strlen(str);
    if(len > 0)
    {
        if(flag && str[len - 1] == '\n')
        {
            str[len - 1] = '\0';
            len--;
        }
        else
        {
            puts("\nError: too few characters");
            exit(EXIT_FAILURE);
        }
        
        return;
    }

    return;
}