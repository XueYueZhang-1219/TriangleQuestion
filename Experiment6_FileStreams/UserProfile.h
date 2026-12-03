#ifndef USER_PROFILE_H
#define USER_PROFILE_H

#include "QuestionBank.h"

#include <cstdint>

class UserProfile
{
private:
    friend class UserStore;

    struct PracticeRecord
    {
        std::string time;
        std::unique_ptr<QuestionBank> questions;
    };

    QuestionBank currentBank;
    std::vector<PracticeRecord> history;
    std::uint64_t snapshotSequence = 0;
    bool lastSavedInBackup = true;

    bool load(std::istream& input);
    void save(std::ostream& output, std::uint64_t sequence) const;

public:
    QuestionBank& getQuestionBank();
    bool recordPractice();
    bool recordPractice(const QuestionBank& bank);
    int getHistoryCount() const;
    const QuestionBank* getPracticeQuestions(int position) const;
    void displayHistory() const;
    void displayRecord(int position) const;
    bool displayWrongQuestions() const;
};

class UserStore
{
private:
    std::wstring directory;
    void* lockHandle = nullptr;

    std::wstring getUserPath(const std::string& username) const;
    static std::unique_ptr<UserProfile> readArchive(const std::wstring& path, bool isBackup);

    UserStore(const UserStore&) = delete;
    UserStore& operator=(const UserStore&) = delete;

public:
    enum class CreateResult { Created, AlreadyExists, WriteFailed };

    UserStore() = default;
    ~UserStore();
    bool open();
    static bool isValidUsername(const std::string& username);
    CreateResult createUser(const std::string& username, UserProfile& profile) const;
    std::unique_ptr<UserProfile> loadUser(const std::string& username) const;
    bool saveUser(const std::string& username, UserProfile& profile) const;
};

#endif
