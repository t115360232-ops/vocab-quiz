/*
 * quiz.c  ── 測驗模組的實作
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quiz.h"

/* ------------------------------------------------------------
 * save_wrong_word：把答錯的單字「附加」到錯題本
 * 檔案格式：一行一個字，用 | 隔開，例如
 *   apple|蘋果
 * "a" 模式 = append，寫在檔案最後面，不會蓋掉舊資料。
 * ------------------------------------------------------------ */
static void save_wrong_word(const char *wrong_path, const Word *w)
{
    FILE *fp = fopen(wrong_path, "a");
    if (fp == NULL) {
        printf("無法寫入錯題本！\n");
        return;
    }
    fprintf(fp, "%s|%s\n", w->en, w->zh);
    fclose(fp);
}

/* ------------------------------------------------------------
 * make_questions：從單字庫複製一份再洗牌，當作題目順序
 * 用複製的，原本排序好的單字庫才不會被打亂。
 * ------------------------------------------------------------ */
static void make_questions(const Word *list, int n, Word *questions)
{
    int i;
    for (i = 0; i < n; i++) {
        questions[i] = list[i];
    }
    shuffle_words(questions, n);
}

/* ============================================================
 * quiz_choice：選擇題（看英文選中文）
 * ============================================================ */
int quiz_choice(const Word *list, int n, int count, const char *wrong_path)
{
    Word questions[MAX_WORDS];
    int q, i, k;
    int score = 0;

    if (n < 4) {
        printf("單字太少，至少要 4 個字才能出選擇題！\n");
        return 0;
    }
    if (count > n) {
        count = n;
    }
    make_questions(list, n, questions);

    for (q = 0; q < count; q++) {
        const Word *ans = &questions[q];   /* 這一題的正確答案（指標指向它） */
        int options[4];                    /* 4 個選項在 list 裡的位置 */
        int correct_pos = rand() % 4;      /* 正確答案放在第幾個選項 */
        int choice;

        /* 1. 先挑出 3 個「不是正確答案、也不重複」的錯誤選項 */
        k = 0;
        while (k < 4) {
            int r = rand() % n;
            int repeated = 0;

            if (k == correct_pos) {        /* 這格留給正確答案 */
                options[k] = -1;
                k++;
                continue;
            }
            if (strcmp(list[r].en, ans->en) == 0) {
                continue;                  /* 抽到正確答案，重抽 */
            }
            for (i = 0; i < k; i++) {      /* 檢查有沒有跟前面重複 */
                if (options[i] == r) {
                    repeated = 1;
                }
            }
            if (!repeated) {
                options[k] = r;
                k++;
            }
        }

        /* 2. 印出題目和選項 */
        printf("\n%s第 %d/%d 題：%s%s%s\n", C_BOLD, q + 1, count, C_CYAN, ans->en, C_RESET);
        for (i = 0; i < 4; i++) {
            if (i == correct_pos) {
                printf("  (%d) %s\n", i + 1, ans->zh);
            } else {
                printf("  (%d) %s\n", i + 1, list[options[i]].zh);
            }
        }

        /* 3. 讀答案並判斷對錯 */
        choice = read_int("你的答案 (1-4)：", 1, 4);
        if (choice - 1 == correct_pos) {
            print_color(C_GREEN, "答對了！\n");
            score++;
        } else {
            printf("%s答錯了！%s正確答案是 (%d) %s\n",
                   C_RED, C_RESET, correct_pos + 1, ans->zh);
            save_wrong_word(wrong_path, ans);
        }
    }
    return score;
}

/* ============================================================
 * quiz_spelling：拼字題（看中文打英文）
 * ============================================================ */
int quiz_spelling(const Word *list, int n, int count, const char *wrong_path)
{
    Word questions[MAX_WORDS];
    char input[EN_LEN];
    int q;
    int score = 0;

    if (count > n) {
        count = n;
    }
    make_questions(list, n, questions);

    for (q = 0; q < count; q++) {
        const Word *ans = &questions[q];
        int tries = 0;           /* 每題可以試 2 次 */
        int correct = 0;

        printf("\n%s第 %d/%d 題：%s%s%s（第一個字母：%c，共 %d 個字母）\n",
               C_BOLD, q + 1, count, C_CYAN, ans->zh, C_RESET,
               ans->en[0], (int)strlen(ans->en));

        /* do-while：至少會先問一次，答錯而且還有機會就再問 */
        do {
            read_line("請輸入英文：", input, sizeof(input));
            to_lower_str(input);
            tries++;
            if (strcmp(input, ans->en) == 0) {
                correct = 1;
            } else if (tries < 2) {
                print_color(C_YELLOW, "不對喔，再試一次！\n");
            }
        } while (!correct && tries < 2);

        if (correct) {
            print_color(C_GREEN, "答對了！\n");
            score++;
        } else {
            printf("%s答錯了！%s正確答案是 %s\n", C_RED, C_RESET, ans->en);
            save_wrong_word(wrong_path, ans);
        }
    }
    return score;
}

/* ============================================================
 * review_wrong_words：讀取錯題本並顯示
 * 用 fgets 一行一行讀，再用 sscanf 依 | 拆成英文和中文。
 * ============================================================ */
void review_wrong_words(const char *wrong_path)
{
    FILE *fp;
    char line[128];
    char en[EN_LEN];
    char zh[ZH_LEN];
    int count = 0;

    fp = fopen(wrong_path, "r");
    if (fp == NULL) {
        print_color(C_GREEN, "錯題本是空的，太厲害了！\n");
        return;
    }

    printf("\n%s【錯題本】%s\n", C_RED, C_RESET);
    print_line();
    while (fgets(line, sizeof(line), fp) != NULL) {
        /* %31[^|] = 讀到 | 為止（最多 31 字元）；%63[^\n] = 讀到換行為止 */
        if (sscanf(line, "%31[^|]|%63[^\r\n]", en, zh) == 2) {
            count++;
            printf("%2d. %-15s %s\n", count, en, zh);
        }
    }
    fclose(fp);

    if (count == 0) {
        print_color(C_GREEN, "錯題本是空的，太厲害了！\n");
    } else {
        printf("共 %d 筆，多看幾次就會記住了！\n", count);
    }
}

/* 清空錯題本："w" 模式開檔會把舊內容全部清掉 */
void clear_wrong_words(const char *wrong_path)
{
    FILE *fp = fopen(wrong_path, "w");
    if (fp != NULL) {
        fclose(fp);
    }
    print_color(C_GREEN, "錯題本已清空。\n");
}
