#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_CLIENTS 3

typedef struct sockaddr_in sockaddr_in;
typedef struct sockaddr sockaddr;
typedef struct hostent hostent;

typedef struct User
{
    int age;
    char name[50];
} User;


void* clientHandler(void* arg) {
    int socketClient = *(int*)arg;
    char buffer[] = "what is your name and age ?";
    send(socketClient, buffer, strlen(buffer), 0);
    User user;
    recv(socketClient, &user, sizeof(user), 0);
    printf("User received: name %s and age %d\n",  user.name, user.age);
    free(arg);
    pthread_exit(NULL);
}

int main()
{
    int socketServer = socket(AF_INET, SOCK_STREAM, 0);
    if (socketServer == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    pthread_t clientThread[MAX_CLIENTS];

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr =  inet_addr("127.0.0.1"); //INADDR_ANY;
    serverAddress.sin_port = htons(30000);

    bind(socketServer, (struct sockaddr*)&serverAddress, sizeof(serverAddress)); //appaire le socket à l'adresse et au port
    printf("Socket bind\n");

    listen(socketServer, 10); //10 = nombre maximum de connexions en attente    
    printf("Socket listening\n");
    for(int i = 0 ; i< MAX_CLIENTS; i++) {
        struct sockaddr_in clientAddress;
        socklen_t clientSize = sizeof(clientAddress);
        int socketClient = accept(socketServer, (struct sockaddr*)&clientAddress, &clientSize);
        printf("Client connected\n");
        
        printf("Client address: %s\n", inet_ntoa(clientAddress.sin_addr));
        printf("Client port: %d\n", ntohs(clientAddress.sin_port));

        printf("Socket client: %d\n", socketClient);
        int *arg = malloc(sizeof(int));
        *arg = socketClient;
        pthread_create(&clientThread[i], NULL, clientHandler, arg);
        //send(
        /*User user;
        user.id = 1;
        strcpy(user.name, "Raphael titi");
        send(socketClient, &user, sizeof(user), 0);
        */

        printf("User sent\n");
        
    }

    for(int i = 0 ; i< MAX_CLIENTS ; i++) {
        pthread_join(clientThread[i], NULL);
    }

    close(socketServer);


    return 0;
}





