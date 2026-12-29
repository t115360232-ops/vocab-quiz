/*
 * main.c  ── 程式進入點：主選單
 * ------------------------------------------------------------
 * 「單字大挑戰 Vocab Quiz」
 *   1. 選擇題測驗   2. 拼字測驗   3. 錯題本
 *   4. 查詢單字     5. 新增單字   6. 成績與排行榜
 *   0. 離開
 * ------------------------------------------------------------
 * 用 do-while + switch 做出「一直顯示選單，直到選 0 才離開」。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "quizlib.h"
#include "word_json.h"
#include "score_db.h"
#include "quiz.h"

/* 資料檔案的位置（相對於執行程式的資料夾） */
#define WORDS_FILE "data/words.json"
#define WRONG_FILE "data/wrong_words.txt"
#define DB_FILE    "data/scores.db"

/* 全部單字放在這個陣列；word_count 記錄目前有幾個 */
static Word words[MAX_WORDS];
static int  word_count = 0;

/* 印出主選單 */
static void show_menu(const char *player)
{
    printf("\n");
    print_line();
    printf("%s   單字大挑戰 Vocab Quiz%s   玩家：%s\n", C_BOLD, C_RESET, player);
    printf("   目前單字庫：%d 個字\n", word_count);
    print_line();
    printf("  1. 選擇題測驗（看英文選中文）\n");
    printf("  2. 拼字測驗（看中文打英文）\n");
    printf("  3. 錯題本\n");
    printf("  4. 查詢單字\n");
    printf("  5. 新增單字\n");
    printf("  6. 成績紀錄與排行榜\n");
    printf("  0. 離開\n");
    print_line();
}

/* 選項 1、2：開始測驗，結束後把成績存進資料庫 */
static void start_quiz(const char *player, int mode)
{
    int count;
    int score;
    const char *mode_name;

    count = read_int("要考幾題？(1-20)：", 1, 20);

    if (mode == 1) {
        mode_name = "choice";
        score = quiz_choice(words, word_count, count, WRONG_FILE);
    } else {
        mode_name = "spelling";
        score = quiz_spelling(words, word_count, count, WRONG_FILE);
    }
    if (count > word_count) {
        count = word_count;
    }

    printf("\n%s測驗結束！%s你答對 %d / %d 題\n", C_BOLD, C_RESET, score, count);
    print_progress_bar(score, count);

    if (db_save_score(player, mode_name, score, count)) {
        print_color(C_GREEN, "成績已存入資料庫。\n");
    }
}

/* 選項 3：錯題本子選單 */
static void wrong_book_menu(void)
{
    int c;
    review_wrong_words(WRONG_FILE);
    c = read_int("\n要清空錯題本嗎？(1=清空 0=返回)：", 0, 1);
    if (c == 1) {
        clear_wrong_words(WRONG_FILE);
    }
}

/* 選項 4：查詢單字（用遞迴二分搜尋） */
static void find_word(void)
{
    char key[EN_LEN];
    int pos;

    read_line("請輸入要查的英文單字：", key, sizeof(key));
    to_lower_str(key);

    pos = search_word(words, 0, word_count - 1, key);
    if (pos >= 0) {
        printf("%s%s%s：%s\n", C_CYAN, words[pos].en, C_RESET, words[pos].zh);
    } else {
        printf("單字庫裡找不到「%s」，可以用選項 5 新增喔！\n", key);
    }
}

/* 選項 5：新增單字，存回 JSON */
static void add_word(void)
{
    Word w;

    if (word_count >= MAX_WORDS) {
        print_color(C_RED, "單字庫已滿！\n");
        return;
    }

    read_line("英文：", w.en, EN_LEN);
    to_lower_str(w.en);
    if (strlen(w.en) == 0) {
        return;
    }
    if (search_word(words, 0, word_count - 1, w.en) >= 0) {
        print_color(C_YELLOW, "這個字已經在單字庫裡了。\n");
        return;
    }
    read_line("中文：", w.zh, ZH_LEN);
    if (strlen(w.zh) == 0) {
        return;
    }

    words[word_count] = w;                    /* 放到陣列最後 */
    word_count++;
    sort_words(words, 0, word_count - 1);     /* 重新排序，二分搜尋才找得到 */

    if (save_words(WORDS_FILE, words, word_count)) {
        print_color(C_GREEN, "新增成功，已存回 words.json！\n");
    } else {
        print_color(C_RED, "存檔失敗！\n");
    }
}

int main(void)
{
    char player[32];
    int choice;

    console_init();             /* Windows 中文與顏色設定 */
    srand((unsigned)time(NULL));/* 亂數種子，每次出題順序才會不一樣 */

    /* 1. 讀取單字庫（cJSON） */
    word_count = load_words(WORDS_FILE, words, MAX_WORDS);
    if (word_count <= 0) {
        printf("讀不到單字庫 %s，請確認是在專案資料夾裡執行程式。\n", WORDS_FILE);
        return 1;
    }
    sort_words(words, 0, word_count - 1);   /* 遞迴快速排序 */

    /* 2. 開啟成績資料庫（SQLite） */
    if (!db_open(DB_FILE)) {
        return 1;
    }

    /* 3. 輸入玩家名稱 */
    print_color(C_BOLD, "歡迎來到 單字大挑戰！\n");
    do {
        read_line("請輸入你的暱稱（建議英文）：", player, sizeof(player));
    } while (strlen(player) == 0);

    /* 4. 主選單迴圈 */
    do {
        show_menu(player);
        choice = read_int("請選擇功能：", 0, 6);

        switch (choice) {
        case 1:
        case 2:
            start_quiz(player, choice);
            break;
        case 3:
            wrong_book_menu();
            break;
        case 4:
            find_word();
            break;
        case 5:
            add_word();
            break;
        case 6:
            db_show_history(player);
            db_show_top5();
            break;
        case 0:
            print_color(C_CYAN, "掰掰，明天也要記得背單字！\n");
            break;
        default:
            break;
        }
    } while (choice != 0);

    db_close();
    return 0;
}
