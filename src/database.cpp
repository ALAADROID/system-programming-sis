#include "database.hpp"
#include <iostream>
#include <string>

using namespace std;

// Simple logging function
void logMessage(const string& level, const string& message) {
    cerr << "[" << level << "] " << message << '\n';
}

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
    logMessage("INFO", "Database connection established.");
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

    txn.exec("ALTER TABLE students DROP COLUMN IF EXISTS age");

    txn.commit();

    logMessage("INFO", "Students table initialized.");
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

    logMessage("INFO", "Student added successfully.");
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

    logMessage("INFO", "Student list retrieved.");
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

    if (result.affected_rows() == 0) {
        cout << "Student not found.\n";
        logMessage("ERROR", "Student update failed: ID not found.");
    } else {
        cout << "Student updated successfully!\n";
        logMessage("INFO", "Student updated successfully.");
    }
}

void Database::deleteStudent(int id) {
    pqxx::work txn(connection_);

    pqxx::result result = txn.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    txn.commit();

    if (result.affected_rows() == 0) {
        cout << "Student not found.\n";
        logMessage("ERROR", "Student deletion failed: ID not found.");
    } else {
        cout << "Student deleted successfully!\n";
        logMessage("INFO", "Student deleted successfully.");
    }
}
