#include "userDetailsModel_unit_tests.h"

TEST_F(UserDetailsModelTest, ParameterizedConstructor)
{
    AuthSession session(*db);
    UserDetailsModel model(session);

    EXPECT_NO_THROW(model.valueText("Name"));
    EXPECT_NO_THROW(model.valueText("Email Address"));
    EXPECT_NO_THROW(model.valueText("Role"));

    auto validator = model.validator(UserDetailsModel::NameField);
    EXPECT_NE(validator, nullptr);

    validator = model.validator(UserDetailsModel::EmailField);
    EXPECT_NE(validator, nullptr);

    validator = model.validator(UserDetailsModel::RoleField);
    EXPECT_NE(validator, nullptr);
}

TEST_F(UserDetailsModelTest, Save)
{
    AuthSession session(*db);
    session.createTables();

    UserDetailsModel model(session);

    Wt::Dbo::Transaction t(session);
    Wt::Auth::User authUser = session.users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    session.users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "Example User");
    session.users().setEmail(authUser, "exampleUser@example.com");

    dbo::ptr<AuthInfo> authInfo = session.findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = session.add(std::make_unique<User>(authInfoId, "Example User", "exampleUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    /* Testing with existing user to see if update succeeds (Admin). */
    model.setValue(UserDetailsModel::NameField, "Lydia");
    model.setValue(UserDetailsModel::EmailField, "lydia@example.com");
    model.setValue(UserDetailsModel::RoleField, "Admin");

    /* Contains print statements detailing what happens each line. */
    EXPECT_NO_THROW(model.save(authUser));

    /* Testing with existing user to see if update succeeds (Member). */
    model.setValue(UserDetailsModel::NameField, "Charlie");
    model.setValue(UserDetailsModel::EmailField, "charlie@example.com");
    model.setValue(UserDetailsModel::RoleField, "Member");

    EXPECT_NO_THROW(model.save(authUser));

    /* Creating new user. */
    Wt::Dbo::Transaction t1(session);
    Wt::Auth::User authUser1 = session.users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    t1.commit();

    model.setValue(UserDetailsModel::NameField, "Scooby Doo");
    model.setValue(UserDetailsModel::EmailField, "mysteryMachine@example.com");
    model.setValue(UserDetailsModel::RoleField, "Member");

    EXPECT_NO_THROW(model.save(authUser1));
}
