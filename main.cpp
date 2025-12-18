#include <iostream>
#include <pqxx/pqxx> 
#include <string>
#include <vector>

// используем namespace std, как требовалось
using namespace std;

// функция для красивого вывода результатов запроса select
void print_result(pqxx::result R, string title) {
    cout << "--- " << title << " ---" << endl;
    
    // если результат пустой
    if (R.empty()) {
        cout << "нет данных." << endl;
        cout << endl;
        return;
    }

    // вывод заголовков столбцов
    for (int i = 0; i < R.columns(); ++i) {
        cout << R.column_name(i) << "\t";
    }
    cout << endl;

    // вывод строк
    for (auto row : R) {
        for (auto field : row) {
            cout << field.c_str() << "\t";
        }
        cout << endl;
    }
    cout << "---------------------------------" << endl << endl;
}

int main() {
    try {
        // строка подключения (замените данные на свои!)
        string connection_str = "dbname=phonebook user=postgres password=postgres host=localhost port=5432";
        
        // подключение к бд
        pqxx::connection C(connection_str);
        
        if (C.is_open()) {
            cout << "успешное подключение к базе данных: " << C.dbname() << endl << endl;
        } else {
            cout << "не удалось подключиться к базе данных." << endl;
            return 1;
        }
        
        
        // создание транзакции для выполнения запросов
        pqxx::work W(C);

        // запрос для получения списка таблиц
        string q_tables = 
            "SELECT table_name "
            "FROM information_schema.tables "
            "WHERE table_schema = 'public' "
            "AND table_type = 'BASE TABLE';";

        pqxx::result r_tables = W.exec(q_tables);
        print_result(r_tables, "Список таблиц в БД");

        // --- 10 запросов согласно заданию ---

        // запрос 1: простой select всех людей
        // цель: получить список всех контактов
        pqxx::result r1 = W.exec("SELECT first_name, last_name FROM people;");
        print_result(r1, "1. все контакты");

        // запрос 2: использование inner join
        // цель: показать людей и их категории (связь двух таблиц)
        string q2 = 
            "SELECT p.last_name, c.name as category "
            "FROM people p "
            "INNER JOIN categories c ON p.category_id = c.id;";
        pqxx::result r2 = W.exec(q2);
        print_result(r2, "2. контакты с категориями (INNER JOIN)");

        // запрос 3: использование left join и where
        // цель: найти людей, живущих в москве, и показать их адреса
        string q3 = 
            "SELECT p.last_name, a.city, a.street "
            "FROM people p "
            "LEFT JOIN addresses a ON p.id = a.person_id "
            "WHERE a.city = 'Москва';";
        pqxx::result r3 = W.exec(q3);
        print_result(r3, "3. контакты из москвы (WHERE)");

        // запрос 4: сложный запрос с тройным join
        // цель: вывести полное досье: имя, телефон и тип телефона
        string q4 = 
            "SELECT p.last_name, ph.phone_number, pt.type_name "
            "FROM people p "
            "JOIN phones ph ON p.id = ph.person_id "
            "JOIN phone_types pt ON ph.type_id = pt.id "
            "ORDER BY p.last_name;";
        pqxx::result r4 = W.exec(q4);
        print_result(r4, "4. телефоны и их типы (Multi-JOIN)");

        // запрос 5: агрегатная функция count
        // цель: посчитать количество людей в каждой категории
        string q5 = 
            "SELECT c.name, COUNT(p.id) as people_count "
            "FROM categories c "
            "LEFT JOIN people p ON c.id = p.category_id "
            "GROUP BY c.name;";
        pqxx::result r5 = W.exec(q5);
        print_result(r5, "5. статистика по категориям (AGGREGATE)");

        // запрос 6: использование having
        // цель: найти категории, в которых больше 1 человека
        string q6 = 
            "SELECT c.name, COUNT(p.id) "
            "FROM categories c "
            "JOIN people p ON c.id = p.category_id "
            "GROUP BY c.name "
            "HAVING COUNT(p.id) > 1;";
        pqxx::result r6 = W.exec(q6);
        print_result(r6, "6. популярные категории (HAVING)");

        // запрос 7: вложенный запрос (подзапрос)
        // цель: найти телефоны людей, у которых фамилия иванов
        string q7 = 
            "SELECT phone_number FROM phones "
            "WHERE person_id = (SELECT id FROM people WHERE last_name = 'Иванов' LIMIT 1);";
        pqxx::result r7 = W.exec(q7);
        print_result(r7, "7. телефон иванова (SUBQUERY)");

        // запрос 8: добавление данных (INSERT)
        // цель: добавить новую категорию
        cout << "--- 8. добавление новой категории ---" << endl;
        W.exec("INSERT INTO categories (name) VALUES ('Коллеги');");
        cout << "категория 'Коллеги' добавлена." << endl << endl;

        // запрос 9: обновление данных (UPDATE)
        // цель: изменить фамилию человека
        cout << "--- 9. обновление фамилии ---" << endl;
        W.exec("UPDATE people SET last_name = 'Смирнова' WHERE last_name = 'Сидорова';");
        cout << "фамилия изменена." << endl << endl;

        // запрос 10: удаление данных (DELETE)
        // цель: удалить конкретный телефон
        cout << "--- 10. удаление телефона ---" << endl;
        W.exec("DELETE FROM phones WHERE phone_number = '89005554433';");
        cout << "телефон удален." << endl << endl;

        // подтверждение транзакции (сохранение изменений insert/update/delete)
        W.commit();
        cout << "все операции успешно выполнены." << endl;

    } catch (const exception &e) {
        // обработка ошибок
        cerr << "произошла ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}