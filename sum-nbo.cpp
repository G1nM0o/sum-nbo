#include <stdint.h> // for uint8_t
#include <stdio.h> // for printf
#include <netinet/in.h> // for htons, htonl
#include <stdlib.h>

int main(int argc, char *argv[]) 
{
    uint32_t sum = 0, n;
    FILE* fp;
    
    if(argc < 2)
    {
        puts("few arg");
        exit(1);
    }

    for (int i=1; i<argc; i++) {
        fp = fopen(argv[i], "rb");

        if (fp == NULL) {
            puts("\nopen error");
            exit(1);
        }

        size_t ret = fread(&n, 1, 4, fp);
        
        fclose(fp);

        if (ret != 4) {
            puts("data error");
            exit(1);
        }

        uint32_t host = ntohl(n);

        if (i > 1) printf(" + ");
        printf("%u(0x%08x)", host, host);

        sum += host;
    }

    printf(" = %u(0x%08x)\n\n", sum, sum);

    return 0;
}