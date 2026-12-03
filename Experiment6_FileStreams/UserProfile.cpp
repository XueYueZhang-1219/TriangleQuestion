#include "UserProfile.h"

#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <windows.h>

namespace
{
    const char legacyVersion[] = "TRIANGLE_QUESTION_LAB6_V1";
    const char fileVersion[] = "TRIANGLE_QUESTION_LAB6_V2";
    const char endOfArchive[] = "END_PROFILE";
}

QuestionBank& UserProfile::getQuestionBank()
{
    return currentBank;
}

bool UserProfile::recordPractice()
{
    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
    if (localtime_s(&localTime, &now) != 0) return false;

    std::ostringstream timeText;
    timeText << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    // 用与文件相同的读写格式复制题库，历史记录独立保存当时的题目和答案。
    std::stringstream snapshot;
    currentBank.save(snapshot);
    auto questions = std::make_unique<QuestionBank>();
    if (!questions->load(snapshot)) return false;
    history.push_back({ timeText.str(), std::move(questions) });
    return true;
}

int UserProfile::getHistoryCount() const
{
    return static_cast<int>(history.size());
}

void UserProfile::displayHistory() const
{
    if (history.empty())
    {
        std::cout << "你还没有完成过练习。\n";
        return;
    }

    for (int i = 0; i < getHistoryCount(); ++i)
    {
        const PracticeRecord& record = history[i];
        std::cout << "\n第 " << i + 1 << " 次练习  " << record.time
                  << "  错题数：" << record.questions->getWrongQuestionCount() << '\n';
        record.questions->displayScore();
    }
}

void UserProfile::displayRecord(int position) const
{
    if (position < 1 || position > getHistoryCount()) return;
    const PracticeRecord& record = history[position - 1];
    std::cout << "\n第 " << position << " 次练习  " << record.time << '\n';
    record.questions->displayAllResults();
}

void UserProfile::displayWrongQuestions() const
{
    bool hasWrongQuestions = false;
    for (int i = 0; i < getHistoryCount(); ++i)
    {
        const PracticeRecord& record = history[i];
        const int count = record.questions->getWrongQuestionCount();
        if (count == 0) continue;
        hasWrongQuestions = true;
        std::cout << "\n第 " << i + 1 << " 次练习  " << record.time
                  << "  共 " << count << " 道错题\n";
        record.questions->displayWrongQuestions();
    }

    if (!hasWrongQuestions) std::cout << "你的错题集目前为空。\n";
}

bool UserProfile::load(std::istream& input)
{
    std::string version;
    if (!(input >> version) || (version != legacyVersion && version != fileVersion))
        return false;

    const bool isVersioned = version == fileVersion;
    if (isVersioned && (!(input >> snapshotSequence) || snapshotSequence == 0))
        return false;
    if (!currentBank.load(input)) return false;

    int recordCount;
    if (!(input >> recordCount) || recordCount < 0) return false;

    for (int i = 0; i < recordCount; ++i)
    {
        std::string time;
        auto questions = std::make_unique<QuestionBank>();
        if (!(input >> std::quoted(time)) || time.empty() || !questions->load(input)
            || questions->getQuestionCount() == 0)
            return false;
        history.push_back({ time, std::move(questions) });
    }
    if (isVersioned)
    {
        std::string marker;
        if (!(input >> marker) || marker != endOfArchive) return false;
    }
    input >> std::ws;
    return input.eof() && !input.bad();
}

void UserProfile::save(std::ostream& output, std::uint64_t sequence) const
{
    output << fileVersion << ' ' << sequence << '\n';
    currentBank.save(output);
    output << history.size() << '\n';
    for (const PracticeRecord& record : history)
    {
        output << std::quoted(record.time) << '\n';
        record.questions->save(output);
    }
    output << endOfArchive << '\n';
}

UserStore::~UserStore()
{
    if (lockHandle) CloseHandle(lockHandle);
}

bool UserStore::open()
{
    wchar_t localAppData[MAX_PATH];
    const DWORD length = GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return false;

    directory = std::wstring(localAppData) + L"\\TriangleQuestion_Experiment6";
    if (!CreateDirectoryW(directory.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return false;

    // 整个运行期间独占锁文件，防止两个程序同时覆盖练习记录。
    const std::wstring lockPath = directory + L"\\app.lock";
    HANDLE handle = CreateFileW(lockPath.c_str(), GENERIC_WRITE, 0, nullptr,
                                OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE) return false;
    lockHandle = handle;
    return true;
}

bool UserStore::isValidUsername(const std::string& username)
{
    return !username.empty() && username.size() <= 24
        && std::all_of(username.begin(), username.end(), [](char ch)
        {
            return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        });
}

std::wstring UserStore::getUserPath(const std::string& username) const
{
    return directory + L"\\user_" + std::wstring(username.begin(), username.end()) + L".dat";
}

UserStore::CreateResult UserStore::createUser(const std::string& username,
                                             UserProfile& profile) const
{
    const std::wstring path = getUserPath(username);
    for (const std::wstring& candidate : { path, path + L".bak" })
    {
        if (GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES)
            return CreateResult::AlreadyExists;
        if (GetLastError() != ERROR_FILE_NOT_FOUND)
            return CreateResult::WriteFailed;
    }
    return saveUser(username, profile) ? CreateResult::Created : CreateResult::WriteFailed;
}

std::unique_ptr<UserProfile> UserStore::readArchive(const std::wstring& path, bool isBackup)
{
    std::ifstream input(path.c_str());//读文件；打开已有档案准备读取。后面的profile->load(input) 从文件恢复题库和历史。
    if (!input) return nullptr;
    auto profile = std::make_unique<UserProfile>();
    if (!profile->load(input)) return nullptr;
    input.close();
    profile->lastSavedInBackup = isBackup;
    return profile;
}

std::unique_ptr<UserProfile> UserStore::loadUser(const std::string& username) const
{
    const std::wstring path = getUserPath(username);
    auto primary = readArchive(path, false);
    auto backup = readArchive(path + L".bak", true);
    if (backup && (!primary || backup->snapshotSequence > primary->snapshotSequence))
        return backup;
    return primary;
}

bool UserStore::saveUser(const std::string& username, UserProfile& profile) const
{
    if (profile.snapshotSequence == (std::numeric_limits<std::uint64_t>::max)())
        return false;
    const auto nextSequence = profile.snapshotSequence + 1;
    const bool saveInBackup = !profile.lastSavedInBackup;
    std::wstring path = getUserPath(username);
    if (saveInBackup) path += L".bak";

    // 交替写入两份档案。即使这次写入中断，上一次完整档案仍可读取。
    std::ofstream output(path.c_str());//写文件:创建档案，或生成题目、完成一轮答题等操作后保存。
    if (!output) return false;
    profile.save(output, nextSequence);//把当前题库和历史写进去
    output.close();
    if (!output) return false;

    profile.snapshotSequence = nextSequence;
    profile.lastSavedInBackup = saveInBackup;
    return true;
}
