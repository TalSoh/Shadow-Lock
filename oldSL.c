#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/conf.h>
#include <openssl/err.h>





int encrypt(
    unsigned char *plaintext,
    int plaintext_len,
    unsigned char *key,
    unsigned char *iv,
    unsigned char *ciphertext) {

        //make new pointer to the context for the session
        EVP_CIPHER_CTX *ctx;
        
        //length of...
        int len;

        //this will be the resulting encryption
        int encryptedText;

        //creating new encryption session for the ecnryption
        ctx = EVP_CIPHER_CTX_new();

        //initalize the encryption using aes256
        EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

        //perform the encryption operation with the updated
        EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len);

        //write the encrypted bits to the int len
        encryptedText = len;

        //pad the encrypted data to make it harder to decrypt
        EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);

        //add the new encrypted data to the returned int
        encryptedText += len;

        //free the memory used to ensure that nothing can be found in memory
        EVP_CIPHER_CTX_free(ctx);
        
        //return the int
        return encryptedText;

            }

int main() {

    FILE *fptr;
    FILE *fptrr;
    FILE *fptrrr;

    //all files which are opened
    fptr = fopen("./toE/multiLine.txt", "r+");
    fptrr = fopen("./toE/testerFile.txt", "w");
    //fptrrr = fopen("./toeE/testerFile.txt", "r+");

    //EVP_MD_CTX *ctx = NULL;
    EVP_MD *sha256 = NULL;

    char plaintext[] = "hello";

    char holder[128];

    //printf("Before: %s\n", plaintext);

    //Key for encryption, aes requires the first key to be 32 bytes
    unsigned char key[32] = "this_is_a_32_byte_key_for_demo!";

    //iv key, requires 16 bits for 32 bytes
    unsigned char iv[16]  = "this_is_16_bytes";
    
    //int decryptedtext_len, encryptedText;

    //this is to hold the text by allocating the size of it
    unsigned char cipherSize[128];

    //this is the result of our encryption
    int encryptedText;

    char music[200];

    //encrypt everything in file that is being pointed too, go line by line
    if(fptr == NULL) {
        exit;

    } else {
        
        while(fgets(holder, 100, fptr)) {
            
    
            //printf("%s -> ", holder);
            
            //perform encryption on line resulting in an int which is the encryption
            encryptedText = encrypt(holder, strlen(holder), key, iv, cipherSize);
        

            fwrite(cipherSize, 1, encryptedText, fptrr);

            //show encryption results 
            //BIO_dump_fp (stdout, cipherSize, encryptedText);

        }
    }

    //this is the e
    

    //printf("Ciphertext is:\n");
    //BIO_dump_fp (stdout, cipherSize, encryptedText);

    //print out the results
    // printf("After:");
    // for (int i = 0; i < encryptedText; i++) {
    //     printf("%02x", cipherSize[i]);
    //     //printf("\n");
    // }
     
    //printf("\n");

    fclose(fptr);
    fclose(fptrr);
    //fclose(fptrrr);
    
    return 0;

}

