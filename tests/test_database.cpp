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
                "'invalid-age@example.com', "
                "'high-age@example.com', "
                "'duplicate@example.com')"
            );
            txn.commit();
        }

        // Test 1: Add student
        db.addStudent("Test Runner", "test-run@example.com", 21);

        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT name, age FROM students "
                "WHERE email = 'test-run@example.com'"
            );

            check(
                result.size() == 1 &&
                result[0]["name"].as<string>() == "Test Runner" &&
                result[0]["age"].as<int>() == 21,
                "Add student"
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
                "Updated Runner",
                "test-updated@example.com",
                22
            );
        }

        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT name, age FROM students "
                "WHERE email = 'test-updated@example.com'"
            );

            check(
                result.size() == 1 &&
                result[0]["name"].as<string>() == "Updated Runner" &&
                result[0]["age"].as<int>() == 22,
                "Update student"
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

        // Test 4: Reject age below 1
        bool invalidAgeRejected = false;

        try {
            db.addStudent(
                "Invalid Age",
                "invalid-age@example.com",
                0
            );
        } catch (const exception&) {
            invalidAgeRejected = true;
        }

        check(invalidAgeRejected, "Reject age below 1");

        // Test 5: Reject age above 120
        bool highAgeRejected = false;

        try {
            db.addStudent(
                "High Age",
                "high-age@example.com",
                121
            );
        } catch (const exception&) {
            highAgeRejected = true;
        }

        check(highAgeRejected, "Reject age above 120");

        // Test 6: Reject duplicate email
        db.addStudent(
            "First Student",
            "duplicate@example.com",
            20
        );

        bool duplicateRejected = false;

        try {
            db.addStudent(
                "Second Student",
                "duplicate@example.com",
                25
            );
        } catch (const exception&) {
            duplicateRejected = true;
        }

        check(duplicateRejected, "Reject duplicate email");

        // Test 7: Verify only one duplicate email record exists
        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email = 'duplicate@example.com'"
            );

            check(
                result.size() == 1,
                "Prevent duplicate records"
            );

            txn.commit();
        }

        // Test 8: Verify rejected ages were not inserted
        {
            pqxx::work txn(conn);
            auto result = txn.exec(
                "SELECT id FROM students "
                "WHERE email IN "
                "('invalid-age@example.com', "
                "'high-age@example.com')"
            );

            check(
                result.empty(),
                "Invalid ages are not stored"
            );

            txn.commit();
        }

        // Clean test records
        {
            pqxx::work txn(conn);
            txn.exec(
                "DELETE FROM students WHERE email IN "
                "('test-run@example.com', "
                "'test-updated@example.com', "
                "'invalid-age@example.com', "
                "'high-age@example.com', "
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
