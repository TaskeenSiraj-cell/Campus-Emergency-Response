// include/Models.h
#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <string>
using namespace std;

class User {
public:
    string userId;
    string name;
    string password;
    string role; // "Student", "Team", "Admin"

    User() {}
    User(string id, string n, string pass, string r)
        : userId(id), name(n), password(pass), role(r) {}
};

class ResponseTeam {
public:
    string teamId;
    string teamName;
    string specialization; // Medical, Fire, Electrical/Technical, Security, General Assistance
    bool isAvailable;
    int resolvedCount;

    ResponseTeam() : isAvailable(true), resolvedCount(0) {}
    ResponseTeam(string id, string name, string spec, bool avail = true, int count = 0)
        : teamId(id), teamName(name), specialization(spec), isAvailable(avail), resolvedCount(count) {}
};

class Incident {
public:
    string incidentId;     // e.g., INC-1001
    string reporterId;
    string category;
    string location;
    string description;
    int severity;          // 1 to 5
    string status;         // Pending, Assigned, In Progress, Resolved
    string assignedTeamId;
    int arrivalOrder;      // Tie-breaker for equal priority

    Incident() : severity(1), status("Pending"), assignedTeamId("None"), arrivalOrder(0) {}
    Incident(string id, string repId, string cat, string loc, string desc, int sev, int order)
        : incidentId(id), reporterId(repId), category(cat), location(loc),
          description(desc), severity(sev), status("Pending"), assignedTeamId("None"), arrivalOrder(order) {}
};

#endif