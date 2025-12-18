-- создание таблиц

-- 1. категории контактов
CREATE TABLE categories (
    id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL
);

-- 2. люди (основная таблица)
CREATE TABLE people (
    id SERIAL PRIMARY KEY,
    first_name VARCHAR(50) NOT NULL,
    last_name VARCHAR(50) NOT NULL,
    category_id INT REFERENCES categories(id) ON DELETE SET NULL
);

-- 3. типы телефонов (справочник)
CREATE TABLE phone_types (
    id SERIAL PRIMARY KEY,
    type_name VARCHAR(20) NOT NULL
);

-- 4. телефоны (связь с людьми и типами)
CREATE TABLE phones (
    id SERIAL PRIMARY KEY,
    phone_number VARCHAR(20) NOT NULL,
    person_id INT REFERENCES people(id) ON DELETE CASCADE,
    type_id INT REFERENCES phone_types(id)
);

-- 5. адреса
CREATE TABLE addresses (
    id SERIAL PRIMARY KEY,
    city VARCHAR(50),
    street VARCHAR(100),
    person_id INT REFERENCES people(id) ON DELETE CASCADE
);

-- заполнение тестовыми данными
INSERT INTO categories (name) VALUES ('Семья'), ('Работа'), ('Друзья');
INSERT INTO phone_types (type_name) VALUES ('Мобильный'), ('Домашний'), ('Рабочий');

INSERT INTO people (first_name, last_name, category_id) VALUES 
('Иван', 'Иванов', 1),
('Петр', 'Петров', 2),
('Анна', 'Сидорова', 3),
('Мария', 'Кузнецова', 2);

INSERT INTO phones (phone_number, person_id, type_id) VALUES 
('89001112233', 1, 1),
('84951234567', 1, 2),
('89998887766', 2, 3),
('89005554433', 3, 1);

INSERT INTO addresses (city, street, person_id) VALUES 
('Москва', 'ул. Ленина, 1', 1),
('Москва', 'ул. Тверская, 10', 2),
('Санкт-Петербург', 'Невский пр., 5', 3);