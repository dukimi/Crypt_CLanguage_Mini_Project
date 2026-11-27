
#ifndef CIPHER_H
#define CIPHER_H

#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define KEY_SIZE 27
#define PATH_SIZE 256

// 다른 C 파일에서도 사용할 전역 변수
extern char keyFilePath[PATH_SIZE];

// 치환 규칙 관련 함수
int validateKey(const char* key);

int loadCipherKey(const char* path,
    char cipherKey[], char decryptKey[]);

int setCipherKey(char cipherKey[], char decryptKey[]);

void showCipherKey(const char cipherKey[], int keyLoaded);

#endif
