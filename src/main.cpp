#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <limits>
#include "database.hpp"

using namespace std;

string getEnv(const char* name) {
    const char* value = getenv(name);

    if (value == nullptr || *value == '\0') {
        throw runtime_error(string("Missing environment variable: ") + name);
    }

    return value;
}

int readInt(const string& message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& message) {
    string value;

    do {
        cout << message;
        getline(cin, value);

        if (value.empty())
            cout << "This field cannot be empty.\n";

    } while (value.empty());

    return value;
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

        cout << "Connected to PostgreSQL successfully!\n";

        int choice;

        do {
            cout << "\n===== Student Information System =====\n";
            cout << "1. Add Student\n";
            cout << "2. List Students\n";
            cout << "3. Update Student\n";
            cout << "4. Delete Student\n";
            cout << "0. Exit\n";

            choice = readInt("Choose an option: ");

            try {
                switch (choice) {
                    case 1: {
                        string name = readText("Enter name: ");
                        string surname = readText("Enter surname: ");
                        string department = readText("Enter department: ");
                        string email = readText("Enter email: ");

                        if (email.find('@') == string::npos) {
                            cout << "Invalid email.\n";
                            break;
                        }

                        db.addStudent(name, surname, department, email);
                        cout << "Student added successfully!\n";
                        break;
                    }

                    case 2:
                        db.listStudents();
                        break;

                    case 3: {
                        int id = readInt("Enter student ID: ");
                        string name = readText("Enter new name: ");
                        string surname = readText("Enter new surname: ");
                        string department = readText("Enter new department: ");
                        string email = readText("Enter new email: ");

                        if (email.find('@') == string::npos) {
                            cout << "Invalid email.\n";
                            break;
                        }

                        db.updateStudent(id, name, surname, department, email);
                        break;
                    }

                    case 4: {
                        int id = readInt("Enter student ID: ");
                        db.deleteStudent(id);
                        break;
                    }

                    case 0:
                        cout << "Goodbye!\n";
                        break;

                    default:
                        cout << "Invalid option.\n";
                }
            }
            catch (const exception& e) {
                cout << "Operation failed: " << e.what() << '\n';
            }

        } while (choice != 0);

    }
    catch (const exception& e) {
        cerr << "Application error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
