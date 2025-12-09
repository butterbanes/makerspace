#include <gtest/gtest.h>

#include "../../../../src/model/include/certification.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"

#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <filesystem>

namespace {

class DatabaseTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        testDbFile = "test_database.db";
        if (std::filesystem::exists(testDbFile)) {
            std::filesystem::remove(testDbFile);
        }
    }

    void TearDown() override
    {
        // Clean up test database
        if (std::filesystem::exists(testDbFile)) {
            std::filesystem::remove(testDbFile);
        }
        // Also remove WAL and SHM files if they exist
        std::string walFile = testDbFile + "-wal";
        std::string shmFile = testDbFile + "-shm";
        if (std::filesystem::exists(walFile)) {
            std::filesystem::remove(walFile);
        }
        if (std::filesystem::exists(shmFile)) {
            std::filesystem::remove(shmFile);
        }
    }

    std::string testDbFile;
};

TEST_F(DatabaseTest, ConstructorCreatesDatabase)
{
    Database db(testDbFile);

    EXPECT_EQ(testDbFile, db.getDatabaseFile());
    EXPECT_TRUE(std::filesystem::exists(testDbFile));
}

TEST_F(DatabaseTest, ConstructorWithInMemoryDatabase)
{
    Database db(":memory:");

    EXPECT_EQ(":memory:", db.getDatabaseFile());
    // In-memory databases don't create files
}

TEST_F(DatabaseTest, SessionAccess)
{
    Database db(testDbFile);

    EXPECT_NO_THROW(db.session());
}

TEST_F(DatabaseTest, ConnectionAccess)
{
    Database db(testDbFile);

    auto* connection = db.connection();
    EXPECT_TRUE(connection != nullptr);
}

TEST_F(DatabaseTest, CreateTables)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    EXPECT_NO_THROW(db.createTables());

    Wt::Dbo::Transaction t(db.session());
    auto user = db.session().add(std::make_unique<User>("test001", "Test User", "test@example.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(db.session());
    auto loadedUser = db.session().find<User>().where("id = ?").bind("test001").resultValue();
    EXPECT_TRUE(loadedUser);
    EXPECT_EQ("Test User", loadedUser->getName());
    t2.commit();
}

TEST_F(DatabaseTest, DropTables)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    db.createTables();

    Wt::Dbo::Transaction t(db.session());
    db.session().add(std::make_unique<User>("test001", "Test User", "test@example.com", Role::Member));
    t.commit();

    {
        Wt::Dbo::Transaction t2(db.session());
        auto user = db.session().find<User>().where("id = ?").bind("test001").resultValue();
        EXPECT_TRUE(user);
    }

    EXPECT_NO_THROW(db.dropTables());

    Database db2(testDbFile);
    db2.session().mapClass<User>("users");
    db2.session().mapClass<Certification>("certifications");
    db2.session().mapClass<AuthInfo>("auth_info");
    db2.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db2.session().mapClass<AuthInfo::AuthTokenType>("auth_token");
    db2.createTables();

    Wt::Dbo::Transaction t3(db2.session());
    auto user = db2.session().find<User>().where("id = ?").bind("test001").resultValue();
    EXPECT_FALSE(user);
    t3.commit();
}

TEST_F(DatabaseTest, MultipleOperations)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    db.createTables();

    Wt::Dbo::Transaction t(db.session());

    db.session().add(std::make_unique<User>("user1", "User One", "user1@example.com", Role::Member));
    db.session().add(std::make_unique<User>("user2", "User Two", "user2@example.com", Role::Member));
    db.session().add(std::make_unique<User>("user3", "User Three", "user3@example.com", Role::Admin));

    db.session().add(std::make_unique<Certification>("cert1", "Cert 1", "Machine 1"));
    db.session().add(std::make_unique<Certification>("cert2", "Cert 2", "Machine 2"));

    t.commit();

    Wt::Dbo::Transaction t2(db.session());
    auto users = db.session().find<User>();
    auto certs = db.session().find<Certification>();

    size_t userCount = 0;
    for (const auto& user : users.resultList()) {
        (void)user;
        userCount++;
    }
    EXPECT_EQ(3U, userCount);

    size_t certCount = 0;
    for (const auto& cert : certs.resultList()) {
        (void)cert;
        certCount++;
    }
    EXPECT_EQ(2U, certCount);
    t2.commit();
}

TEST_F(DatabaseTest, TransactionRollback)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    db.createTables();

    {
        Wt::Dbo::Transaction t(db.session());
        db.session().add(std::make_unique<User>("user1", "User One", "user1@example.com", Role::Member));
    }

    {
        Wt::Dbo::Transaction t(db.session());
        auto user = db.session().find<User>().where("id = ?").bind("user1").resultValue();
        EXPECT_TRUE(user);
    }

    {
        Wt::Dbo::Transaction t(db.session());
        db.session().add(std::make_unique<User>("user2", "User Two", "user2@example.com", Role::Member));
        auto userInTx = db.session().find<User>().where("id = ?").bind("user2").resultValue();
        EXPECT_TRUE(userInTx);

        t.rollback();
    }

    {
        Wt::Dbo::Transaction t(db.session());
        auto user = db.session().find<User>().where("id = ?").bind("user2").resultValue();
        EXPECT_FALSE(user);
    }
}

TEST_F(DatabaseTest, ForeignKeyConstraints)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    db.createTables();

    Wt::Dbo::Transaction t(db.session());
    auto user = db.session().add(std::make_unique<User>("user1", "User One", "user1@example.com", Role::Member));
    auto cert = db.session().add(std::make_unique<Certification>("cert1", "Cert 1", "Machine 1"));

    user.modify()->addCertification(cert);

    EXPECT_TRUE(user);
    EXPECT_TRUE(cert);

    t.commit();

    Wt::Dbo::Transaction t2(db.session());
    auto loadedUser = db.session().find<User>().where("id = ?").bind("user1").resultValue();
    ASSERT_TRUE(loadedUser);
    EXPECT_EQ(1U, loadedUser->getCertifications().size());
    t2.commit();
}

TEST_F(DatabaseTest, DatabaseFilePersistence)
{
    Database db(testDbFile);

    db.session().mapClass<User>("users");
    db.session().mapClass<Certification>("certifications");
    db.session().mapClass<AuthInfo>("auth_info");
    db.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    db.createTables();

    Wt::Dbo::Transaction t(db.session());
    db.session().add(std::make_unique<User>("persist1", "Persist User", "persist@example.com", Role::Member));
    t.commit();

    Database db2(testDbFile);

    // Map classes again
    db2.session().mapClass<User>("users");
    db2.session().mapClass<Certification>("certifications");
    db2.session().mapClass<AuthInfo>("auth_info");
    db2.session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    db2.session().mapClass<AuthInfo::AuthTokenType>("auth_token");

    // Verify data persists
    Wt::Dbo::Transaction t2(db2.session());
    auto user = db2.session().find<User>().where("id = ?").bind("persist1").resultValue();
    EXPECT_TRUE(user);
    EXPECT_EQ("Persist User", user->getName());
    t2.commit();
}

} // namespace
