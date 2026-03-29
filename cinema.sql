DROP TABLE IF EXISTS movie_cast, movies, directors, genres, actors CASCADE;

CREATE TABLE directors (
    director_id SERIAL PRIMARY KEY,
    name VARCHAR(100),
    birth_year INT
);

CREATE TABLE genres (
    genre_id SERIAL PRIMARY KEY,
    name VARCHAR(50)
);

CREATE TABLE movies (
    movie_id SERIAL PRIMARY KEY,
    title VARCHAR(100),
    release_year INT,
    director_id INT REFERENCES directors(director_id),
    genre_id INT REFERENCES genres(genre_id)
);

CREATE TABLE actors (
    actor_id SERIAL PRIMARY KEY,
    name VARCHAR(100),
    birth_year INT
);

CREATE TABLE movie_cast (
    movie_id INT REFERENCES movies(movie_id),
    actor_id INT REFERENCES actors(actor_id),
    role VARCHAR(100),
    PRIMARY KEY (movie_id, actor_id)
);

-- Жанры
INSERT INTO genres (name) VALUES ('Драма'), ('Фантастика'), ('Комедия');

-- Режиссёры
INSERT INTO directors (name, birth_year) VALUES
('Кристофер Нолан', 1970),
('Стивен Спилберг', 1946);

-- Актёры
INSERT INTO actors (name, birth_year) VALUES
('Леонардо ДиКаприо', 1974),
('Джозеф Гордон-Левитт', 1981),
('Том Хэнкс', 1956),
('Мэттью Макконахи', 1969);

-- Фильмы
INSERT INTO movies (title, release_year, director_id, genre_id) VALUES
('Начало', 2010, 1, 2),
('Интерстеллар', 2014, 1, 2),
('Форрест Гамп', 1994, 2, 1);

-- Каст
INSERT INTO movie_cast (movie_id, actor_id, role) VALUES
(1, 1, 'Кобб'),
(1, 2, 'Артур'),
(2, 4, 'Джозеф'),
(3, 3, 'Форрест');
