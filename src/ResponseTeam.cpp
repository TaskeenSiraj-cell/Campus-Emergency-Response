#include "../include/ResponseTeam.h"
#include <iostream>
#include <iomanip>
#include <sstream>

ResponseTeam::ResponseTeam()
    : isAvailable(true), resolvedCount(0), linkedUserId("None") {}

ResponseTeam::ResponseTeam(const string& id, const string& name, const string& spec,
                           bool avail, int count, const string& userId)
    : teamId(id), teamName(name), specialization(spec),
      isAvailable(avail), resolvedCount(count), linkedUserId(userId) {}

string ResponseTeam::serialize() const {
    return teamId + "|" + teamName + "|" + specialization + "|" +
           (isAvailable ? "1" : "0") + "|" + to_string(resolvedCount) + "|" + linkedUserId;
}

bool ResponseTeam::deserialize(const string& line, ResponseTeam& outTeam) {
    if (line.empty()) return false;
    stringstream ss(line);
    string id, name, spec, availStr, countStr, userId;

    if (!getline(ss, id, '|')) return false;
    if (!getline(ss, name, '|')) return false;
    if (!getline(ss, spec, '|')) return false;
    if (!getline(ss, availStr, '|')) return false;
    if (!getline(ss, countStr, '|')) return false;
    if (!getline(ss, userId, '|')) userId = id;

    int count = 0;
    try {
        count = stoi(countStr);
    } catch (...) {
        count = 0;
    }

    outTeam = ResponseTeam(id, name, spec, availStr == "1", count, userId);
    return true;
}

void ResponseTeam::printSummary() const {
    cout << left << setw(9) << teamId
         << setw(24) << teamName
         << setw(22) << specialization
         << setw(12) << (isAvailable ? "Available" : "Busy")
         << setw(10) << resolvedCount
         << setw(10) << linkedUserId << "\n";
}
