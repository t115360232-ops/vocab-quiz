/*
 * quizlib.h  ── 自訂函式庫（自己寫的 library）
 * --------------------------------------------------------------
 * 把整個專案「常常用到」的小功能集中在這裡，別的檔案只要
 *   #include "quizlib.h"
 * 就能重複使用，不用每個檔案都再寫一次。
 *
 * 內容包含：
 *   1. Word 結構（一個單字 = 英文 + 中文）
 *   2. 有顏色的輸出（ANSI Colors）
 *   3. 安全的輸入函式（讀整數、讀一行字）
 *   4. 陣列工具：洗牌、遞迴快速排序、遞迴二分搜尋
 */
#ifndef QUIZLIB_H
#define QUIZLIB_H

/* ---------- 常數設定 ---------- */
#define MAX_WORDS 200   /* 單字庫最多放幾個字（陣列大小） */
#define EN_LEN    32    /* 英文單字最長長度 */
#define ZH_LEN    64    /* 中文解釋最長長度（中文一個字佔 3 bytes） */

/* ---------- ANSI 顏色碼 ---------- */
/* 在字串前面加上這些「跳脫字元」，終端機就會換顏色 */
#define C_RESET  "\033[0m"
#define C_RED    "\033[31m"
#define C_GREEN  "\033[32m"
#define C_YELLOW "\033[33m"
#define C_BLUE   "\033[34m"
#define C_CYAN   "\033[36m"
#define C_BOLD   "\033[1m"

/* ---------- 資料結構 ---------- */
typedef struct {
    char en[EN_LEN];   /* 英文，例如 "apple" */
    char zh[ZH_LEN];   /* 中文，例如 "蘋果"  */
} Word;

/* ---------- 終端機 / 輸入輸出 ---------- */
void console_init(void);                                /* 讓 Windows 也能顯示中文和顏色 */
void print_color(const char *color, const char *text);  /* 印出有顏色的文字 */
void print_line(void);                                  /* 印一條分隔線 */
void print_progress_bar(int score, int total);          /* 印出成績長條圖 */
int  read_int(const char *prompt, int min, int max);    /* 讀一個 min~max 的整數 */
void read_line(const char *prompt, char *buf, int size);/* 讀一整行文字 */
void to_lower_str(char *s);                             /* 把字串轉成小寫 */

/* ---------- 陣列工具（用到 pointer 與 遞迴） ---------- */
void swap_word(Word *a, Word *b);                       /* 交換兩個單字 */
void shuffle_words(Word *list, int n);                  /* 洗牌（打亂順序） */
void sort_words(Word *list, int left, int right);       /* 遞迴快速排序 */
int  search_word(const Word *list, int left, int right,
                 const char *key);                      /* 遞迴二分搜尋 */

#endif
