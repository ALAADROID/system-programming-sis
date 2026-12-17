#include "database.hpp"
#include <iostream>

using namespace std;

Database::Database(
    const string& host,
    const string& port,
    const string& dbName,
    const string& user,
    const string& password
)
    : connection_(
        "host=" + host +
        " port=" + port +
        " dbname=" + dbName +
        " user=" + user +
        " password=" + password
    ) {
}

bool Database::isConnected() const {
    return connection_.is_open();
}

void Database::createTable() {
    pqxx::work txn(connection_);

    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id SERIAL PRIMARY KEY, "
        "name VARCHAR(100) NOT NULL, "
        "email VARCHAR(150) UNIQUE NOT NULL, "
        "age INTEGER NOT NULL CHECK (age > 0 AND age <= 120)"
        ")"
    );

    txn.commit();
}

void Database::addStudent(const string& name, const string& email, int age) {
    pqxx::work txn(connection_);

    txn.exec_params(
        "INSERT INTO students (name, email, age) VALUES ($1, $2, $3)",
        name, email, age
    );

    txn.commit();
}

void Database::listStudents() {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec(
        "SELECT id, name, email, age FROM students ORDER BY id"
    );

    if (result.empty()) {
        cout << "No students found.\n";
    }

    for (const auto& row : result) {
        cout << "\nID: " << row["id"].as<int>()
             << "\nName: " << row["name"].as<string>()
             << "\nEmail: " << row["email"].as<string>()
             << "\nAge: " << row["age"].as<int>()
             << "\n----------------------\n";
    }

    txn.commit();
}

void Database::updateStudent(
    int id, const string& name, const string& email, int age
) {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec_params(
        "UPDATE students SET name = $1, email = $2, age = $3 WHERE id = $4",
        name, email, age, id
    );

    txn.commit();

    if (result.affected_rows() == 0)
        cout << "Student not found.\n";
    else
        cout << "Student updated successfully!\n";
}

void Database::deleteStudent(int id) {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    txn.commit();

    if (result.affected_rows() == 0)
        cout << "Student not found.\n";
    else
        cout << "Student deleted successfully!\n";
}
