# Makefile：在 Linux / Mac / MinGW 下輸入 make 就能編譯
# sqlite3.c 很大，第一次編譯會比較久（約 30 秒～1 分鐘），之後就很快。
CC      = gcc
CFLAGS  = -std=c99 -Wall -O2 -Ilib/sqlite -Ilib/cjson
# 關掉 SQLite 的多執行緒與外掛功能，這樣就不需要額外連結 pthread / dl
SQLFLAGS = -DSQLITE_THREADSAFE=0 -DSQLITE_OMIT_LOAD_EXTENSION

SRC = src/main.c src/quizlib.c src/word_json.c src/score_db.c src/quiz.c
OBJ = $(SRC:.c=.o) lib/cjson/cJSON.o lib/sqlite/sqlite3.o

TARGET = vocab_quiz

$(TARGET): $(OBJ)
	$(CC) -o $@ $(OBJ) -lm

lib/sqlite/sqlite3.o: lib/sqlite/sqlite3.c
	$(CC) -O2 $(SQLFLAGS) -c $< -o $@

lib/cjson/cJSON.o: lib/cjson/cJSON.c
	$(CC) -std=c99 -O2 -c $< -o $@

src/%.o: src/%.c src/*.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o lib/cjson/*.o lib/sqlite/*.o $(TARGET) $(TARGET).exe
