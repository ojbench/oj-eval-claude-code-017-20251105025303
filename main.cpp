#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <vector>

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

struct Order {
    std::string username;
    std::string trainID;
    std::string fromStation;
    std::string toStation;
    std::string leavingTime;
    std::string arrivingTime;
    int price;
    int num;
    std::string status; // "success", "pending", "refunded"
    int transactionTime;

    Order() : price(0), num(0), transactionTime(0) {}
};

// Global variables for data storage
User users[10000]; // Assume maximum 10000 users
int userCount = 0;

Train trains[1000]; // Assume maximum 1000 trains
int trainCount = 0;

Order orders[100000]; // Assume maximum 100000 orders
int orderCount = 0;
int transactionCounter = 0;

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

// Helper function to parse command arguments
void parseArgs(const std::string& command, std::string& cmd,
               std::string& c, std::string& u, std::string& p,
               std::string& n, std::string& m, int& g,
               std::string& i, int& stationNum, int& seatNum,
               std::string& s, std::string& prices_str,
               std::string& x, std::string& t, std::string& o,
               std::string& d, char& y,
               std::string& from, std::string& to, int& num,
               std::string& q) {

    // Reset all parameters
    cmd = c = u = p = n = m = s = prices_str = x = t = o = d = from = to = q = "";
    g = -1;
    stationNum = seatNum = num = -1;
    y = '\0';

    // Extract command name
    size_t space_pos = command.find(' ');
    if (space_pos != std::string::npos) {
        cmd = command.substr(0, space_pos);
    } else {
        cmd = command;
        return;
    }

    // Parse parameters
    std::string remaining = command.substr(space_pos + 1);
    size_t pos = 0;

    while (pos < remaining.length()) {
        if (remaining[pos] == '-') {
            char key = remaining[pos + 1];
            pos += 2;

            // Skip spaces
            while (pos < remaining.length() && remaining[pos] == ' ') pos++;

            // Extract value
            std::string value;
            while (pos < remaining.length() && remaining[pos] != ' ') {
                value += remaining[pos];
                pos++;
            }

            // Assign to appropriate variable
            switch (key) {
                case 'c': c = value; break;
                case 'u': u = value; break;
                case 'p': p = value; break;
                case 'n': n = value; break;
                case 'm': m = value; break;
                case 'g': g = std::stoi(value); break;
                case 'i': i = value; break;
                case 's': s = value; break;
                case 'x': x = value; break;
                case 't': t = value; break;
                case 'o': o = value; break;
                case 'd': d = value; break;
                case 'y': y = value[0]; break;
                case 'f': from = value; break;
                case 'q': q = value; break;
            }

            // Handle special cases for duplicate parameter names
            if (key == 'n' && cmd == "add_train") {
                stationNum = std::stoi(value);
            }
            if (key == 'm' && cmd == "add_train") {
                seatNum = std::stoi(value);
            }
            if (key == 't' && cmd == "buy_ticket") {
                to = value;
            }
        } else {
            pos++;
        }
    }
}

// Main command processing function
void processCommand(const std::string& command) {
    std::string cmd, c, u, p_str, n, m, i, s, prices_str, x, t, o, d, from, to, q;
    int g = -1, stationNum = -1, seatNum = -1, num = -1;
    char y = '\0';

    parseArgs(command, cmd, c, u, p_str, n, m, g, i, stationNum, seatNum,
              s, prices_str, x, t, o, d, y, from, to, num, q);

    if (cmd == "exit") {
        std::cout << "bye" << std::endl;
        exit(0);
    } else if (cmd == "clean") {
        // Reset all data
        userCount = 0;
        trainCount = 0;
        orderCount = 0;
        transactionCounter = 0;
        std::cout << "0" << std::endl;
    } else if (cmd == "add_user") {
        std::cout << add_user(c, u, p_str, n, m, g) << std::endl;
    } else if (cmd == "login") {
        std::cout << login(u, p_str) << std::endl;
    } else if (cmd == "logout") {
        std::cout << logout(u) << std::endl;
    } else if (cmd == "query_profile") {
        std::cout << query_profile(c, u) << std::endl;
    } else if (cmd == "modify_profile") {
        std::cout << modify_profile(c, u, p_str, n, m, g) << std::endl;
    } else if (cmd == "add_train") {
        std::cout << add_train(i, stationNum, seatNum, s, prices_str, x, t, o, d, y) << std::endl;
    } else if (cmd == "release_train") {
        std::cout << release_train(i) << std::endl;
    } else if (cmd == "delete_train") {
        std::cout << delete_train(i) << std::endl;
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

// Helper function to parse pipe-separated values
void parsePipeSeparated(const std::string& str, std::string* arr, int maxCount, int& count) {
    count = 0;
    size_t start = 0;
    size_t end = str.find('|');

    while (end != std::string::npos && count < maxCount) {
        arr[count] = str.substr(start, end - start);
        count++;
        start = end + 1;
        end = str.find('|', start);
    }

    if (start < str.length() && count < maxCount) {
        arr[count] = str.substr(start);
        count++;
    }
}

// Helper function to parse pipe-separated integers
void parsePipeSeparatedInt(const std::string& str, int* arr, int maxCount, int& count) {
    count = 0;
    size_t start = 0;
    size_t end = str.find('|');

    while (end != std::string::npos && count < maxCount) {
        arr[count] = std::stoi(str.substr(start, end - start));
        count++;
        start = end + 1;
        end = str.find('|', start);
    }

    if (start < str.length() && count < maxCount) {
        arr[count] = std::stoi(str.substr(start));
        count++;
    }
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

    // Validate parameters
    if (stationNum < 2 || stationNum > 100 || seatNum <= 0 || seatNum > 100000) {
        return -1;
    }

    // Add new train
    Train& train = trains[trainCount];
    train.trainID = trainID;
    train.stationNum = stationNum;
    train.seatNum = seatNum;
    train.type = type;

    // Parse stations
    parsePipeSeparated(stations, train.stations, stationNum, train.stationNum);

    // Parse prices
    parsePipeSeparatedInt(prices, train.prices, stationNum - 1, train.stationNum);

    // Parse start time (format: hh:mm)
    int hour, minute;
    sscanf(startTime.c_str(), "%d:%d", &hour, &minute);
    train.startTime = hour * 60 + minute;

    // Parse travel times
    parsePipeSeparatedInt(travelTimes, train.travelTimes, stationNum - 1, train.stationNum);

    // Parse stopover times (if any)
    if (stationNum > 2) {
        parsePipeSeparatedInt(stopoverTimes, train.stopoverTimes, stationNum - 2, train.stationNum);
    }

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