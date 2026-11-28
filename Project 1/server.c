#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>

#define TIMEOUT_REQUESTS 13
#define MAX_SIZE 100
#define BUFFER_SIZE MAX_SIZE*sizeof(char)

typedef enum operators
{
    PLUS = 0,
    MINUS,
    MULT,
    DIV,
} operator;

typedef int value;

value calculate_solution(operator op, value num1, value num2);
operator operator_identifier(char *arr, value *num1, value *num2);

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        printf("Wrong number of arguments!");
        return 1;
    }

    operator op;
    value solution, num1, num2;
    char buffer[MAX_SIZE] = {'\0'};

    // socket init
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // binding
    struct sockaddr_in myaddr;
    socklen_t addrlen;

    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(atoi(argv[1]));
    myaddr.sin_addr.s_addr = INADDR_ANY;

    int binding = bind(sockfd, (struct sockaddr*) &myaddr, sizeof(myaddr));

    // listening
    listen(sockfd, TIMEOUT_REQUESTS);

    // accepting
    int new_sockfd = accept(sockfd, NULL, NULL);

    recv(new_sockfd, buffer, BUFFER_SIZE, 0);

    // if ((op = operator_identifier(buffer, &num1, &num2)) != -1 && (solution = calculate_solution(op, num1, num2)) != INT_MAX)
    // {
    //     strcpy(buffer, "Wrong input, Please ensure you give a valid equation");
    // }
    // else
    // {
    //     sprintf(buffer, "%d", solution);
    // }
    
    op = operator_identifier(buffer, &num1, &num2);
    solution = calculate_solution(op, num1, num2);

    if (op == -1 || solution == INT_MAX)
    {
        strcpy(buffer, "Wrong input, Please ensure you give a valid equation");
    }
    else
    {
        sprintf(buffer, "%d", solution);
    }
    
    send(new_sockfd, buffer, BUFFER_SIZE, 0);

    close(sockfd);
    return 0;
}

value calculate_solution(operator op, value num1, value num2)
{
    switch (op)
    {
        case PLUS:
            return num1 + num2;
         break;

        case MINUS:
            return num1 - num2;
         break;

        case MULT:
            return num1 * num2;
         break;

        case DIV:
            if (num2 == 0)
            {
                return INT_MAX;
            }
            else
            {
                return num1 / num2;
            }
         break;
    }
}

operator operator_identifier(char *arr, value *num1, value *num2)
{
    char *tmp = NULL;
    operator op = -1;

    if (((tmp = strchr(arr, (int) '+')) != NULL))
    {
        op = PLUS;
        
    }
    else if (((tmp = strchr(arr, '-')) != NULL))
    {
        op = MINUS;
    }
    else if (((tmp = strchr(arr, '*')) != NULL))
    {
        op = MULT;
    }
    else if (((tmp = strchr(arr, '/')) != NULL))
    {
        op = DIV;
    }

    if (op != -1)
    {
        *num1 = atoi(arr);
        *num2 = atoi(tmp + 1); // edw mporei eukola seg fault
    }

    return op;
}
