#ifndef USER_PROFILE_H
#define USER_PROFILE_H

#include "QuestionBank.h"

class UserProfile
{
private:
    struct PracticeRecord
    {
        std::string time;
        std::unique_ptr<QuestionBank> questions;
    };

    QuestionBank currentBank;
    std::vector<PracticeRecord> history;

public:
    QuestionBank& getQuestionBank();
    bool recordPractice();
    int getHistoryCount() const;
    void displayHistory() const;
    void displayRecord(int position) const;
    void displayWrongQuestions() const;
    bool load(std::istream& input);
    void save(std::ostream& output) const;
};

class UserStore
{
private:
    std::wstring directory;
    void* lockHandle = nullptr;

    std::wstring getUserPath(const std::string& username) const;

    UserStore(const UserStore&) = delete;
    UserStore& operator=(const UserStore&) = delete;

public:
    UserStore() = default;
    ~UserStore();
    bool open();
    static bool isValidUsername(const std::string& username);
    bool createUser(const std::string& username, const UserProfile& profile) const;
    bool loadUser(const std::string& username, UserProfile& profile) const;
    bool saveUser(const std::string& username, const UserProfile& profile) const;
};

#endif
