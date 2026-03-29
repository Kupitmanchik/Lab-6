#include "queries.h"
#include <iostream>

int main() {
    PGconn* conn = PQconnectdb("host=localhost dbname=cinema user=postgres password=1234");
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Ошибка подключения: " << PQerrorMessage(conn) << "\n";
        return 1;
    }

    int choice;
    do {
        std::cout << "\n=== МЕНЮ ===\n"
                  << "1. Показать все фильмы\n"
                  << "2. Фильмы с жанрами и режиссёрами\n"
                  << "3. Кол-во фильмов по жанрам\n"
                  << "4. Актёры в фильме\n"
                  << "5. Фильмы с актёром\n"
                  << "6. Режиссёры с более 3 фильмами\n"
                  << "7. Кол-во актёров в фильмах\n"
                  << "8. Фильмы с актёрами до года\n"
                  << "9. Фильмы по жанру и режиссёру\n"
                  << "10. Средний возраст актёров\n"
                  << "11. Добавить фильм\n"
                  << "12. Добавить актёра\n"
                  << "13. Добавить режиссёра\n"
                  << "14. Добавить жанр\n"
                  << "15. Показать все жанры\n"
                  << "16. Показать всех режиссёров\n"
                  << "17. Показать всех актёров\n"
                  // ---------------------
                  << "0. Выход\n"
                  << "Выбор: ";
        std::cin >> choice;

        switch (choice) {
            case 1: showAllMovies(conn); break;
            case 2: showMoviesWithGenresAndDirectors(conn); break;
            case 3: countMoviesByGenre(conn); break;
            case 4: {
                std::string title;
                std::cin.ignore();
                std::cout << "Название фильма: ";
                std::getline(std::cin, title);
                showActorsInMovie(conn, title);
                break;
            }
            case 5: {
                std::string actor;
                std::cin.ignore();
                std::cout << "Имя актёра: ";
                std::getline(std::cin, actor);
                showMoviesWithActor(conn, actor);
                break;
            }
            case 6: directorsWithMoreThanThreeMovies(conn); break;
            case 7: actorCountPerMovie(conn); break;
            case 8: {
                int year;
                std::cout << "Введите год: ";
                std::cin >> year;
                moviesWithActorsBornBefore(conn, year);
                break;
            }
            case 9: genreDirectorMovieCount(conn); break;
            case 10: averageActorAgePerMovie(conn); break;
            case 11: addMovie(conn); break;
            case 12: addActor(conn); break;
            case 13: addDirector(conn); break;
            case 14: addGenre(conn); break;
            case 15: showAllGenres(conn); break;
            case 16: showAllDirectors(conn); break;
            case 17: showAllActors(conn); break;
            case 0: std::cout << "Выход...\n"; break;
            default: std::cout << "Неверный выбор!\n";
        }
    } while (choice != 0);

    PQfinish(conn);
    return 0;
}
