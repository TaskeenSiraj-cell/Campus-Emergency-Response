#ifndef INCIDENT_H
#define INCIDENT_H

#include <string>
using namespace std;

/**
 * Represents a campus emergency incident record.
 * Owned exclusively by the primary SinglyLinkedList<Incident>.
 * Secondary data structures hold non-owning Incident* pointers to avoid duplicate records.
 */
class Incident {
public:
    string incidentId;      // e.g., INC-1001
    string reporterId;      // User ID of the reporter
    string category;        // Medical, Fire, Electrical/Technical, Security, General Assistance
    string location;        // Campus building / zone
    string description;
    int severity;           // 1 (Low) to 5 (Critical); 3-5 Urgent, 1-2 Normal
    string status;          // Pending, Assigned, In Progress, Resolved
    string assignedTeamId;  // e.g., TM-101 or "None"
    int arrivalOrder;       // Monotonic sequence used as FIFO tie-breaker
    string reportedAt;      // Human-readable timestamp
    string resolutionNotes; // Notes entered on resolution
    bool inWaitingQueue;    // Tracks whether a Pending incident is in the Waiting LinkedQueue

    Incident();
    Incident(const string& id, const string& repId, const string& cat,
             const string& loc, const string& desc, int sev,
             int order, const string& timestamp);

    bool isUrgent() const;
    int statusRank() const;
    string serialize() const;
    static bool deserialize(const string& line, Incident& outIncident);
    void printRow() const;
    void printDetails() const;
};

#endif
