#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stddef.h>

// 문자열 및 키보드 입력
void readInput(const char* prompt, char* buffer, size_t size);
void removeNewline(char* str);

// Windows 파일 탐색기
int selectInputFile(char* filePath, size_t size);
int selectOutputFile(char* filePath, size_t size);

#endif
