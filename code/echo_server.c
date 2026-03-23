#include <stdio.h>
#include <string.h>	//strlen
#include <sys/socket.h>
#include <arpa/inet.h>	//inet_addr
#include <unistd.h> // Close sockets
#include <dirent.h> 

#define _BUFFER_SIZE 2000
#define ECHO_PORT 5665

void List_Files(int accepted_socket);

void Download_File(int accepted_socket);

int main(int argc , char *argv[])
{
	int socket_desc, accepted_socket;
	struct sockaddr_in server_addr; // Direccion del servidor
	char buffer[_BUFFER_SIZE];
	
	printf("Initializing echo server\n");

	//Create socket
	socket_desc = socket(AF_INET , SOCK_STREAM , 0); // Sock stream --> SOCKET TCP
	if (socket_desc < 0)
	{
		printf("Could not create socket");
		return 0;
	}
		
	printf("Socket created");

    char *address = "0.0.0.0"; // Accept connections from the whole Internet
    if (argc > 1)
        address = argv[1];
	server_addr.sin_addr.s_addr = inet_addr(address);
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons( ECHO_PORT );

    bind(socket_desc, (struct sockaddr*)&server_addr, sizeof(server_addr)); 

    listen(socket_desc, 10); 

	int exit = 0;

    while(!exit)
    {
		printf("Echo server. Waiting for incoming connections from clients.\n");
        accepted_socket = accept(socket_desc, (struct sockaddr*)NULL, NULL); 
		printf("Accepted a connection from client\n");

        // First wait for the message of the client
		ssize_t len = recv(accepted_socket, buffer , _BUFFER_SIZE , 0);
		if( len < 0)
		{
			printf("recv failed\n");
		} else {
			printf("Received data from client: %s\n", buffer); // TODO: If the message is too long --> may print garbage
			

			if (strcmp(buffer, "CLOSE") == 0) {
				printf("Received CLOSE message --> stopping server\n");
				exit = 1;
			}else if(strcmp(buffer, "List_Files") == 0){
				List_Files(accepted_socket);
			}else if(strcmp(buffer, "Download_File") == 0){

			}else{
				if( send(accepted_socket , "UNKNOWN_COMMAND" , _BUFFER_SIZE, 0) < 0) 
			{
				printf("Send failed\n");
			}
			}
		}
		
		close(accepted_socket);
		printf("Accepted connection closed.\n");
		sleep(1);
	}

	printf ("Closing binded socket\n");
	close(socket_desc);

	return 0;
}

void List_Files(int accepted_socket) { 
    DIR *d;
	char directorio[_BUFFER_SIZE];
    struct dirent *dir; 
    d = opendir("."); 
    if (d) { 
        while ((dir = readdir(d)) != NULL) {
             sprintf(directorio, "%s\n", dir->d_name); 
			 if( send(accepted_socket , directorio , strlen(directorio), 0) < 0) 
			{
				printf("Send failed\n");
			}
        } 
        closedir(d); 
    } 
}

void Download_File(int accepted_socket, char nombre[]){
	char buffer[_BUFFER_SIZE];

	FILE * f;

	int bytesread;

	f=fopen(nombre, "rb");
	if(f){
	bytesread = fread(buffer, 1, _BUFFER_SIZE, f);
	while(bytesread){
		fwrite(buffer, 1, bytesread, f)
	}
	}
}