#include "UserProfile.h"

#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <windows.h>

namespace
{
    const char fileVersion[] = "TRIANGLE_QUESTION_LAB6_V1";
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
    if (!(input >> version) || version != fileVersion || !currentBank.load(input))
        return false;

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
    input >> std::ws;
    return input.eof() && !input.bad();
}

void UserProfile::save(std::ostream& output) const
{
    output << fileVersion << '\n';
    currentBank.save(output);
    output << history.size() << '\n';
    for (const PracticeRecord& record : history)
    {
        output << std::quoted(record.time) << '\n';
        record.questions->save(output);
    }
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

bool UserStore::createUser(const std::string& username, const UserProfile& profile) const
{
    const std::wstring path = getUserPath(username);
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES
        || GetLastError() != ERROR_FILE_NOT_FOUND)
        return false;
    return saveUser(username, profile);
}

bool UserStore::loadUser(const std::string& username, UserProfile& profile) const
{
    const std::wstring path = getUserPath(username);
    std::ifstream input(path.c_str());
    if (!input) return false;
    const bool loaded = profile.load(input);
    input.close();
    return loaded;
}

bool UserStore::saveUser(const std::string& username, const UserProfile& profile) const
{
    const std::wstring path = getUserPath(username);
    const std::wstring temporary = path + L".tmp";
    std::ofstream output(temporary.c_str());
    if (!output) return false;
    profile.save(output);
    output.close();

    // 完整写入后再替换原文件，写入失败时可继续读取上次保存的内容。
    if (output && MoveFileExW(temporary.c_str(), path.c_str(),
                              MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;

    DeleteFileW(temporary.c_str());
    return false;
}
