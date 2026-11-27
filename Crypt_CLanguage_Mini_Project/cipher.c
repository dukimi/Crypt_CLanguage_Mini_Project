#include <stdio.h>
#include <string.h>

#include "cipher.h"
#include "file_utils.h"

// isTxtFile()은 현재 main.c에 있으므로 우선 함수 원형만 선언
int isTxtFile(const char* path);

// 현재 사용 중인 치환 규칙 파일 경로
char keyFilePath[PATH_SIZE] = "";

// 치환표의 유효성 검사
int validateKey(const char* key)
{
    int i;
    int seen[26] = { 0 };

    if (strlen(key) != 26)
        return 0;

    for (i = 0; i < 26; i++)
    {
        if (key[i] < 'A' || key[i] > 'Z')
            return 0;

        if (seen[key[i] - 'A'])
            return 0;

        seen[key[i] - 'A'] = 1;
    }

    return 1;
}

// 치환 규칙 파일 읽기
int loadCipherKey(const char* path,
    char cipherKey[], char decryptKey[])
{
    FILE* fp;
    char alphabet[128];
    char key[128];
    int i;

    fp = fopen(path, "r");

    if (fp == NULL)
    {
        printf("오류: 치환 규칙 파일을 열 수 없습니다.\n");
        return 0;
    }

    if (fgets(alphabet, sizeof(alphabet), fp) == NULL ||
        fgets(key, sizeof(key), fp) == NULL)
    {
        printf("오류: 치환 규칙 파일의 형식이 잘못되었습니다.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);

    removeNewline(alphabet);
    removeNewline(key);

    if (strcmp(alphabet, ALPHABET) != 0)
    {
        printf("오류: 첫 번째 줄은 A~Z여야 합니다.\n");
        return 0;
    }

    if (!validateKey(key))
    {
        printf("오류: 치환표는 중복 없는 영문 대문자 26개여야 합니다.\n");
        return 0;
    }

    strcpy(cipherKey, key);

    // 복호화 규칙 생성
    for (i = 0; i < 26; i++)
    {
        decryptKey[cipherKey[i] - 'A'] = (char)('A' + i);
    }

    decryptKey[26] = '\0';

    return 1;
}

// 치환 규칙 설정
int setCipherKey(char cipherKey[], char decryptKey[])
{
    char path[PATH_SIZE];

    printf("\n치환 규칙 TXT 파일을 선택해 주세요.\n");

    if (!selectInputFile(path, sizeof(path)))
    {
        printf("치환 규칙 파일 선택이 취소되었거나 실패했습니다.\n");
        return 0;
    }

    printf("선택한 치환 규칙 파일: %s\n", path);

    if (path[0] == '\0')
    {
        printf("오류: 파일 경로를 입력하세요.\n");
        return 0;
    }

    if (!isTxtFile(path))
    {
        printf("오류: TXT 파일만 사용할 수 있습니다.\n");
        return 0;
    }

    if (!loadCipherKey(path, cipherKey, decryptKey))
        return 0;

    strcpy_s(keyFilePath, sizeof(keyFilePath), path);

    printf("치환 규칙이 설정되었습니다.\n");
    return 1;
}

// 현재 치환 규칙 확인
void showCipherKey(const char cipherKey[], int keyLoaded)
{
    if (!keyLoaded)
    {
        printf("치환 규칙이 설정되어 있지 않습니다.\n");
        return;
    }

    printf("\n현재 치환 규칙\n\n");
    printf("원본: %s\n", ALPHABET);
    printf("암호: %s\n\n", cipherKey);
}
