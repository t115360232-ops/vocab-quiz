/*
 * score_db.c  ── 用 SQLite 存成績
 *
 * 資料表 scores 的欄位：
 *   id        自動編號
 *   player    玩家名稱
 *   mode      測驗模式（選擇題 / 拼字）
 *   score     答對幾題
 *   total     總題數
 *   played_at 測驗時間（SQLite 自動填入現在時間）
 */
#include <stdio.h>
#include "sqlite3.h"
#include "score_db.h"
#include "quizlib.h"

/* static：這個變數只有 score_db.c 看得到，代表「目前開著的資料庫」 */
static sqlite3 *db = NULL;

/* ------------------------------------------------------------
 * db_open：開資料庫 + 建立資料表
 * ------------------------------------------------------------ */
int db_open(const char *path)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS scores ("
        "  id        INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  player    TEXT    NOT NULL,"
        "  mode      TEXT    NOT NULL,"
        "  score     INTEGER NOT NULL,"
        "  total     INTEGER NOT NULL,"
        "  played_at TEXT    DEFAULT (datetime('now','localtime'))"
        ");";
    char *err = NULL;

    /* ★ sqlite3_open：開啟檔案型資料庫，檔案不存在會自動建立 */
    if (sqlite3_open(path, &db) != SQLITE_OK) {
        printf("無法開啟資料庫：%s\n", sqlite3_errmsg(db));
        return 0;
    }

    /* ★ sqlite3_exec：直接執行一段 SQL（這裡用來建表） */
    if (sqlite3_exec(db, sql, NULL, NULL, &err) != SQLITE_OK) {
        printf("建立資料表失敗：%s\n", err);
        sqlite3_free(err);
        return 0;
    }
    return 1;
}

void db_close(void)
{
    if (db != NULL) {
        sqlite3_close(db);     /* ★ 關閉資料庫 */
        db = NULL;
    }
}

/* ------------------------------------------------------------
 * db_save_score：新增一筆成績
 * 使用「預備陳述式」(prepared statement) + ? 參數，
 * 比用字串拼 SQL 更安全，不怕玩家名稱裡有奇怪符號（防 SQL Injection）。
 * ------------------------------------------------------------ */
int db_save_score(const char *player, const char *mode, int score, int total)
{
    const char *sql =
        "INSERT INTO scores (player, mode, score, total) VALUES (?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    int ok;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {   /* ★ 準備 SQL */
        return 0;
    }
    sqlite3_bind_text(stmt, 1, player, -1, SQLITE_TRANSIENT);  /* ★ 填第 1 個 ? */
    sqlite3_bind_text(stmt, 2, mode,   -1, SQLITE_TRANSIENT);  /* ★ 填第 2 個 ? */
    sqlite3_bind_int (stmt, 3, score);                         /* ★ 填第 3 個 ? */
    sqlite3_bind_int (stmt, 4, total);                         /* ★ 填第 4 個 ? */

    ok = (sqlite3_step(stmt) == SQLITE_DONE);                  /* ★ 執行 */
    sqlite3_finalize(stmt);                                    /* ★ 釋放 */
    return ok;
}

/* ------------------------------------------------------------
 * db_show_history：查詢某位玩家最近 10 筆成績
 * sqlite3_step 每呼叫一次就拿到「下一列」資料，
 * 所以用 while 迴圈一直讀到 SQLITE_ROW 以外的值為止。
 * ------------------------------------------------------------ */
void db_show_history(const char *player)
{
    const char *sql =
        "SELECT played_at, mode, score, total FROM scores "
        "WHERE player = ? ORDER BY id DESC LIMIT 10;";
    sqlite3_stmt *stmt;
    int rows = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("查詢失敗：%s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, player, -1, SQLITE_TRANSIENT);

    printf("\n%s【%s 的最近 10 次成績】%s\n", C_CYAN, player, C_RESET);
    print_line();
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        /* ★ sqlite3_column_xxx(stmt, 第幾欄) 取出這一列的資料 */
        const char *time  = (const char *)sqlite3_column_text(stmt, 0);
        const char *mode  = (const char *)sqlite3_column_text(stmt, 1);
        int         score = sqlite3_column_int(stmt, 2);
        int         total = sqlite3_column_int(stmt, 3);

        printf("%s  %-8s %2d/%-2d ", time, mode, score, total);
        print_progress_bar(score, total);
        rows++;
    }
    if (rows == 0) {
        printf("還沒有成績紀錄，快去測驗吧！\n");
    }
    sqlite3_finalize(stmt);
}

/* ------------------------------------------------------------
 * db_show_top5：排行榜（依答對率排序，取前 5 名）
 * 排序交給 SQL 的 ORDER BY 處理。
 * ------------------------------------------------------------ */
void db_show_top5(void)
{
    const char *sql =
        "SELECT player, mode, score, total, "
        "       score * 100 / total AS rate "
        "FROM scores WHERE total > 0 "
        "ORDER BY rate DESC, total DESC, id ASC LIMIT 5;";
    sqlite3_stmt *stmt;
    int rank = 1;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        printf("查詢失敗：%s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n%s【排行榜 TOP 5】%s\n", C_YELLOW, C_RESET);
    print_line();
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("第 %d 名  %-12s %-8s %2d/%-2d  答對率 %d%%\n",
               rank,
               (const char *)sqlite3_column_text(stmt, 0),
               (const char *)sqlite3_column_text(stmt, 1),
               sqlite3_column_int(stmt, 2),
               sqlite3_column_int(stmt, 3),
               sqlite3_column_int(stmt, 4));
        rank++;
    }
    if (rank == 1) {
        printf("目前沒有任何紀錄。\n");
    }
    sqlite3_finalize(stmt);
}
