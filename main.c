#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

static void print_json_escaped(const char *str) {
    putchar('"');
    for (const char *p = str; p && *p; p++) {
        if (*p == '"' || *p == '\\') putchar('\\');
        if (*p == '\n') { printf("\\n"); continue; }
        if (*p == '\r') continue;
        putchar(*p);
    }
    putchar('"');
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *err_msg = NULL;

    if (sqlite3_open("my_trips.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    const char *sql_init =
        "CREATE TABLE IF NOT EXISTS trips ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "destination TEXT NOT NULL, "
        "date TEXT NOT NULL, "
        "highlights TEXT NOT NULL, "
        "rating INTEGER CHECK(rating >= 1 AND rating <= 5));";
    sqlite3_exec(db, sql_init, 0, 0, &err_msg);

    if (argc == 2 && strcmp(argv[1], "--json") == 0) {
        sqlite3_stmt *stmt;
        const char *sql = "SELECT id, destination, date, highlights, rating FROM trips ORDER BY id DESC;";
        printf("[");
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            int first = 1;
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                if (!first) printf(",");
                first = 0;
                printf("{\"id\":%d,\"destination\":", sqlite3_column_int(stmt, 0));
                print_json_escaped((const char *)sqlite3_column_text(stmt, 1));
                printf(",\"date\":");
                print_json_escaped((const char *)sqlite3_column_text(stmt, 2));
                printf(",\"highlights\":");
                print_json_escaped((const char *)sqlite3_column_text(stmt, 3));
                printf(",\"rating\":%d}", sqlite3_column_int(stmt, 4));
            }
            sqlite3_finalize(stmt);
        }
        printf("]\n");
    } else if (argc == 6 && strcmp(argv[1], "--add") == 0) {
        sqlite3_stmt *stmt;
        const char *sql = "INSERT INTO trips (destination, date, highlights, rating) VALUES (?, ?, ?, ?);";
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, argv[2], -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, argv[3], -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 3, argv[4], -1, SQLITE_STATIC);
            sqlite3_bind_int(stmt, 4, atoi(argv[5]));
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            printf("{\"status\":\"added\"}\n");
        }
    } else if (argc == 7 && strcmp(argv[1], "--edit") == 0) {
        sqlite3_stmt *stmt;
        const char *sql = "UPDATE trips SET destination=?, date=?, highlights=?, rating=? WHERE id=?;";
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, argv[3], -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, argv[4], -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 3, argv[5], -1, SQLITE_STATIC);
            sqlite3_bind_int(stmt, 4, atoi(argv[6]));
            sqlite3_bind_int(stmt, 5, atoi(argv[2]));
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            printf("{\"status\":\"updated\"}\n");
        }
    } else if (argc == 3 && strcmp(argv[1], "--delete") == 0) {
        sqlite3_stmt *stmt;
        const char *sql = "DELETE FROM trips WHERE id=?;";
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
            sqlite3_bind_int(stmt, 1, atoi(argv[2]));
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            printf("{\"status\":\"deleted\"}\n");
        }
    }

    sqlite3_close(db);
    return 0;
}
