# 單字大挑戰 Vocab Quiz

> 115 高階程式語言實習 期末專題　電子一乙　第 11 組
> YouTube 影片：https://youtu.be/e-4AnjjvkqY?si=Anip8y4QX5N8-ue7

一個在終端機執行的 **英文單字測驗程式**，用 C 語言撰寫。
可以做選擇題、拼字題，答錯的字會自動記到「錯題本」，每次成績存進 SQLite 資料庫並顯示排行榜。

![執行畫面](docs/demo_screenshot.png)

## 功能

| 編號 | 功能 | 用到的技術 |
|---|---|---|
| 1 | 選擇題測驗（看英文選中文，4 選 1） | 陣列、亂數、for / while 迴圈 |
| 2 | 拼字測驗（看中文打英文，每題 2 次機會） | do-while 迴圈、字串處理 |
| 3 | 錯題本（查看 / 清空） | 檔案讀寫 fopen / fprintf / fgets |
| 4 | 查詢單字 | 遞迴二分搜尋 |
| 5 | 新增單字（存回 JSON） | **cJSON**、遞迴快速排序 |
| 6 | 成績紀錄與排行榜 | **SQLite** |

## 專案結構

```
vocab-quiz/
├── src/
│   ├── main.c          主選單（do-while + switch）
│   ├── quizlib.c / .h  ★ 自訂函式庫：彩色輸出、輸入防呆、洗牌、遞迴排序、遞迴搜尋
│   ├── quiz.c / .h     出題、判斷對錯、錯題本檔案讀寫
│   ├── word_json.c / .h 用 cJSON 讀寫單字庫
│   └── score_db.c / .h 用 SQLite 存成績、排行榜
├── lib/
│   ├── cjson/          課外函式庫一：cJSON v1.7.19（MIT 授權）
│   └── sqlite/         課外函式庫二：SQLite 3.54.1 amalgamation（Public Domain）
├── data/words.json     單字庫（40 個字，可自行增加）
├── docs/               流程圖、架構圖、分支圖（.mmd 原始檔與 .png）
├── Makefile            Linux / Mac / MinGW 用
└── build.bat           Windows 雙擊編譯
```

## 編譯與執行

兩個課外函式庫都已經放在 `lib/` 裡，**不用另外安裝**，只要有 gcc 就能編譯。

### Windows（MinGW-w64）

1. 安裝 MinGW-w64（例如透過 [MSYS2](https://www.msys2.org/) 或 Dev-C++ 內建的 gcc），確認在命令提示字元輸入 `gcc --version` 有反應。
2. 在專案資料夾雙擊 `build.bat`（或在命令提示字元執行 `build.bat`）。第一次編譯 SQLite 大約需要 1 分鐘。
3. 執行：`vocab_quiz.exe`
   建議用 **Windows Terminal** 執行，中文與顏色顯示最正常。

### Linux / Mac

```bash
make
./vocab_quiz
```

> 一定要在專案根目錄執行程式，因為程式會讀 `data/words.json`。

## 第三方函式庫授權

- cJSON — Copyright (c) 2009-2017 Dave Gamble and cJSON contributors, MIT License（見 `lib/cjson/LICENSE`）
- SQLite — Public Domain（https://www.sqlite.org/copyright.html）

## 組員分工

| 角色 | 姓名 / 學號 | 負責 | Branch |
|---|---|---|---|
| 組長 | 謝芷瑜 / 115360232 | main.c 主選單、單字庫 words.json、README、Makefile、build.bat、合併分支 | feature-main |
| 組員 | 凌瑞吉 / 115360251 | quizlib.c / .h 自訂函式庫、word_json.c / .h（cJSON） | feature-lib-json |
| 組員 | 凌瑞亮 / 115360250 | score_db.c / .h（SQLite）、quiz.c / .h 測驗與錯題本 | feature-db-quiz |
