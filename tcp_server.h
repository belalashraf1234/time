#include "tcp_headers.h"
#include <ctype.h>
int main(){
    #if defined(_WIN32)
WSADATA d;
if (WSAStartup(MAKEWORD(2, 2), &d)) {
fprintf(stderr, "Failed to initialize.\n");
return 1;
}
#endif
printf("Configuring local address...\n");
struct addrinfo  hints;
memset(&hints,0,sizeof(hints));
hints.ai_family=AF_INET;
hints.ai_socktype = SOCK_STREAM;
hints.ai_flags=AI_PASSIVE;

struct addrinfo *bindaddress;
getaddrinfo(0,"8080",&hints,&bindaddress);
printf("Creating socket...\n");
SOCKET sokect_listen;




}
