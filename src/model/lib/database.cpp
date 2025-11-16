#include "../include/database.h"

#include <Wt/Dbo/SqlConnection.h>

#include "../include/certification.h"
#include "../include/user.h"

namespace {
// Enable foreign key constraints to prevent orphaned/invalid references between tables
constexpr const char* kForeignKeysOn = "PRAGMA foreign_keys = ON;";
// Use Write-Ahead Logging for better concurrency (multiple readers + one writer)
constexpr const char* kJournalWal = "PRAGMA journal_mode = WAL;";
// Balance between performance and safety - sync at checkpoints instead of every write
constexpr const char* kSyncNormal = "PRAGMA synchronous = NORMAL;";
} // namespace

Database::Database(const std::string& sqliteFile)
{
    sqliteBackend = std::make_unique<Wt::Dbo::backend::Sqlite3>(sqliteFile);

    // Store ISO8601 timestamps as text for portability/debuggability.
    sqliteBackend->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::Date,
                                      Wt::Dbo::backend::Sqlite3::DateTimeStorage::Iso8601AsText);
    sqliteBackend->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::DateTime,
                                      Wt::Dbo::backend::Sqlite3::DateTimeStorage::Iso8601AsText);

    dboSession.setConnection(*sqliteBackend);

    configureBackend();
}

Wt::Dbo::Session& Database::session()
{
    return dboSession;
}

void Database::createTables()
{
    // Register entity mappings before creating tables
    dboSession.mapClass<User>("users");
    dboSession.mapClass<Certification>("certifications");
    
    dboSession.createTables();
}

void Database::dropTables()
{
    dboSession.dropTables();
}

void Database::configureBackend()
{
    dboSession.execute(kForeignKeysOn);
    dboSession.execute(kJournalWal);
    dboSession.execute(kSyncNormal);
}

