#include "database.hpp"
#include <iostream>
#include <cstdlib>
#include <stdexcept>

using namespace std;

string getEnv(const char* name) {
    const char* value = getenv(name);

    if (value == nullptr || *value == '\0') {
        throw runtime_error(string("Missing variable: ") + name);
    }

    return value;
}

void check(bool condition, const string& message) {
    if (!condition) {
        throw runtime_error("FAILED: " + message);
    }

    cout << "PASSED: " << message << '\n';
}

int main() {
    try {
        Database db(
            getEnv("DB_HOST"),
            getEnv("DB_PORT"),
            getEnv("POSTGRES_DB"),
            getEnv("POSTGRES_USER"),
            getEnv("POSTGRES_PASSWORD")
        );

        db.createTable();

        pqxx::connection conn(
            "host=" + getEnv("DB_HOST") +
            " port=" + getEnv("DB_PORT") +
            " dbname=" + getEnv("POSTGRES_DB") +
            " user=" + getEnv("POSTGRES_USER") +
            " password=" + getEnv("POSTGRES_PASSWORD")
        );

        check(db.isConnected(), "Database connection");

        // Clean previous test records
        {
            pqxx::work txn(conn);
            txn.exec(
                "DELETE FROM students WHERE email IN "
                "('test-run@example.com', "
                "'test-updated@example.com', "
                "'duplicate@example.com')"
            );
            txn.commit();
        }

        // Test 1: Add student with all required fields
        db.addStudent(
            "Test",
            "Runner",
            "Computer Engineering",
            "test-run@example.com"
        );

        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT name, surname, department, email "
                "FROM students WHERE email = 'test-run@example.com'"
            );

            check(
                result.size() == 1 &&
                result[0]["name"].as<string>() == "Test" &&
                result[0]["surname"].as<string>() == "Runner" &&
                result[0]["department"].as<string>() == "Computer Engineering",
                "Add student with all required fields"
            );

            txn.commit();
        }

        // Test 2: Update student
        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email = 'test-run@example.com'"
            );

            int id = result[0]["id"].as<int>();
            txn.commit();

            db.updateStudent(
                id,
                "Updated",
                "Student",
                "Software Engineering",
                "test-updated@example.com"
            );
        }

        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT name, surname, department "
                "FROM students WHERE email = 'test-updated@example.com'"
            );

            check(
                result.size() == 1 &&
                result[0]["name"].as<string>() == "Updated" &&
                result[0]["surname"].as<string>() == "Student" &&
                result[0]["department"].as<string>() == "Software Engineering",
                "Update student fields"
            );

            txn.commit();
        }

        // Test 3: Delete student
        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email = 'test-updated@example.com'"
            );

            int id = result[0]["id"].as<int>();
            txn.commit();

            db.deleteStudent(id);
        }

        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email = 'test-updated@example.com'"
            );

            check(result.empty(), "Delete student");
            txn.commit();
        }

        // Test 4: Reject duplicate email
        db.addStudent(
            "First",
            "Student",
            "Computer Engineering",
            "duplicate@example.com"
        );

        bool duplicateRejected = false;

        try {
            db.addStudent(
                "Second",
                "Student",
                "Software Engineering",
                "duplicate@example.com"
            );
        } catch (const exception&) {
            duplicateRejected = true;
        }

        check(duplicateRejected, "Reject duplicate email");

        // Test 5: Verify only one duplicate email record exists
        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email = 'duplicate@example.com'"
            );

            check(result.size() == 1, "Prevent duplicate records");
            txn.commit();
        }


        // Test 6: Reject NULL student name
        bool nullNameRejected = false;

        try {
            pqxx::work txn(conn);
            txn.exec(
                "INSERT INTO students "
                "(name, surname, department, email) "
                "VALUES (NULL, 'Test', 'Engineering', 'null-name@example.com')"
            );
            txn.commit();
        } catch (const exception&) {
            nullNameRejected = true;
        }

        check(nullNameRejected, "Reject NULL student name");

        // Test 7: Reject NULL email
        bool nullEmailRejected = false;

        try {
            pqxx::work txn(conn);
            txn.exec(
                "INSERT INTO students "
                "(name, surname, department, email) "
                "VALUES ('Test', 'Student', 'Engineering', NULL)"
            );
            txn.commit();
        } catch (const exception&) {
            nullEmailRejected = true;
        }

        check(nullEmailRejected, "Reject NULL email");

        // Test 8: Reject name longer than 100 characters
        bool longNameRejected = false;

        try {
            db.addStudent(
                string(101, 'A'),
                "Student",
                "Engineering",
                "long-name@example.com"
            );
        } catch (const exception&) {
            longNameRejected = true;
        }

        check(longNameRejected, "Reject name longer than 100 characters");

        // Clean test records
        {
            pqxx::work txn(conn);
            txn.exec(
                "DELETE FROM students WHERE email IN "
                "('test-run@example.com', "
                "'test-updated@example.com', "
                "'duplicate@example.com')"
            );
            txn.commit();
        }

        cout << "\nAll 8 database tests passed!\n";

        return 0;

    } catch (const exception& e) {
        cerr << "TEST ERROR: " << e.what() << '\n';
        return 1;
    }
}
