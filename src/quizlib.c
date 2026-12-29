/*
 * quizlib.c  ── 自訂函式庫的實作
 * 對應的宣告在 quizlib.h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "quizlib.h"

#ifdef _WIN32
#include <windows.h>   /* 只有 Windows 才需要，用來設定 UTF-8 與顏色 */
#endif

/* ============================================================
 * console_init：程式一開始呼叫一次
 * Windows 的命令提示字元預設不是 UTF-8，也不一定支援顏色，
 * 所以要先設定好，Linux / Mac 則什麼都不用做。
 * ============================================================ */
void console_init(void)
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(65001);          /* 65001 = UTF-8，中文才不會變亂碼 */
    SetConsoleCP(65001);
    if (GetConsoleMode(h, &mode)) {     /* 打開「虛擬終端機」模式 → 支援 ANSI 顏色 */
        SetConsoleMode(h, mode | 0x0004); /* 0x0004 = ENABLE_VIRTUAL_TERMINAL_PROCESSING */
    }
#endif
}

/* 印出有顏色的文字：顏色碼 + 文字 + 還原顏色 */
void print_color(const char *color, const char *text)
{
    printf("%s%s%s", color, text, C_RESET);
}

/* 印一條分隔線（for 迴圈印 40 次 '-'） */
void print_line(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        putchar('-');
    }
    putchar('\n');
}

/* ============================================================
 * print_progress_bar：把成績畫成長條，例如
 *   [##########----------] 50%
 * ============================================================ */
void print_progress_bar(int score, int total)
{
    int i;
    int filled;
    int percent;

    if (total <= 0) {
        return;
    }
    percent = score * 100 / total;
    filled  = score * 20 / total;      /* 長條總共 20 格 */

    printf("[");
    for (i = 0; i < 20; i++) {
        if (i < filled) {
            printf("%s#%s", C_GREEN, C_RESET);
        } else {
            printf("-");
        }
    }
    printf("] %d%%\n", percent);
}

/* ============================================================
 * read_line：安全地讀一整行文字到 buf
 * 用 fgets 而不是 gets/scanf("%s")，可以避免超出陣列長度。
 * ============================================================ */
void read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    /* 把最後的換行符號 '\n' 拿掉 */
    buf[strcspn(buf, "\r\n")] = '\0';
}

/* ============================================================
 * read_int：一直問，直到使用者輸入 min~max 之間的整數
 * 用 while 迴圈檢查輸入是否正確（輸入防呆）。
 * ============================================================ */
int read_int(const char *prompt, int min, int max)
{
    char buf[64];
    int value;

    while (1) {
        read_line(prompt, buf, sizeof(buf));
        /* sscanf 回傳 1 代表成功讀到一個整數 */
        if (sscanf(buf, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("%s請輸入 %d ~ %d 之間的數字！%s\n", C_RED, min, max, C_RESET);
    }
}

/* 把字串每個字元轉成小寫（指標 p 一路往後走） */
void to_lower_str(char *s)
{
    char *p;
    for (p = s; *p != '\0'; p++) {
        *p = (char)tolower((unsigned char)*p);
    }
}

/* ============================================================
 * swap_word：用「指標」交換兩個單字
 * 傳進來的是位址，所以函式裡改的是原本陣列裡的資料。
 * ============================================================ */
void swap_word(Word *a, Word *b)
{
    Word temp = *a;
    *a = *b;
    *b = temp;
}

/* ============================================================
 * shuffle_words：Fisher–Yates 洗牌演算法
 * 從最後一個開始，每次跟前面隨機一個位置交換。
 * ============================================================ */
void shuffle_words(Word *list, int n)
{
    int i, j;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        swap_word(&list[i], &list[j]);
    }
}

/* ============================================================
 * sort_words：遞迴「快速排序」(Quick Sort)，依英文字母排序
 * 1. 取最右邊的單字當基準 (pivot)
 * 2. 比 pivot 小的放左邊，大的放右邊
 * 3. 左右兩半「再呼叫自己」排序 → 這就是遞迴
 * 終止條件：left >= right（只剩 0 或 1 個，不用排）
 * ============================================================ */
void sort_words(Word *list, int left, int right)
{
    int i, j;

    if (left >= right) {           /* 遞迴的終止條件 */
        return;
    }

    i = left - 1;
    for (j = left; j < right; j++) {
        if (strcmp(list[j].en, list[right].en) < 0) {
            i++;
            swap_word(&list[i], &list[j]);
        }
    }
    swap_word(&list[i + 1], &list[right]);   /* pivot 放到中間 */

    sort_words(list, left, i);               /* 遞迴排左半邊 */
    sort_words(list, i + 2, right);          /* 遞迴排右半邊 */
}

/* ============================================================
 * search_word：遞迴「二分搜尋」(Binary Search)
 * 前提：陣列已經排序好。
 * 每次看中間那個字：
 *   一樣 → 找到了，回傳位置
 *   key 比較小 → 只要找左半邊（遞迴）
 *   key 比較大 → 只要找右半邊（遞迴）
 * 找不到回傳 -1。
 * ============================================================ */
int search_word(const Word *list, int left, int right, const char *key)
{
    int mid;
    int cmp;

    if (left > right) {            /* 範圍空了 → 找不到 */
        return -1;
    }

    mid = (left + right) / 2;
    cmp = strcmp(key, list[mid].en);

    if (cmp == 0) {
        return mid;
    } else if (cmp < 0) {
        return search_word(list, left, mid - 1, key);
    } else {
        return search_word(list, mid + 1, right, key);
    }
}
