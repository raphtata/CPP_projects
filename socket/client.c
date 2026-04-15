#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct sockaddr_in sockaddr_in;
typedef struct sockaddr sockaddr;
typedef struct hostent hostent;

typedef struct User
{
    int age;
    char name[50];
} User;

int main()
{
    int socketClient = socket(AF_INET, SOCK_STREAM, 0);
    if (socketClient == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in clientAddress;
    clientAddress.sin_family = AF_INET;
    clientAddress.sin_addr.s_addr =  inet_addr("127.0.0.1"); //INADDR_ANY;
    clientAddress.sin_port = htons(30000);

    connect(socketClient, (struct sockaddr*)&clientAddress, sizeof(clientAddress)); //appaire le socket à l'adresse et au port
    printf("Connnected\n");

    User user;
    user.age = 30;
    strcpy(user.name, "Raphael");
    
    char buffer[33];
    recv(socketClient, buffer, 33, 0);
    printf("Server asked: %s", buffer);

    printf("Name :");
    scanf("%s", user.name);
    printf("Age :");
    scanf("%d", &user.age);

    send(socketClient, &user, 11, 0);
    //printf("User received: %d %s\n", user.id, user.name);
    
    close(socketClient);
    printf("Closed\n");


    return 0;
}





