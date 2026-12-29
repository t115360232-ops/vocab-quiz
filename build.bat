@echo off
REM Windows 編譯腳本（需要先安裝 MinGW-w64 的 gcc，並加入 PATH）
REM 雙擊這個檔案，或在命令提示字元輸入 build.bat
chcp 65001 > nul
echo 編譯中，第一次大約需要 1 分鐘，請稍候...
gcc -std=c99 -O2 -Ilib/sqlite -Ilib/cjson -DSQLITE_THREADSAFE=0 -DSQLITE_OMIT_LOAD_EXTENSION src/main.c src/quizlib.c src/word_json.c src/score_db.c src/quiz.c lib/cjson/cJSON.c lib/sqlite/sqlite3.c -o vocab_quiz.exe
if errorlevel 1 (
  echo 編譯失敗，請檢查上面的錯誤訊息。
) else (
  echo 編譯成功！輸入 vocab_quiz.exe 執行。
)
pause
