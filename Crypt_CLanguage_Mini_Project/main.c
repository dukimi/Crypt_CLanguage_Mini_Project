#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include <commdlg.h>

#pragma comment(lib, "Comdlg32.lib")

#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define KEY_SIZE 27
#define PATH_SIZE 256

char keyFilePath[PATH_SIZE] = "";

// 함수 원형 선언
void showMenu(void);
void showInfo(void);
void showCipherKey(const char cipherKey[], int keyLoaded);
int setCipherKey(char cipherKey[], char decryptKey[]);
int loadCipherKey(const char* path,
    char cipherKey[], char decryptKey[]);
int encryptFile(const char cipherKey[], int keyLoaded);
int decryptFile(const char decryptKey[], int keyLoaded);
int processFile(const char key[], int keyLoaded, int mode);
int isTxtFile(const char* path);
void readInput(const char* prompt, char* buffer, size_t size);
void removeNewline(char* str);
int validateKey(const char* key);
int selectInputFile(char* filePath, size_t size);
int selectOutputFile(char* filePath, size_t size);

// 문자열 입력 및 줄바꿈 제거
void removeNewline(char* str)
{
    str[strcspn(str, "\r\n")] = '\0';
}

void readInput(const char* prompt, char* buffer, size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin))
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            // 입력 버퍼 비우기
        }
    }

    removeNewline(buffer);
}

// .txt 확장자 검사
int isTxtFile(const char* path)
{
    const char* ext = strrchr(path, '.');
    int i;

    if (ext == NULL || strlen(ext) != 4)
        return 0;

    if (ext[0] != '.')
        return 0;

    for (i = 1; i < 4; i++)
    {
        if (tolower((unsigned char)ext[i]) != "txt"[i - 1])
            return 0;
    }

    return 1;
}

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

    if (fgets(alphabet, sizeof(alphabet), fp) == NULL || fgets(key, sizeof(key), fp) == NULL)
    {
        printf("오류: 치환 규칙 파일의 형식이 잘못되었습니다.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);

    removeNewline(alphabet);
    removeNewline(key);

    // 첫 번째 줄은 A~Z여야 함
    if (strcmp(alphabet, ALPHABET) != 0)
    {
        printf("오류: 첫 번째 줄은 A~Z여야 합니다.\n");
        return 0;
    }

    // 두 번째 줄의 치환 문자 검사
    if (!validateKey(key))
    {
        printf("오류: 치환표는 중복 없는 영문 대문자 26개여야 합니다.\n");
        return 0;
    }

    // 암호화 규칙 저장
    strcpy(cipherKey, key);

    // 복호화 규칙 생성
    // 예: A -> Q이면 Q -> A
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

// 파일 암호화
int encryptFile(const char cipherKey[], int keyLoaded)
{
    return processFile(cipherKey, keyLoaded, 1);
}

// 파일 복호화
int decryptFile(const char decryptKey[], int keyLoaded)
{
    return processFile(decryptKey, keyLoaded, 0);
}

// 파일 암호화 및 복호화 공통 처리
int processFile(const char key[], int keyLoaded, int mode)
{
    FILE* inFile;
    FILE* outFile;
    FILE* checkFile; //출력 파일 이미 존재하는지 여부 확인용
    char inputPath[PATH_SIZE];
    char outputPath[PATH_SIZE];
    char confirm[16]; //덮어쓰기 입력받기 위한 용도
    int ch;

    // 암호화 현황 파악 위한 변수
    unsigned long totalBytes = 0;
    unsigned long convertedLetters = 0;
    unsigned long unchangedBytes = 0;

    if (!keyLoaded)
    {
        printf("경고: 치환 규칙을 먼저 설정하세요.\n");
        return 0;
    }

    printf("\n입력할 TXT 파일을 선택해 주세요.\n");

    // 탐색기 파일 선택 화면
    if (!selectInputFile(inputPath, sizeof(inputPath)))
    {
        printf("파일 선택이 취소되었거나 실패했습니다.\n");
        return 0;
    }
    printf("선택한 입력 파일: %s\n", inputPath);

    if (!isTxtFile(inputPath))
    {
        printf("오류: 입력 파일은 TXT 파일이어야 합니다.\n");
        return 0;
    }

    // 현재 사용 중인 치환 규칙 파일인지 확인
    if (keyFilePath[0] != '\0' &&
        _stricmp(inputPath, keyFilePath) == 0)
    {
        printf("오류: 현재 사용 중인 치환 규칙 파일은 암호화 또는 복호화할 수 없습니다.\n");
        return 0;
    }

    // 결과 파일 저장 위치 선택
    printf("\n결과 파일을 저장할 위치를 선택해 주세요.\n");

    if (!selectOutputFile(outputPath, sizeof(outputPath)))
    {
        printf("저장 위치 선택이 취소되었거나 실패했습니다.\n");
        return 0;
    }

    printf("선택한 저장 경로: %s\n", outputPath);

    // TXT 확장자 검사
    if (!isTxtFile(outputPath))
    {
        printf("오류: 출력 파일은 TXT 파일이어야 합니다.\n");
        return 0;
    }

    if (!isTxtFile(outputPath))
    {
        printf("오류: 출력 파일은 TXT 파일이어야 합니다.\n");
        return 0;
    }

    // 같은 경로에 덮어쓰는 실수 방지
    if (strcmp(inputPath, outputPath) == 0)
    {
        printf("오류: 입력 파일과 출력 파일은 달라야 합니다.\n");
        return 0;
    }

    // 출력 파일이 이미 존재하는지 확인
    checkFile = fopen(outputPath, "rb");

    if (checkFile != NULL)
    {
        fclose(checkFile);

        printf("\n경고: 이미 존재하는 파일입니다.\n");
        printf("기존 파일을 덮어쓰시겠습니까? (y/n): ");

        readInput("", confirm, sizeof(confirm));

        if (confirm[0] != 'y' && confirm[0] != 'Y')
        {
            printf("작업이 취소되었습니다.\n");
            return 0;
        }
    }
    inFile = fopen(inputPath, "rb");

    if (inFile == NULL)
    {
        printf("오류: 입력 파일을 열 수 없습니다.\n");
        return 0;
    }

    outFile = fopen(outputPath, "wb");

    if (outFile == NULL)
    {
        printf("오류: 출력 파일을 만들 수 없습니다.\n");
        fclose(inFile);
        return 0;
    }

    while ((ch = fgetc(inFile)) != EOF)
    {
        totalBytes++;

        // 영문 대문자
        if (ch >= 'A' && ch <= 'Z')
        {
            ch = key[ch - 'A'];
            convertedLetters++;
        }
        // 영문 소문자: 대문자 치환 규칙을 적용한 뒤
        // 소문자로 변환
        else if (ch >= 'a' && ch <= 'z')
        {
            ch = tolower((unsigned char)key[ch - 'a']);
            convertedLetters++;
        }
        else
        {
            unchangedBytes++;
        }

        // 영문자가 아니면 원래 문자 그대로 기록
        if (fputc(ch, outFile) == EOF)
        {
            printf("오류: 파일 기록에 실패했습니다.\n");
            fclose(inFile);
            fclose(outFile);
            return 0;
        }
    }

    if (ferror(inFile))
    {
        printf("오류: 파일을 읽는 중 문제가 발생했습니다.\n");
        fclose(inFile);
        fclose(outFile);
        return 0;
    }

    fclose(inFile);
    fclose(outFile);

    printf("\n========== 처리 결과 ==========\n");

    if (mode == 1) printf("작업 종류: 파일 암호화\n");
    else printf("작업 종류: 파일 복호화\n");

    printf("전체 처리 바이트: %lu\n", totalBytes);
    printf("변환된 영문자: %lu\n", convertedLetters);
    printf("그대로 유지된 바이트: %lu\n", unchangedBytes);
    printf("결과 파일: %s\n", outputPath);
    printf("처리 상태: 성공\n");

    printf("==============================\n\n");

    return 1;
}

// 프로그램 정보
void showInfo(void)
{
    printf("\n========== 프로그램 정보 ==========\n");
    printf("TextCrypt v1.2\n");
    printf("사용자 지정 치환 암호 프로그램\n");
    printf("지원 문자: 영문 대문자 및 소문자\n");
    printf("기타 문자: 원본 유지\n");
    printf("치환 규칙: TXT 파일에서 불러오기\n");
    printf("===================================\n\n");
}

// 메인 메뉴
void showMenu(void)
{
    printf("\n========== TextCrypt v1.2 ==========\n");
    printf("1. 파일 암호화\n");
    printf("2. 파일 복호화\n");
    printf("3. 치환 규칙 설정\n");
    printf("4. 현재 치환 규칙 확인\n");
    printf("5. 프로그램 정보\n");
    printf("0. 프로그램 종료\n");
    printf("====================================\n");
}

// 입력 파일 선택
int selectInputFile(char* filePath, size_t size)
{
    OPENFILENAMEA ofn = { 0 };

    // 파일 경로 저장 공간 초기화
    filePath[0] = '\0';

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetConsoleWindow();
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = (DWORD)size;

    // 파일 형식 필터
    ofn.lpstrFilter =
        "텍스트 파일 (*.txt)\0*.txt\0"
        "모든 파일 (*.*)\0*.*\0";

    ofn.lpstrDefExt = "txt";

    ofn.Flags = OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn))
    {
        return 1;
    }

    DWORD error = CommDlgExtendedError();

    if (error != 0)
    {
        printf("파일 선택 창 오류 코드: %lu\n", error);
    }
    else
    {
        printf("사용자가 파일 선택을 취소했습니다.\n");
    }

    return 0;
}

// 결과 파일 저장 위치 선택
int selectOutputFile(char* filePath, size_t size)
{
    OPENFILENAMEA ofn = { 0 };

    // 파일 경로 저장 공간 초기화
    filePath[0] = '\0';

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetConsoleWindow();
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = (DWORD)size;

    // 파일 형식 필터
    ofn.lpstrFilter =
        "텍스트 파일 (*.txt)\0*.txt\0"
        "모든 파일 (*.*)\0*.*\0";

    ofn.lpstrDefExt = "txt";

    ofn.Flags = OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (GetSaveFileNameA(&ofn))
    {
        return 1;
    }

    DWORD error = CommDlgExtendedError();

    if (error != 0)
    {
        printf("파일 저장 창 오류 코드: %lu\n", error);
    }
    else
    {
        printf("사용자가 저장을 취소했습니다.\n");
    }

    return 0;
}

int main(void)
{
    char cipherKey[KEY_SIZE] = "";
    char decryptKey[KEY_SIZE] = "";
    char input[32];
    char* end;
    long choice;
    int keyLoaded = 0;

    while (1)
    {
        showMenu();

        readInput("메뉴 선택: ", input, sizeof(input));

        choice = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (input[0] == '\0' || *end != '\0')
        {
            printf("잘못된 메뉴 입력입니다.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            encryptFile(cipherKey, keyLoaded);
            break;

        case 2:
            decryptFile(decryptKey, keyLoaded);
            break;

        case 3:
            if (setCipherKey(cipherKey, decryptKey))
                keyLoaded = 1;
            break;

        case 4:
            showCipherKey(cipherKey, keyLoaded);
            break;

        case 5:
            showInfo();
            break;

        case 0:
            printf("프로그램을 종료합니다.\n");
            return 0;

        default:
            printf("잘못된 메뉴 번호입니다.\n");
            break;
        }
    }
}
