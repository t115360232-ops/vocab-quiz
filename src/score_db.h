/*
 * score_db.h  ── 成績資料庫模組（課外函式庫二：SQLite）
 * 每次測驗的成績都存進 data/scores.db 這個 SQLite 資料庫。
 */
#ifndef SCORE_DB_H
#define SCORE_DB_H

int  db_open(const char *path);         /* 開啟資料庫（沒有就自動建立），成功回傳 1 */
void db_close(void);                    /* 關閉資料庫 */
int  db_save_score(const char *player, const char *mode,
                   int score, int total);   /* 新增一筆成績 */
void db_show_history(const char *player);   /* 顯示某位玩家最近 10 筆成績 */
void db_show_top5(void);                    /* 顯示全部玩家前 5 名排行榜 */

#endif
