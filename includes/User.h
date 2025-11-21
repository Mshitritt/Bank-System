// User.h 
#ifndef USER_H
#define USER_H

#include <string>

class User {
private:
    int userID;
    std::string userName;

public:
    // constructor 
    User(int id, std::string name);
    virtual ~User() = default;

    // functions 
    int getId() const;
    std::string getName() const;

};


#endif