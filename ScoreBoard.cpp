#include "ScoreBoard.hpp"
#include <ctime>
#include <fstream>

using namespace std;

string getCurrentDate() {
    time_t now = time(0);
    tm t;
    localtime_s(&t, &now);      // splits seconds into year, month, and day

    string year  = to_string(1900 + t.tm_year); //time starts at jan 1970
    string month = to_string(1 + t.tm_mon);
    string day   = to_string(t.tm_mday);

    return year + "-" + month + "-" + day;
}

ScoreBoard::ScoreBoard(const string& filePath, int maxEntries)
    : maxEntries(maxEntries), filePath(filePath) {
    load();
}

void ScoreBoard::addScore(const string& name, int score) {
    string finalName = name;
    if (finalName.empty()) {
        finalName = "Player";
    }

    records.push_back(ScoreRecord(finalName, score, getCurrentDate()));

    int total = records.size(); // sort from highest score to lowest
    for (int i = 0; i < total; i++) {
        for (int j = i + 1; j < total; j++) {
            if (records[j] > records[i]) {
                ScoreRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp; // selection/exchange sort type beat
            }
        }
    }
    while (maxEntries > 0 && (int)records.size() > maxEntries) {
        records.pop_back(); // only top maxEntries scores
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

    int total = records.size(); // same sort
    for (int i = 0; i < total; i++) {
        for (int j = i + 1; j < total; j++) {
            if (records[j] > records[i]) {
                ScoreRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }

    while (maxEntries > 0 && (int)records.size() > maxEntries) {
        records.pop_back();
    }

    return true;
}

bool ScoreBoard::save() const {
    if (filePath.empty())
        return false;

    ofstream file(filePath);
    if (!file.is_open())
        return false;

    int total = records.size();
    for (int i = 0; i < total; i++) {
        file << records[i].toCsv() << "\n";
    }

    return true;
}

const vector<ScoreRecord>& ScoreBoard::getRecords() const {
    return records;
}