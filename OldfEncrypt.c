#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/err.h>

/*
This project is meant to simulate what a ransomware virus does and how it works. It is NOT intended to be used on
any real life system or environment. It is purely made to understand and teach myself about how ransomware looks like
*/

int main() {

    FILE *fptr;
    FILE *fptrr;
    FILE *fptrrr;

    fptr = fopen("./toE/multiLine.txt", "r+");
    fptrr = fopen("./toE/testerFile.txt", "w");
    fptrrr = fopen("./testerFile.txt", "r+");

    EVP_MD_CTX *ctx = NULL;
    EVP_MD *sha256 = NULL;

    unsigned char *outdigest = NULL;

    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        exit;
    }

    sha256 = EVP_MD_fetch(NULL, "SHA256", NULL);
    if(sha256 == NULL) {
        exit;
    }


    if(!EVP_DigestInit_ex(ctx, sha256, NULL)) {
        exit;
    }

    char holder[100];
    char de[100];

    if(fptr == NULL) {
        exit;

    } else {
        
        while(fgets(holder, 100, fptr)) {

            char toRep[100];
    
            int length = strlen(holder);

            if(!EVP_DigestUpdate(ctx, holder, sizeof(holder))) {
                printf("failed to encrypt");
                exit;
            }

            printf("%s", holder);
            
            /*for(int i = 0; i < length; i++) {

                //holder[i] = holder[i] + 1 * 16 - 4 / 3 + 100;

                //toRep[i] = holder[i]; // + 1 * 16 - 4 / 3 + 100;

                //printf("%c", toRep[i]);

            }*/

            fprintf(fptrr, holder);

            

            //printf("%s\n", toRep);
        }
    }

    outdigest = OPENSSL_malloc(EVP_MD_get_size(sha256));
    if (outdigest = NULL) {
        exit;
    }

    fclose(fptr);

    return 0;

}