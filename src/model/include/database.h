#ifndef DATABASE_H
#define DATABASE_H

#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <string>

/**
 * Lightweight wrapper around Wt::Dbo's SQLite backend.
 *
 * Centralizes connection setup
 * so the rest of the model layer can just consume a configured Session.
 */
class Database {
public:
    explicit Database(const std::string& sqliteFile);

    Wt::Dbo::Session& session();
    const std::string& getDatabaseFile() const { return databaseFile_; }
    Wt::Dbo::backend::Sqlite3* connection();

    void createTables();
    void dropTables();

private:
    std::string databaseFile_;
    Wt::Dbo::backend::Sqlite3* sqliteBackend;
    Wt::Dbo::Session dboSession;
};

#endif /*DATABASE_H*/
