#ifndef DATABASE_H
#define DATABASE_H

#include <memory>
#include <string>

#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/backend/Sqlite3.h>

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

    void createTables();
    void dropTables();

private:
    void configureBackend();

    std::unique_ptr<Wt::Dbo::backend::Sqlite3> sqliteBackend;
    Wt::Dbo::Session dboSession;
};

#endif /*DATABASE_H*/

