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
        "surname VARCHAR(100) NOT NULL DEFAULT '', "
        "department VARCHAR(100) NOT NULL DEFAULT '', "
        "email VARCHAR(150) UNIQUE NOT NULL"
        ")"
    );

    txn.exec(
        "ALTER TABLE students "
        "ADD COLUMN IF NOT EXISTS surname VARCHAR(100) NOT NULL DEFAULT ''"
    );

    txn.exec(
        "ALTER TABLE students "
        "ADD COLUMN IF NOT EXISTS department VARCHAR(100) NOT NULL DEFAULT ''"
    );

    txn.exec(
    "ALTER TABLE students DROP COLUMN IF EXISTS age"
    );

    txn.commit();
}

void Database::addStudent(
    const string& name,
    const string& surname,
    const string& department,
    const string& email
) {
    pqxx::work txn(connection_);

    txn.exec_params(
        "INSERT INTO students (name, surname, department, email) "
        "VALUES ($1, $2, $3, $4)",
        name, surname, department, email
    );

    txn.commit();
}

void Database::listStudents() {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    if (result.empty()) {
        cout << "No students found.\n";
    }

    for (const auto& row : result) {
        cout << "\nID: " << row["id"].as<int>()
             << "\nName: " << row["name"].as<string>()
             << "\nSurname: " << row["surname"].as<string>()
             << "\nDepartment: " << row["department"].as<string>()
             << "\nEmail: " << row["email"].as<string>()
             << "\n----------------------\n";
    }

    txn.commit();
}

void Database::updateStudent(
    int id,
    const string& name,
    const string& surname,
    const string& department,
    const string& email
) {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec_params(
        "UPDATE students "
        "SET name = $1, surname = $2, department = $3, email = $4 "
        "WHERE id = $5",
        name, surname, department, email, id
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
