#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>

// Forward declarations for basic structures
struct User {
    std::string username;
    std::string password;
    std::string name;
    std::string mailAddr;
    int privilege;
    bool loggedIn;

    User() : privilege(0), loggedIn(false) {}
};

struct Station {
    std::string name;
    int arrivalTime; // in minutes from reference
    int departureTime; // in minutes from reference
    int cumulativePrice;
    int remainingSeats;
};

struct Train {
    std::string trainID;
    int stationNum;
    int seatNum;
    std::string stations[100]; // max 100 stations
    int prices[99]; // stationNum-1 prices
    int startTime; // in minutes from 00:00
    int travelTimes[99]; // stationNum-1 travel times
    int stopoverTimes[98]; // stationNum-2 stopover times
    std::string saleDateStart;
    std::string saleDateEnd;
    char type;
    bool released;

    Train() : stationNum(0), seatNum(0), startTime(0), released(false) {}
};

// Global variables for data storage
User users[10000]; // Assume maximum 10000 users
int userCount = 0;

Train trains[1000]; // Assume maximum 1000 trains
int trainCount = 0;

// Function prototypes
int add_user(const std::string& cur_username, const std::string& username,
             const std::string& password, const std::string& name,
             const std::string& mailAddr, int privilege);
int login(const std::string& username, const std::string& password);
int logout(const std::string& username);
std::string query_profile(const std::string& cur_username, const std::string& username);
std::string modify_profile(const std::string& cur_username, const std::string& username,
                          const std::string& password, const std::string& name,
                          const std::string& mailAddr, int privilege);
int add_train(const std::string& trainID, int stationNum, int seatNum,
              const std::string& stations, const std::string& prices,
              const std::string& startTime, const std::string& travelTimes,
              const std::string& stopoverTimes, const std::string& saleDate,
              char type);
int release_train(const std::string& trainID);
int delete_train(const std::string& trainID);

// Helper functions
int findUser(const std::string& username) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].username == username) {
            return i;
        }
    }
    return -1;
}

int findTrain(const std::string& trainID) {
    for (int i = 0; i < trainCount; i++) {
        if (trains[i].trainID == trainID) {
            return i;
        }
    }
    return -1;
}

bool isLoggedIn(const std::string& username) {
    int idx = findUser(username);
    return idx != -1 && users[idx].loggedIn;
}

// Main command processing function
void processCommand(const std::string& command) {
    // Basic command parsing structure
    // This will be expanded to handle all commands

    if (command == "exit") {
        std::cout << "bye" << std::endl;
        exit(0);
    } else if (command == "clean") {
        // Reset all data
        userCount = 0;
        trainCount = 0;
        std::cout << "0" << std::endl;
    } else {
        // Placeholder for other commands
        std::cout << "-1" << std::endl;
    }
}

int main() {
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        processCommand(line);
    }

    return 0;
}

// Implementation of command functions
int add_user(const std::string& cur_username, const std::string& username,
             const std::string& password, const std::string& name,
             const std::string& mailAddr, int privilege) {

    // Check if username already exists
    if (findUser(username) != -1) {
        return -1;
    }

    // First user special case
    if (userCount == 0) {
        users[0].username = username;
        users[0].password = password;
        users[0].name = name;
        users[0].mailAddr = mailAddr;
        users[0].privilege = 10;
        userCount++;
        return 0;
    }

    // Check if current user is logged in and has higher privilege
    int cur_idx = findUser(cur_username);
    if (cur_idx == -1 || !users[cur_idx].loggedIn) {
        return -1;
    }

    if (privilege >= users[cur_idx].privilege) {
        return -1;
    }

    // Add new user
    users[userCount].username = username;
    users[userCount].password = password;
    users[userCount].name = name;
    users[userCount].mailAddr = mailAddr;
    users[userCount].privilege = privilege;
    userCount++;

    return 0;
}

int login(const std::string& username, const std::string& password) {
    int idx = findUser(username);
    if (idx == -1) {
        return -1;
    }

    if (users[idx].password != password) {
        return -1;
    }

    if (users[idx].loggedIn) {
        return -1;
    }

    users[idx].loggedIn = true;
    return 0;
}

int logout(const std::string& username) {
    int idx = findUser(username);
    if (idx == -1 || !users[idx].loggedIn) {
        return -1;
    }

    users[idx].loggedIn = false;
    return 0;
}

std::string query_profile(const std::string& cur_username, const std::string& username) {
    int cur_idx = findUser(cur_username);
    int target_idx = findUser(username);

    if (cur_idx == -1 || target_idx == -1 || !users[cur_idx].loggedIn) {
        return "-1";
    }

    // Check permission: current user privilege > target user privilege OR same user
    if (users[cur_idx].privilege <= users[target_idx].privilege &&
        cur_username != username) {
        return "-1";
    }

    return users[target_idx].username + " " + users[target_idx].name + " " +
           users[target_idx].mailAddr + " " + std::to_string(users[target_idx].privilege);
}

std::string modify_profile(const std::string& cur_username, const std::string& username,
                          const std::string& password, const std::string& name,
                          const std::string& mailAddr, int privilege) {
    int cur_idx = findUser(cur_username);
    int target_idx = findUser(username);

    if (cur_idx == -1 || target_idx == -1 || !users[cur_idx].loggedIn) {
        return "-1";
    }

    // Check permission: current user privilege > target user privilege OR same user
    if (users[cur_idx].privilege <= users[target_idx].privilege &&
        cur_username != username) {
        return "-1";
    }

    // Check if privilege modification is valid
    if (privilege != -1 && privilege >= users[cur_idx].privilege) {
        return "-1";
    }

    // Apply modifications
    if (!password.empty()) {
        users[target_idx].password = password;
    }
    if (!name.empty()) {
        users[target_idx].name = name;
    }
    if (!mailAddr.empty()) {
        users[target_idx].mailAddr = mailAddr;
    }
    if (privilege != -1) {
        users[target_idx].privilege = privilege;
    }

    return users[target_idx].username + " " + users[target_idx].name + " " +
           users[target_idx].mailAddr + " " + std::to_string(users[target_idx].privilege);
}

int add_train(const std::string& trainID, int stationNum, int seatNum,
              const std::string& stations, const std::string& prices,
              const std::string& startTime, const std::string& travelTimes,
              const std::string& stopoverTimes, const std::string& saleDate,
              char type) {

    // Check if trainID already exists
    if (findTrain(trainID) != -1) {
        return -1;
    }

    // Add new train
    Train& train = trains[trainCount];
    train.trainID = trainID;
    train.stationNum = stationNum;
    train.seatNum = seatNum;
    train.type = type;

    // Parse stations (separated by |)
    // This is a simplified parsing - will need more robust parsing

    // Parse start time (format: hh:mm)
    int hour, minute;
    sscanf(startTime.c_str(), "%d:%d", &hour, &minute);
    train.startTime = hour * 60 + minute;

    // Parse sale date (format: mm-dd|mm-dd)
    size_t pipe_pos = saleDate.find('|');
    if (pipe_pos != std::string::npos) {
        train.saleDateStart = saleDate.substr(0, pipe_pos);
        train.saleDateEnd = saleDate.substr(pipe_pos + 1);
    }

    trainCount++;
    return 0;
}

int release_train(const std::string& trainID) {
    int idx = findTrain(trainID);
    if (idx == -1) {
        return -1;
    }

    trains[idx].released = true;
    return 0;
}

int delete_train(const std::string& trainID) {
    int idx = findTrain(trainID);
    if (idx == -1 || trains[idx].released) {
        return -1;
    }

    // Remove train by shifting array
    for (int i = idx; i < trainCount - 1; i++) {
        trains[i] = trains[i + 1];
    }
    trainCount--;
    return 0;
}