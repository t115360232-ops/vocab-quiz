/*
 * word_json.c  ── 用 cJSON 讀寫單字庫
 *
 * words.json 的格式長這樣：
 * {
 *   "words": [
 *     { "en": "apple",  "zh": "蘋果" },
 *     { "en": "banana", "zh": "香蕉" }
 *   ]
 * }
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "word_json.h"

/* ------------------------------------------------------------
 * read_whole_file：把整個檔案讀進一塊記憶體（字串）
 * 步驟：fopen → fseek 到最後量長度 → malloc → fread
 * 回傳的字串用完要 free()。
 * ------------------------------------------------------------ */
static char *read_whole_file(const char *path)
{
    FILE *fp;
    long size;
    char *text;

    fp = fopen(path, "rb");
    if (fp == NULL) {
        return NULL;
    }

    fseek(fp, 0, SEEK_END);       /* 移到檔案最後 */
    size = ftell(fp);             /* 目前位置 = 檔案大小 */
    fseek(fp, 0, SEEK_SET);       /* 再移回開頭 */

    text = (char *)malloc(size + 1);   /* +1 放字串結尾 '\0' */
    if (text != NULL) {
        size = (long)fread(text, 1, size, fp);  /* 實際讀到幾個 byte */
        text[size] = '\0';
    }
    fclose(fp);
    return text;
}

/* ------------------------------------------------------------
 * load_words：用 cJSON 解析 JSON，放進 Word 陣列
 * ------------------------------------------------------------ */
int load_words(const char *path, Word *list, int max)
{
    char  *text;
    cJSON *root;
    cJSON *array;
    cJSON *item;
    int    count = 0;

    text = read_whole_file(path);
    if (text == NULL) {
        return -1;
    }

    root = cJSON_Parse(text);      /* ★ cJSON：把字串解析成 JSON 樹 */
    free(text);
    if (root == NULL) {
        printf("JSON 格式錯誤：%s\n", cJSON_GetErrorPtr());
        return -1;
    }

    array = cJSON_GetObjectItem(root, "words");   /* ★ 取出 "words" 陣列 */

    /* ★ cJSON_ArrayForEach：一個一個走過陣列裡的物件 */
    cJSON_ArrayForEach(item, array) {
        cJSON *en = cJSON_GetObjectItem(item, "en");
        cJSON *zh = cJSON_GetObjectItem(item, "zh");

        if (count >= max) {
            break;                 /* 陣列滿了就停 */
        }
        /* 確認兩個欄位都是字串才收 */
        if (cJSON_IsString(en) && cJSON_IsString(zh)) {
            strncpy(list[count].en, en->valuestring, EN_LEN - 1);
            list[count].en[EN_LEN - 1] = '\0';
            strncpy(list[count].zh, zh->valuestring, ZH_LEN - 1);
            list[count].zh[ZH_LEN - 1] = '\0';
            to_lower_str(list[count].en);   /* 統一小寫，方便排序與搜尋 */
            count++;
        }
    }

    cJSON_Delete(root);            /* ★ 用完一定要釋放記憶體 */
    return count;
}

/* ------------------------------------------------------------
 * save_words：把 Word 陣列做成 JSON，寫回檔案
 * ------------------------------------------------------------ */
int save_words(const char *path, const Word *list, int n)
{
    cJSON *root;
    cJSON *array;
    char  *text;
    FILE  *fp;
    int    i;

    root  = cJSON_CreateObject();                    /* ★ 建立 { } */
    array = cJSON_AddArrayToObject(root, "words");   /* ★ 在裡面加 "words": [ ] */

    for (i = 0; i < n; i++) {
        cJSON *obj = cJSON_CreateObject();
        cJSON_AddStringToObject(obj, "en", list[i].en);   /* ★ "en": "..." */
        cJSON_AddStringToObject(obj, "zh", list[i].zh);   /* ★ "zh": "..." */
        cJSON_AddItemToArray(array, obj);
    }

    text = cJSON_Print(root);      /* ★ 把 JSON 樹轉成漂亮排版的字串 */
    cJSON_Delete(root);
    if (text == NULL) {
        return 0;
    }

    fp = fopen(path, "wb");
    if (fp == NULL) {
        cJSON_free(text);
        return 0;
    }
    fputs(text, fp);
    fputc('\n', fp);
    fclose(fp);
    cJSON_free(text);
    return 1;
}
