#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>

class Database {
public:
    Database(
        const std::string& host,
        const std::string& port,
        const std::string& dbName,
        const std::string& user,
        const std::string& password
    );

    bool isConnected() const;

    void createTable();

    void addStudent(
        const std::string& name,
        const std::string& surname,
        const std::string& department,
        const std::string& email
    );

    void listStudents();

    void updateStudent(
        int id,
        const std::string& name,
        const std::string& surname,
        const std::string& department,
        const std::string& email
    );

    void deleteStudent(int id);

private:
    pqxx::connection connection_;
};

#endif
