#include "../include/User.h"
#include <sstream>

User::User() : role("Student"), linkedTeamId("None"), isActive(true) {}

User::User(const string& id, const string& n, const string& pass,
           const string& r, const string& teamId, bool active)
    : userId(id), name(n), password(pass), role(r), linkedTeamId(teamId), isActive(active) {}

string User::serialize() const {
    // Format: userId|name|password|role|linkedTeamId|isActive
    return userId + "|" + name + "|" + password + "|" + role + "|" +
           linkedTeamId + "|" + (isActive ? "1" : "0");
}

bool User::deserialize(const string& line, User& outUser) {
    if (line.empty()) return false;
    stringstream ss(line);
    string id, n, pass, r, teamId, activeStr;

    if (!getline(ss, id, '|')) return false;
    if (!getline(ss, n, '|')) return false;
    if (!getline(ss, pass, '|')) return false;
    if (!getline(ss, r, '|')) return false;
    if (!getline(ss, teamId, '|')) teamId = "None";
    if (!getline(ss, activeStr, '|')) activeStr = "1";

    outUser = User(id, n, pass, r, teamId, activeStr == "1");
    return true;
}
