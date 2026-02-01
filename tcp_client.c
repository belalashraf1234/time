
#include "tcp_headers.h"

int main(int argc,char *argv[]){
#if defined(_WIN32)   
    WSADATA d;
    if (WSAStartup(MAKEWORD(2,2), &d)) {
        fprintf(stderr, "Failed To Initialize.\n");
        return 1;
    }
#endif
if (argc<3){
    fprintf(stderr,"Usage:tcp_client hostname port , \n");
    return 1;
}    
printf("Configuring remote address.... \n");
    struct addrinfo  hints; 
    memset(&hints,0,sizeof(hints));
    hints.ai_socktype=SOCK_STREAM;
    struct addrinfo *peer_address; 
    if(getaddrinfo(argv[1],argv[2],&hints,&peer_address)){
        fprintf(stderr,"getaddrinfo() failed. (%d)\n",GETSOCKETERRNO());
        return 1;
    }

    printf("remote address is: ");
    char address_buffer[100];
    char service_buffer[100];
    getnameinfo(peer_address->ai_addr,peer_address->ai_addrlen,
        address_buffer,sizeof(address_buffer),service_buffer,sizeof(service_buffer),NI_NUMERICHOST);
    printf("%s %s\n",address_buffer,service_buffer);
    printf("Creating socket...\n");
    SOCKET socket_peer;
    socket_peer=socket(peer_address->ai_family,peer_address->ai_socktype,peer_address->ai_protocol);
    if(!ISVALIDSOCKET(socket_peer)){
        fprintf(stderr,"socket() failed.(%d)\n",GETSOCKETERRNO());
        return 1;
    }    
    printf("Connecting...\n");
    if(connect(socket_peer,peer_address->ai_addr,peer_address->ai_addrlen)){
          fprintf(stderr,"conenct() failed.(%d)\n",GETSOCKETERRNO());
        return 1;
    }
    freeaddrinfo(peer_address);
    printf("Connected.\n");
    printf("to send data , enter text follwed by enter .\n");

    while(1){
        fd_set reads;
        FD_ZERO(&reads);
        FD_SET(socket_peer,&reads);
        #if !defined(_WIN32)
            FD_SET(0,&reads);
        #endif
        struct timeval timeout;
        timeout.tv_sec=0;
        timeout.tv_usec=100000;

        int select_result = select(socket_peer + 1, &reads, NULL, NULL, &timeout);
        if (select_result < 0) {
            fprintf(stderr, "select() failed. (%d)\n", GETSOCKETERRNO());
            return 1;
        } else if (select_result == 0) {
            /* timeout, no descriptors ready */
            continue;
        }

        if (FD_ISSET(socket_peer, &reads)){
            char recv_buffer[4096];
            int bytes_received = recv(socket_peer, recv_buffer, sizeof(recv_buffer), 0);
            if (bytes_received < 1){
                printf("Connection closed by peer.\n");
                break;
            }
            printf("Received (%d bytes): %.*s", bytes_received, bytes_received, recv_buffer);
        }

        #if defined(_WIN32)
            if (_kbhit()) {
                char send_buffer[4096];
                if (!fgets(send_buffer, sizeof(send_buffer), stdin)) break;
                printf("Sending: %s", send_buffer);
                int bytes_sent = send(socket_peer, send_buffer, (int)strlen(send_buffer), 0);
                printf("Sent %d bytes.\n", bytes_sent);
            }
        #else
            if (FD_ISSET(0, &reads)){
                char send_buffer[4096];
                if (!fgets(send_buffer, sizeof(send_buffer), stdin)) break;
                printf("Sending: %s", send_buffer);
                int bytes_sent = send(socket_peer, send_buffer, strlen(send_buffer), 0);
                printf("Sent %d bytes.\n", bytes_sent);
            }
        #endif

    }
    printf("Closing socket...\n");
CLOSESOCKET(socket_peer);
#if defined(_WIN32)
WSACleanup();
#endif
printf("Finished.\n");
return 0;
}






