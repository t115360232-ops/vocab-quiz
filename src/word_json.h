/*
 * word_json.h  ── 單字庫讀寫模組（課外函式庫一：cJSON）
 * 單字庫存在 data/words.json，用 cJSON 解析與產生 JSON。
 */
#ifndef WORD_JSON_H
#define WORD_JSON_H

#include "quizlib.h"

/* 從 JSON 檔讀單字到 list 陣列，回傳讀到幾個字；失敗回傳 -1 */
int load_words(const char *path, Word *list, int max);

/* 把 list 陣列裡的 n 個單字寫回 JSON 檔，成功回傳 1，失敗回傳 0 */
int save_words(const char *path, const Word *list, int n);

#endif
