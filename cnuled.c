#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int SIZE = 80;
FILE *fp;
int INDEX = 0;

typedef struct Page{
    // 이전, 이후 페이지의 포인터(doubly linkedlist)
    // 10줄, 80자 char 배열 - 문자열
    // 현재 페이지에 저장된 line 수
    // 위 변수를 포함하도록 구조체를 구성
    int count;             // 현재 페이지에 저장된 라인 수를 나타내는 변수
    char *lines[10];       // 10줄, 80자로 제한된 문자열을 저장하는 배열
    struct Page *nextPage; // 다음 페이지를 가리키는 포인터 (이후 페이지의 포인터)
    struct Page *prevPage; // 이전 페이지를 가리키는 포인터 (이전 페이지의 포인터)
} Page;

Page *createPage(){
    Page *page = (Page *)malloc(sizeof(Page)); // 메모리 할당을 통해 새로운 Page 구조체를 생성합니다.
    page->prevPage = NULL;                     // prevPage 포인터를 NULL로 초기화합니다. (이전 페이지를 가리키지 않음)
    page->nextPage = NULL;                     // nextPage 포인터를 NULL로 초기화합니다. (다음 페이지를 가리키지 않음)
    page->count = 0;                           // count 변수를 0으로 초기화합니다. (현재 페이지에 저장된 라인 수는 0)
    return page;                               // 생성된 페이지 구조체의 포인터를 반환합니다.
}

// append, insert, remove 함수를 구현하세요.
void append_line(char *str, Page **page_ptr){
    // Page의 빈 line 중 가장 첫 줄에 추가
    // 현재 Page가 꽉 찼다면, 새로운 Page 생성 후 그 Page에 추가

    Page *page = *page_ptr; // 현재 페이지를 가리키는 포인터

    if (page == NULL){
        // 현재 페이지가 없는 경우
        page = createPage();          // 새로운 페이지 생성
        page->lines[0] = strdup(str); // 첫 줄에 문자열 추가
        page->count++;                // 라인 수 증가
        *page_ptr = page;             // 페이지 포인터 업데이트
    }else{
        // 현재 페이지가 있는 경우
        while (page->nextPage != NULL){
            page = page->nextPage; // 마지막 페이지까지 이동
        }

        if (page->count >= 10){
            // 현재 페이지가 꽉 찬 경우
            Page *newPage = createPage();    // 새로운 페이지 생성
            newPage->lines[0] = strdup(str); // 첫 줄에 문자열 추가
            newPage->count = 1;              // 라인 수 초기화

            page->nextPage = newPage; // 이전 페이지와 새로운 페이지 연결
            newPage->prevPage = page;
        }else{
            // 현재 페이지에 공간이 남아있는 경우
            page->lines[page->count] = strdup(str); // 빈 라인 중 가장 첫 줄에 문자열 추가
            page->count++;                          // 라인 수 증가
        }
    }
}

void insert_line(int index, char *str, Page *page){
    // i번째 라인을 제거하고, 이후 셀들 당기기
    // count == 0 인 경우에는 오류 메시지를 출력하고 바로 return
    // i > count 인 경우에는 해당 index를 갖는 Page로 찾아가서 remove
    // i가 valid한지 검사
    // 삭제 시 다음 Page의 셀까지 당겨오는 경우는 생각하지 않음

    // 파일을 읽기 모드로 열기
    FILE *file = fopen("cpinput.txt", "r");
    if (file == NULL){
        printf("Failed to open file: %s\n", "cpinput.txt");
        return;
    }

    // 파일의 내용을 읽어서 메모리에 저장
    char **lines = NULL; // 각 라인을 저장하는 배열
    char line[256];      // 한 줄씩 읽기 위한 버퍼
    int lineCount = 0;   // 라인 수

    // 파일에서 한 줄씩 읽어서 lines 배열에 저장
    while (fgets(line, sizeof(line), file) != NULL){
        char *lineCopy = strdup(line);
        lines = realloc(lines, (lineCount + 1) * sizeof(char *));
        lines[lineCount] = lineCopy;
        lineCount++;
    }

    fclose(file);

    // count가 0인 경우 오류 메시지 출력 후 바로 return
    if (lineCount == 0){
        printf("No lines to remove.\n");
        for (int i = 0; i < lineCount; i++){
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // index 유효성 검사
    if (index < 1 || index > lineCount) {
        printf("Invalid line index.\n");
        for (int i = 0; i < lineCount; i++){
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // 선택한 라인 제거
    free(lines[index - 1]);
    for (int i = index - 1; i < lineCount - 1; i++){
        lines[i] = lines[i + 1];
    }
    lineCount--;

    // 파일에 새로운 내용을 쓰기 위해 파일을 쓰기 모드로 열기
    file = fopen("cpinput.txt", "w");
    if (file == NULL){
        printf("Failed to open file for writing: %s\n", "cpinput.txt");
        for (int i = 0; i < lineCount; i++)
        {
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // lines 배열의 내용을 파일에 쓰기
    for (int i = 0; i < lineCount; i++){
        fputs(lines[i], file);
        free(lines[i]);
    }
    free(lines);

    fclose(file);
    printf("Line removed successfully.\n");
}

void remove_line(int index, Page *page)
{
    // i번째 라인을 제거하고, 이후 셀들을 당기기
    // count == 0 인 경우에는 오류 메시지를 출력하고 바로 return
    // i > count 인 경우에는 해당 index를 갖는 Page로 찾아가서 remove
    // i가 valid한지 검사
    // 삭제 시 다음 Page의 셀까지 당겨오는 경우는 생각하지 않음

    // 파일을 읽기 모드로 열기
    FILE *file = fopen("cpinput.txt", "r");
    if (file == NULL)
    {
        printf("Failed to open file: %s\n", "cpinput.txt");
        return;
    }

    // 파일의 내용을 읽어서 메모리에 저장
    char **lines = NULL; // 각 라인을 저장하는 배열
    char line[256];      // 한 줄씩 읽기 위한 버퍼
    int lineCount = 0;   // 라인 수

    // 파일에서 한 줄씩 읽어서 lines 배열에 저장
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *lineCopy = strdup(line);
        lines = realloc(lines, (lineCount + 1) * sizeof(char *));
        lines[lineCount] = lineCopy;
        lineCount++;
    }

    fclose(file);

    // index 유효성 검사
    if (index < 1 || index > lineCount)
    {
        printf("Invalid line index.\n");
        for (int i = 0; i < lineCount; i++)
        {
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // 선택한 라인 제거
    free(lines[index - 1]);
    for (int i = index - 1; i < lineCount - 1; i++)
    {
        lines[i] = lines[i + 1];
    }
    lineCount--;

    // 파일에 새로운 내용을 쓰기 위해 파일을 쓰기 모드로 열기
    file = fopen("cpinput.txt", "w");
    if (file == NULL)
    {
        printf("Failed to open file for writing: %s\n", "cpinput.txt");
        for (int i = 0; i < lineCount; i++)
        {
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // lines 배열의 내용을 파일에 쓰기
    for (int i = 0; i < lineCount; i++)
    {
        fputs(lines[i], file);
        free(lines[i]);
    }
    free(lines);

    fclose(file);
    printf("Line removed successfully.\n");
}

void print_page(Page *page)
{
    // 페이지가 비어있는 경우
    if (page == NULL)
    {
        printf("Empty page.\n");
        return;
    }

    // 페이지의 라인 수 출력
    printf("Page count: %d\n", page->count);

    // 페이지의 각 라인을 출력
    for (int i = 0; i < page->count; i++)
    {
        printf("Line %d: %s\n", i, page->lines[i]);
    }
}

int main(int argc, char *argv[]){
    FILE *fp;// 파일을 열기 위해 파일 포인터를 선언합니다.

    // Page 구조체를 가리킬 헤드와 테일 포인터를 선언합니다.
    Page *head = NULL;
    Page *tail = NULL;

    // head가 NULL인 경우 첫 번째 페이지를 생성합니다.
    if (head == NULL){
        head = createPage();
        printf("Page %d\n", INDEX++);
    }

    // argv[3]의 값과 비교하여 실행할 명령을 결정합니다.
    int ap = strcmp(argv[3], "-a");
    int in = strcmp(argv[3], "-i");
    int re = strcmp(argv[3], "-r");
    
    if (ap == 0){ // "-a" 명령을 수행하는 경우
        // argv에서 인자를 얻어 append_line 함수를 실행합니다.
        append_line(argv[4], head);
    }
    
    if (in == 0){ // "-i" 명령을 수행하는 경우
        // argv에서 인자를 얻어 insert_line 함수를 실행합니다.
        insert_line(atoi(argv[4]), argv[5], head);
    }
    
    if (re == 0){ // "-r" 명령을 수행하는 경우
        // argv에서 인자를 얻어 remove_line 함수를 실행합니다.
        remove_line(atoi(argv[4]), head); 
    }

     print_page(head); // 수정된 페이지를 출력합니다.

    return 0;
}