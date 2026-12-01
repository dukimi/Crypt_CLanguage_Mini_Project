#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <commdlg.h>

#include "file_utils.h"

#pragma comment(lib, "Comdlg32.lib")

// 문자열의 줄바꿈 제거
void removeNewline(char* str)
{
    str[strcspn(str, "\r\n")] = '\0';
}

// 키보드 입력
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
        }
    }

    removeNewline(buffer);
}

// 입력 파일 선택
int selectInputFile(char* filePath, size_t size)
{
    OPENFILENAMEA ofn = { 0 };

    filePath[0] = '\0';

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetConsoleWindow();
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = (DWORD)size;

    ofn.lpstrFilter =
        "텍스트 파일 (*.txt)\0*.txt\0"
        "모든 파일 (*.*)\0*.*\0";

    ofn.lpstrDefExt = "txt";

    ofn.Flags = OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn))
        return 1;

    DWORD error = CommDlgExtendedError();

    if (error != 0)
        printf("파일 선택 창 오류 코드: %lu\n", error);
    else
        printf("사용자가 파일 선택을 취소했습니다.\n");

    return 0;
}

// 출력 파일 저장 위치 선택
int selectOutputFile(char* filePath, size_t size)
{
    OPENFILENAMEA ofn = { 0 };

    filePath[0] = '\0';

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetConsoleWindow();
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = (DWORD)size;

    ofn.lpstrFilter =
        "TEXT FILES (*.txt)\0*.txt\0"
        "ALL FILES (*.*)\0*.*\0";

    ofn.lpstrDefExt = "txt";

    ofn.Flags = OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (GetSaveFileNameA(&ofn))
        return 1;

    DWORD error = CommDlgExtendedError();

    if (error != 0)
        printf("파일 저장 창 오류 코드: %lu\n", error);
    else
        printf("사용자가 저장을 취소했습니다.\n");

    return 0;
}
