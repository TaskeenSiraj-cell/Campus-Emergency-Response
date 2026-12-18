#ifndef RESPONSE_TEAM_H
#define RESPONSE_TEAM_H

#include <string>
using namespace std;

/**
 * Represents an emergency response unit with specialization and availability.
 * Stored in a CircularLinkedList for fair round-robin assignment.
 */
class ResponseTeam {
public:
    string teamId;
    string teamName;
    string specialization; // Medical, Fire, Electrical/Technical, Security, General Assistance
    bool isAvailable;
    int resolvedCount;
    string linkedUserId;

    ResponseTeam();
    ResponseTeam(const string& id, const string& name, const string& spec,
                 bool avail = true, int count = 0, const string& userId = "None");

    string serialize() const;
    static bool deserialize(const string& line, ResponseTeam& outTeam);
    void printSummary() const;
};

#endif
