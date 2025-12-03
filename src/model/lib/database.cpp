#include "../include/database.h"

#include <Wt/Dbo/SqlConnection.h>

#include "../include/certification.h"
#include "../include/user.h"

Database::Database(const std::string& sqliteFile)
    : databaseFile_(sqliteFile)
{
    auto backend = std::make_unique<Wt::Dbo::backend::Sqlite3>(sqliteFile);

    // Store ISO8601 timestamps as text for portability/debuggability.
    backend->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::Date,
        Wt::Dbo::backend::DateTimeStorage::ISO8601AsText);
    backend->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::DateTime,
        Wt::Dbo::backend::DateTimeStorage::ISO8601AsText);

    // Execute PRAGMAs directly on the connection (before any transactions)
    backend->executeSql("PRAGMA foreign_keys = ON");
    backend->executeSql("PRAGMA journal_mode = WAL");
    backend->executeSql("PRAGMA synchronous = NORMAL");

    sqliteBackend = backend.get();
    dboSession.setConnection(std::move(backend));
}

Wt::Dbo::backend::Sqlite3* Database::connection()
{
    return sqliteBackend;
}

Wt::Dbo::Session& Database::session()
{
    return dboSession;
}

void Database::createTables()
{
    // Register entity mappings before creating tables
    // Note: AuthInfo must be mapped because User has a relationship to it
    dboSession.mapClass<User>("users");
    dboSession.mapClass<Certification>("certifications");
    dboSession.mapClass<AuthInfo>("auth_info");
    dboSession.mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    dboSession.mapClass<AuthInfo::AuthTokenType>("auth_token");

    dboSession.createTables();
}

void Database::dropTables()
{
    dboSession.dropTables();
}
