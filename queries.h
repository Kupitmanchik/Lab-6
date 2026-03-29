#ifndef QUERIES_H
#define QUERIES_H

#include <string>
#include <libpq-fe.h>

void showAllMovies(PGconn* conn);
void showMoviesWithGenresAndDirectors(PGconn* conn);
void countMoviesByGenre(PGconn* conn);
void showActorsInMovie(PGconn* conn, const std::string& title);
void showMoviesWithActor(PGconn* conn, const std::string& actorName);
void directorsWithMoreThanThreeMovies(PGconn* conn);
void actorCountPerMovie(PGconn* conn);
void moviesWithActorsBornBefore(PGconn* conn, int year);
void genreDirectorMovieCount(PGconn* conn);
void averageActorAgePerMovie(PGconn* conn);
void addMovie(PGconn* conn);
void addActor(PGconn* conn);
void addDirector(PGconn* conn);
void addGenre(PGconn* conn);
void showAllGenres(PGconn* conn);
void showAllDirectors(PGconn* conn);
void showAllActors(PGconn* conn);

#endif
