/*
 * quiz.h  ── 測驗模組
 * 負責出題、判斷對錯，答錯的單字寫進「錯題本」文字檔。
 */
#ifndef QUIZ_H
#define QUIZ_H

#include "quizlib.h"

/* 選擇題：看英文選中文（4 選 1），回傳答對題數 */
int  quiz_choice(const Word *list, int n, int count, const char *wrong_path);

/* 拼字題：看中文打英文，回傳答對題數 */
int  quiz_spelling(const Word *list, int n, int count, const char *wrong_path);

/* 錯題本：讀檔顯示 / 清空 */
void review_wrong_words(const char *wrong_path);
void clear_wrong_words(const char *wrong_path);

#endif
