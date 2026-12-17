#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

/**
 * Represents a registered user account in the Campus Emergency Response System.
 * Roles supported: "Student", "Team", "Admin".
 * For "Team" users, linkedTeamId associates the login with a ResponseTeam unit.
 */
class User {
public:
    string userId;
    string name;
    string password;
    string role;         // "Student", "Team", "Admin"
    string linkedTeamId; // e.g., "TM-101" for Team accounts, "None" otherwise
    bool isActive;

    User();
    User(const string& id, const string& n, const string& pass,
         const string& r, const string& teamId = "None", bool active = true);

    string serialize() const;
    static bool deserialize(const string& line, User& outUser);
};

#endif
