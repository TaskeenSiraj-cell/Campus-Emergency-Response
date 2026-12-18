#include "../include/Incident.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Incident::Incident()
    : severity(1), status("Pending"), assignedTeamId("None"),
      arrivalOrder(0), reportedAt("N/A"), resolutionNotes("None"),
      inWaitingQueue(false) {}

Incident::Incident(const string& id, const string& repId, const string& cat,
                   const string& loc, const string& desc, int sev,
                   int order, const string& timestamp)
    : incidentId(id), reporterId(repId), category(cat), location(loc),
      description(desc), severity(sev), status("Pending"),
      assignedTeamId("None"), arrivalOrder(order), reportedAt(timestamp),
      resolutionNotes("None"), inWaitingQueue(false) {}

bool Incident::isUrgent() const {
    return severity >= 3;
}

int Incident::statusRank() const {
    if (status == "Pending") return 1;
    if (status == "Assigned") return 2;
    if (status == "In Progress") return 3;
    if (status == "Resolved") return 4;
    return 5;
}

string Incident::serialize() const {
    return incidentId + "|" + reporterId + "|" + category + "|" +
           location + "|" + description + "|" + to_string(severity) + "|" +
           status + "|" + assignedTeamId + "|" + to_string(arrivalOrder) + "|" +
           reportedAt + "|" + resolutionNotes + "|" + (inWaitingQueue ? "1" : "0");
}

bool Incident::deserialize(const string& line, Incident& outIncident) {
    if (line.empty()) return false;
    stringstream ss(line);
    string id, repId, cat, loc, desc, sevStr, stat, teamId, orderStr, ts, notes, waitStr;

    if (!getline(ss, id, '|')) return false;
    if (!getline(ss, repId, '|')) return false;
    if (!getline(ss, cat, '|')) return false;
    if (!getline(ss, loc, '|')) return false;
    if (!getline(ss, desc, '|')) return false;
    if (!getline(ss, sevStr, '|')) return false;
    if (!getline(ss, stat, '|')) return false;
    if (!getline(ss, teamId, '|')) return false;
    if (!getline(ss, orderStr, '|')) return false;
    if (!getline(ss, ts, '|')) ts = "N/A";
    if (!getline(ss, notes, '|')) notes = "None";
    if (!getline(ss, waitStr, '|')) waitStr = "0";

    int sev = 1;
    int order = 0;
    try {
        sev = stoi(sevStr);
        order = stoi(orderStr);
    } catch (...) {
        return false;
    }

    Incident inc(id, repId, cat, loc, desc, sev, order, ts);
    inc.status = stat;
    inc.assignedTeamId = teamId;
    inc.resolutionNotes = notes;
    inc.inWaitingQueue = (waitStr == "1" && stat == "Pending");
    outIncident = inc;
    return true;
}

void Incident::printRow() const {
    string shortLoc = location.length() > 16 ? location.substr(0, 13) + "..." : location;
    string shortCat = category.length() > 20 ? category.substr(0, 17) + "..." : category;
    cout << left << setw(10) << incidentId
         << setw(11) << reporterId
         << setw(21) << shortCat
         << setw(18) << shortLoc
         << setw(5)  << severity
         << setw(13) << status
         << setw(10) << assignedTeamId
         << setw(7)  << arrivalOrder << "\n";
}

void Incident::printDetails() const {
    cout << "------------------------------------------------------------\n";
    cout << " Incident ID     : " << incidentId
         << (isUrgent() ? " [URGENT]" : " [NORMAL]") << "\n";
    cout << " Reporter ID     : " << reporterId << "\n";
    cout << " Category        : " << category << "\n";
    cout << " Location        : " << location << "\n";
    cout << " Severity        : " << severity << " / 5\n";
    cout << " Status          : " << status
         << (inWaitingQueue ? " (Waiting for Team)" : "") << "\n";
    cout << " Assigned Team   : " << assignedTeamId << "\n";
    cout << " Arrival Order   : #" << arrivalOrder << "\n";
    cout << " Reported At     : " << reportedAt << "\n";
    cout << " Description     : " << description << "\n";
    if (status == "Resolved" || resolutionNotes != "None") {
        cout << " Resolution Note : " << resolutionNotes << "\n";
    }
    cout << "------------------------------------------------------------\n";
}
