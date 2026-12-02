#include "ScoreBoard.hpp"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <functional>

using namespace std;

namespace {
    string getCurrentDate() {
        time_t now = time(nullptr);
        tm localTime{};
#ifdef _WIN32
        localtime_s(&localTime, &now);
#else
        localtime_r(&now, &localTime);
#endif
        char buffer[16];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", &localTime);
        return string(buffer);
    }
}

ScoreBoard::ScoreBoard(const string& filePath, int maxEntries)
    : maxEntries(maxEntries), filePath(filePath) {
    if (!filePath.empty()) {
        load();
    }
}

void ScoreBoard::addScore(const string& name, int score) {
    string finalName = name.empty() ? "Player" : name;
    records.push_back(ScoreRecord(finalName, score, getCurrentDate()));
    sort(records.begin(), records.end(), greater<ScoreRecord>());

    if (maxEntries > 0 && static_cast<int>(records.size()) > maxEntries) {
        records.erase(records.begin() + maxEntries, records.end());
    }

    save();
}

bool ScoreBoard::load() {
    if (filePath.empty())
        return false;

    ifstream file(filePath);
    if (!file.is_open())
        return false;

    records.clear();
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line != "\r") {
            records.push_back(ScoreRecord::fromCsv(line));
        }
    }

    sort(records.begin(), records.end(), greater<ScoreRecord>());
    if (maxEntries > 0 && static_cast<int>(records.size()) > maxEntries) {
        records.erase(records.begin() + maxEntries, records.end());
    }

    return true;
}

bool ScoreBoard::save() const {
    if (filePath.empty())
        return false;

    ofstream file(filePath);
    if (!file.is_open())
        return false;

    for (int i = 0; i < records.size(); i++) {
        file << records[i].toCsv() << "\n";
    }

    return true;
}

const vector<ScoreRecord>& ScoreBoard::getRecords() const {
    return records;
}

ostream& operator<<(ostream& os, const ScoreBoard& b) {
    if (b.records.empty()) {
        os << "No high scores recorded yet.\n";
        return os;
    }

    for (int i = 0; i < b.records.size(); i++) {
        os << (i + 1) << ". " << b.records[i].getPlayerName()
           << " - " << b.records[i].getScore();
        if (!b.records[i].getDate().empty()) {
            os << " (" << b.records[i].getDate() << ")";
        }
        os << "\n";
    }
    return os;
}
