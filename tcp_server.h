#include "tcp_headers.h"
#include <ctype.h>
int main()
{
#if defined(_WIN32)
    WSADATA d;
    if (WSAStartup(MAKEWORD(2, 2), &d))
    {
        fprintf(stderr, "Failed to initialize.\n");
        return 1;
    }
#endif
    printf("Configuring local address...\n");
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    struct addrinfo *bindaddress;
    getaddrinfo(0, "8080", &hints, &bindaddress);
    printf("Creating socket...\n");
    SOCKET sokect_listen;
    sokect_listen = socket(bindaddress->ai_family, bindaddress->ai_socktype,
                           bindaddress->ai_protocol);
    if (!ISVALIDSOCKET(sokect_listen))
    {
        fprintf(stderr, "socket() failed. (%d)\n", GETSOCKETERRNO());
        return 1;
    }
    printf("Binding socket to local address...\n");
    if (bind(sokect_listen, bindaddress->ai_addr, bindaddress->ai_addrlen))
    {
        fprintf(stderr, "bind() failed. (%d)\n", GETSOCKETERRNO());
        return 1;
    }
    printf("listing...\n");
    if (listen(sokect_listen, 10) < 0)
    {
        fprintf(stderr, "listen() failed. (%d)\n", GETSOCKETERRNO());
        return 1;
    }
    fd_set master;
    FD_ZERO(&master);
    FD_SET(sokect_listen, &master);
    SOCKET max_soc = sokect_listen;
    printf("wating for conenctions...\n");
    while (1)
    {
        fd_set reads;
        reads = master;
        if (select(max_soc + 1, &reads, 0, 0, 0) < 0)
        {
            fprintf(stderr, "select() failed. (%d)\n", GETSOCKETERRNO());
            return 1;
        }
        SOCKET i;
        for (int i = 0; i < max_soc; i++)
        {
            if (i == sokect_listen)
            {
                struct sockaddr_storage client_address;
                socklen_t client_len = sizeof(client_address);
                SOCKET client_socket = accept(sokect_listen, (struct sockaddr *)&client_address,
                                              &client_len);
                if (!ISVALIDSOCKET(client_socket))
                {
                    fprintf(stderr, "client() failed. (%d)\n", GETSOCKETERRNO());
                    return 1;
                }
                FD_SET(client_socket, &master);
                if (client_socket > max_soc)
                {
                    max_soc = client_socket;
                }
                char address_buffer[100];
                getnameinfo((struct sockaddr *)&client_address, client_len,
                            address_buffer, sizeof(address_buffer), 0, 0, NI_NUMERICHOST);
                printf("new connection from %s\n", address_buffer);
            }
            else
            {
                char read[1024];
                int bytes_recived = recv(i, read, 1024, 0);
                if (bytes_recived < 1)
                {
                    FD_CLR(i, &master);
                    CLOSESOCKET(i);
                    continue;
                }
                SOCKET j;
                for (j = 1; j <= max_soc; ++j)
                {
                    if (FD_ISSET(j, &master))
                    {
                        if (j == sokect_listen || j == i)
                            continue;
                        else
                            send(j, read, bytes_recived, 0);
                    }
                }
            }
        }
    }

    printf("closing Listing socket ...\n");
    CLOSESOCKET(sokect_listen);
#if defined(_WIN32)
    WSACleanup();
#endif
    printf("finished");
}
