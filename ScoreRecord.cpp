#include "ScoreRecord.hpp"
#include <sstream>

using namespace std;

ScoreRecord::ScoreRecord(const string& name, int score, const string& date)
    : playerName(name), score(score), date(date) {}

string ScoreRecord::getPlayerName() const {
    return playerName;
}

int ScoreRecord::getScore() const {
    return score;
}

string ScoreRecord::getDate() const {
    return date;
}

bool ScoreRecord::operator>(const ScoreRecord& other) const {
    return score > other.score;
}

string ScoreRecord::toCsv() const {
    string cleanName = playerName;
    for (int i = 0; i < cleanName.size(); i++) {
        if (cleanName[i] == ',') //cant have commas as to not mess up the csv format
            cleanName[i] = ' ';
    }
    if (cleanName.empty())
        cleanName = "Player";

    return cleanName + "," + to_string(score) + "," + date;
}

ScoreRecord ScoreRecord::fromCsv(const string& line) {
    stringstream ss(line);
    string name;
    string scoreStr;
    string date;

    getline(ss, name, ',');
    getline(ss, scoreStr, ','); // grab stuff from comma to comma
    getline(ss, date);

    if (!date.empty() && date.back() == '\r')
        date.pop_back(); // remove \r which shows up sometimes

    int parsedScore = 0;
    int parsedScore = 0;
    try {
        if (scoreStr.empty()) {
            throw string("Missing score in CSV line");
        }
        parsedScore = stoi(scoreStr); //string to int
    } catch (const string& err) {
        cerr << "Warning: " << err << endl;
        parsedScore = 0;
    }

    if (name.empty())
        name = "Player";

    return ScoreRecord(name, parsedScore, date);
}
