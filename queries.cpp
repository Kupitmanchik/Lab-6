#include "queries.h"
#include <iostream>
#include <vector>
#include <string>
#include <locale>
#include <codecvt>
#include <sstream>
#include <iomanip>

int getVisualLength(const std::string& s) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    std::wstring ws = conv.from_bytes(s);
    return static_cast<int>(ws.length());
}

std::string repeat(const std::string& str, int n) {
    if (n <= 0) return "";
    std::string res;
    res.reserve(str.size() * n);
    while (n--) res += str;
    return res;
}

void printCell(const std::string& content, int targetWidth) {
    int visualLen = getVisualLength(content);
    int padding = targetWidth - visualLen;
    if (padding < 0) padding = 0;
    std::cout << "| " << content << repeat(" ", padding);
}

void printResult(PGresult* res) {
    ExecStatusType status = PQresultStatus(res);

    if (status == PGRES_COMMAND_OK) {
        std::cout << "Операция выполнена успешно.\n";
        return;
    }

    if (status != PGRES_TUPLES_OK) {
        std::cerr << "Ошибка: " << PQresultErrorMessage(res) << std::endl;
        return;
    }

    int rows = PQntuples(res);
    int cols = PQnfields(res);
    std::vector<int> widths(cols, 0);

    for (int j = 0; j < cols; ++j) {
        widths[j] = getVisualLength(PQfname(res, j));
        for (int i = 0; i < rows; ++i) {
            int len = getVisualLength(PQgetvalue(res, i, j));
            if (len > widths[j]) widths[j] = len;
        }
        widths[j] += 2;
    }

    auto printDiv = [&](char l, char m, char r, char h) {
        std::cout << l;
        for (int j = 0; j < cols; ++j) {
            std::cout << repeat(std::string(1, h), widths[j] + 1);
            if (j < cols - 1) std::cout << m;
        }
        std::cout << r << "\n";
        };

    std::cout << "\n";
    printDiv('+', '+', '+', '-');

    for (int j = 0; j < cols; ++j) {
        printCell(PQfname(res, j), widths[j]);
    }
    std::cout << "|\n";

    printDiv('+', '+', '+', '-');

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            printCell(PQgetvalue(res, i, j), widths[j]);
        }
        std::cout << "|\n";
    }
    printDiv('+', '+', '+', '-');
    std::cout << std::endl;
}

void execAndPrint(PGconn* conn, const char* query) {
    PGresult* res = PQexec(conn, query);
    printResult(res);
    PQclear(res);
}

void execAndPrintParams(PGconn* conn, const char* query, int nParams,
    const char* const* params) {
    PGresult* res = PQexecParams(conn, query, nParams, nullptr,
        params, nullptr, nullptr, 0);
    printResult(res);
    PQclear(res);
}

// Функции запросов
void showAllMovies(PGconn* conn) {
    execAndPrint(conn, "SELECT title FROM movies");
}

void showMoviesWithGenresAndDirectors(PGconn* conn) {
    execAndPrint(conn,
        "SELECT m.title, g.name AS genre, d.name AS director "
        "FROM movies m "
        "JOIN genres g ON m.genre_id = g.genre_id "
        "JOIN directors d ON m.director_id = d.director_id");
}

void countMoviesByGenre(PGconn* conn) {
    execAndPrint(conn,
        "SELECT g.name, COUNT(*) FROM movies m "
        "JOIN genres g ON m.genre_id = g.genre_id "
        "GROUP BY g.name");
}

void showActorsInMovie(PGconn* conn, const std::string& title) {
    std::string query =
        "SELECT a.name, mc.role FROM actors a "
        "JOIN movie_cast mc ON a.actor_id = mc.actor_id "
        "JOIN movies m ON mc.movie_id = m.movie_id "
        "WHERE m.title = '" + title + "'";
    execAndPrint(conn, query.c_str());
}

void showMoviesWithActor(PGconn* conn, const std::string& actorName) {
    std::string query =
        "SELECT m.title, m.release_year, mc.role FROM movies m "
        "JOIN movie_cast mc ON m.movie_id = mc.movie_id "
        "JOIN actors a ON mc.actor_id = a.actor_id "
        "WHERE a.name = '" + actorName + "'";
    execAndPrint(conn, query.c_str());
}

void directorsWithMoreThanThreeMovies(PGconn* conn) {
    execAndPrint(conn,
        "SELECT d.name, COUNT(*) FROM movies m "
        "JOIN directors d ON m.director_id = d.director_id "
        "GROUP BY d.name HAVING COUNT(*) > 3");
}

void actorCountPerMovie(PGconn* conn) {
    execAndPrint(conn,
        "SELECT m.title, COUNT(mc.actor_id) FROM movies m "
        "LEFT JOIN movie_cast mc ON m.movie_id = mc.movie_id "
        "GROUP BY m.title");
}

void moviesWithActorsBornBefore(PGconn* conn, int year) {
    std::string query =
        "SELECT DISTINCT m.title, m.release_year FROM movies m "
        "JOIN movie_cast mc ON m.movie_id = mc.movie_id "
        "JOIN actors a ON mc.actor_id = a.actor_id "
        "WHERE a.birth_year < " + std::to_string(year) + " "
        "ORDER BY m.release_year";
    execAndPrint(conn, query.c_str());
}

void genreDirectorMovieCount(PGconn* conn) {
    execAndPrint(conn,
        "SELECT d.name AS director, g.name AS genre, COUNT(*) "
        "FROM movies m "
        "JOIN directors d ON m.director_id = d.director_id "
        "JOIN genres g ON m.genre_id = g.genre_id "
        "GROUP BY d.name, g.name");
}

void averageActorAgePerMovie(PGconn* conn) {
    execAndPrint(conn,
        "SELECT m.title, AVG(2025 - a.birth_year) AS avg_age "
        "FROM movies m "
        "JOIN movie_cast mc ON m.movie_id = mc.movie_id "
        "JOIN actors a ON mc.actor_id = a.actor_id "
        "GROUP BY m.title");
}

void addMovie(PGconn* conn) {
    std::string title;
    int year, director_id, genre_id;

    std::cin.ignore();
    std::cout << "Название фильма: ";
    std::getline(std::cin, title);
    std::cout << "Год выпуска: ";
    std::cin >> year;
    std::cout << "ID режиссёра: ";
    std::cin >> director_id;
    std::cout << "ID жанра: ";
    std::cin >> genre_id;

    std::string query = "INSERT INTO movies (title, release_year, director_id, genre_id) VALUES ('" +
        title + "', " + std::to_string(year) + ", " + std::to_string(director_id) + ", " + std::to_string(genre_id) + ")";
    PGresult* res = PQexec(conn, query.c_str());
    printResult(res);
    PQclear(res);
}

void addActor(PGconn* conn) {
    std::string name;
    int year;
    std::cin.ignore();
    std::cout << "Имя актёра: ";
    std::getline(std::cin, name);
    std::cout << "Год рождения: ";
    std::cin >> year;

    std::string query = "INSERT INTO actors (name, birth_year) VALUES ('" + name + "', " + std::to_string(year) + ")";
    PGresult* res = PQexec(conn, query.c_str());
    printResult(res);
    PQclear(res);
}

void addDirector(PGconn* conn) {
    std::string name;
    int year;
    std::cin.ignore();
    std::cout << "Имя режиссёра: ";
    std::getline(std::cin, name);
    std::cout << "Год рождения: ";
    std::cin >> year;
    std::string query = "INSERT INTO directors (name, birth_year) VALUES ('" + name + "', " + std::to_string(year) + ")";
    PGresult* res = PQexec(conn, query.c_str());
    printResult(res);
    PQclear(res);
}

void addGenre(PGconn* conn) {
    std::string name;
    std::cin.ignore();
    std::cout << "Название жанра: ";
    std::getline(std::cin, name);
    
    std::string query = "INSERT INTO genres (name) VALUES ('" + name + "')";
    PGresult* res = PQexec(conn, query.c_str());
    printResult(res);
    PQclear(res);
}

void showAllGenres(PGconn* conn) {
    execAndPrint(conn, "SELECT * FROM genres ORDER BY genre_id");
}

void showAllDirectors(PGconn* conn) {
    execAndPrint(conn, "SELECT * FROM directors ORDER BY director_id");
}

void showAllActors(PGconn* conn) {
    execAndPrint(conn, "SELECT * FROM actors ORDER BY actor_id");
}
