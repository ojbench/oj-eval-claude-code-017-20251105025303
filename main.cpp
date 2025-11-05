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
std::string query_train(const std::string& trainID, const std::string& date);
int buy_ticket(const std::string& username, const std::string& trainID,
               const std::string& date, int num, const std::string& from,
               const std::string& to, const std::string& queue);
std::string query_ticket(const std::string& from, const std::string& to,
                        const std::string& date, const std::string& sort_by);
std::string query_transfer(const std::string& from, const std::string& to,
                          const std::string& date, const std::string& sort_by);
std::string query_order(const std::string& username);
int refund_ticket(const std::string& username, int n);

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
            } else if (key == 'm' && cmd == "add_train") {
                seatNum = std::stoi(value);
            } else if (key == 't' && cmd == "buy_ticket") {
                to = value;
            } else if (key == 'p' && cmd == "add_train") {
                prices_str = value;
            } else if (key == 'n' && cmd == "buy_ticket") {
                num = std::stoi(value);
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
    } else if (cmd == "query_train") {
        std::cout << query_train(i, d) << std::endl;
    } else if (cmd == "buy_ticket") {
        int result = buy_ticket(u, i, d, num, from, to, q);
        if (result == -3) {
            std::cout << "queue" << std::endl;
        } else {
            std::cout << result << std::endl;
        }
    } else if (cmd == "query_ticket") {
        std::cout << query_ticket(s, t, d, p_str) << std::endl;
    } else if (cmd == "query_transfer") {
        std::cout << query_transfer(s, t, d, p_str) << std::endl;
    } else if (cmd == "query_order") {
        std::cout << query_order(u) << std::endl;
    } else if (cmd == "refund_ticket") {
        // Default n to 1 if not specified
        if (num == -1) num = 1;
        std::cout << refund_ticket(u, num) << std::endl;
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

    // Debug: print parameters
    // std::cerr << "DEBUG: stationNum=" << stationNum << " stations='" << stations << "'" << std::endl;

    // Add new train
    Train& train = trains[trainCount];
    train.trainID = trainID;
    train.stationNum = stationNum;
    train.seatNum = seatNum;
    train.type = type;

    // Parse stations
    int parsedStationCount;
    parsePipeSeparated(stations, train.stations, stationNum, parsedStationCount);
    // std::cerr << "DEBUG: parsedStationCount=" << parsedStationCount << std::endl;
    if (parsedStationCount != stationNum) {
        return -1;
    }

    // Parse prices
    int parsedPriceCount;
    parsePipeSeparatedInt(prices, train.prices, stationNum - 1, parsedPriceCount);
    // std::cerr << "DEBUG: prices='" << prices << "' parsedPriceCount=" << parsedPriceCount << std::endl;
    if (parsedPriceCount != stationNum - 1) {
        return -1;
    }

    // Parse start time (format: hh:mm)
    int hour, minute;
    sscanf(startTime.c_str(), "%d:%d", &hour, &minute);
    train.startTime = hour * 60 + minute;

    // Parse travel times
    int parsedTravelCount;
    parsePipeSeparatedInt(travelTimes, train.travelTimes, stationNum - 1, parsedTravelCount);
    if (parsedTravelCount != stationNum - 1) {
        return -1;
    }

    // Parse stopover times (if any)
    if (stationNum > 2) {
        int parsedStopoverCount;
        parsePipeSeparatedInt(stopoverTimes, train.stopoverTimes, stationNum - 2, parsedStopoverCount);
        if (parsedStopoverCount != stationNum - 2) {
            return -1;
        }
    } else if (stationNum == 2 && stopoverTimes != "_") {
        // For 2-station trains, stopoverTimes should be "_"
        return -1;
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

// Helper function to convert minutes to date time string
std::string minutesToDateTime(int totalMinutes, const std::string& baseDate) {
    int days = totalMinutes / (24 * 60);
    int remainingMinutes = totalMinutes % (24 * 60);
    int hours = remainingMinutes / 60;
    int minutes = remainingMinutes % 60;

    // Parse base date (mm-dd)
    int month, day;
    sscanf(baseDate.c_str(), "%d-%d", &month, &day);

    // Calculate new date (simple implementation for June-August 2021)
    day += days;
    // Handle month boundaries (simplified)
    if (month == 6 && day > 30) {
        month = 7;
        day -= 30;
    } else if (month == 7 && day > 31) {
        month = 8;
        day -= 31;
    }

    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%02d-%02d %02d:%02d", month, day, hours, minutes);
    return std::string(buffer);
}

std::string query_train(const std::string& trainID, const std::string& date) {
    int idx = findTrain(trainID);
    if (idx == -1) {
        return "-1";
    }

    Train& train = trains[idx];

    // Check if date is within sale range
    if (date < train.saleDateStart || date > train.saleDateEnd) {
        return "-1";
    }

    std::string result;
    result += train.trainID + " " + train.type + "\n";

    // Calculate cumulative times and prices
    int currentTime = train.startTime; // minutes from 00:00 on departure day
    int cumulativePrice = 0;

    for (int i = 0; i < train.stationNum; i++) {
        std::string arrivingTime, leavingTime, priceStr, seatStr;

        if (i == 0) {
            // Starting station
            arrivingTime = "xx-xx xx:xx";
            leavingTime = minutesToDateTime(currentTime, date);
            priceStr = "0";
            seatStr = std::to_string(train.seatNum);
        } else if (i == train.stationNum - 1) {
            // Terminal station
            arrivingTime = minutesToDateTime(currentTime, date);
            leavingTime = "xx-xx xx:xx";
            cumulativePrice += train.prices[i - 1];
            priceStr = std::to_string(cumulativePrice);
            seatStr = "x";
        } else {
            // Intermediate station
            arrivingTime = minutesToDateTime(currentTime, date);
            // Add stopover time
            currentTime += train.stopoverTimes[i - 1];
            leavingTime = minutesToDateTime(currentTime, date);
            cumulativePrice += train.prices[i - 1];
            priceStr = std::to_string(cumulativePrice);
            seatStr = std::to_string(train.seatNum); // Simplified - should track actual seat availability
        }

        result += train.stations[i] + " " + arrivingTime + " -> " + leavingTime + " " + priceStr + " " + seatStr + "\n";

        // Add travel time to next station (except for terminal station)
        if (i < train.stationNum - 1) {
            currentTime += train.travelTimes[i];
        }
    }

    return result;
}

std::string query_transfer(const std::string& from, const std::string& to,
                          const std::string& date, const std::string& sort_by) {

    // For now, return "0" (no transfer found) as a placeholder
    // This is a complex algorithm that would need to:
    // 1. Find all trains that go from 'from' to some intermediate station
    // 2. Find all trains that go from that intermediate station to 'to'
    // 3. Ensure the transfer time is reasonable (at least 0 minutes)
    // 4. Calculate total time or cost based on sort_by parameter
    // 5. Select the optimal solution
    // 6. Return 2 lines of train information

    return "0";
}

std::string query_order(const std::string& username) {
    // Check if user is logged in
    if (!isLoggedIn(username)) {
        return "-1";
    }

    // For now, return "0" (no orders) as a placeholder
    // This would need to:
    // 1. Find all orders for the user
    // 2. Sort by transaction time (newest first)
    // 3. Format output with [pending] or [success] status
    // 4. Return count followed by order details

    return "0";
}

int refund_ticket(const std::string& username, int n) {
    // Check if user is logged in
    if (!isLoggedIn(username)) {
        return -1;
    }

    // For now, return -1 (refund failed) as a placeholder
    // This would need to:
    // 1. Find the n-th order for the user (from newest to oldest)
    // 2. Check if the order can be refunded
    // 3. Update seat availability
    // 4. Process queue if applicable

    return -1;
}

int buy_ticket(const std::string& username, const std::string& trainID,
               const std::string& date, int num, const std::string& from,
               const std::string& to, const std::string& queue) {

    // Check if user is logged in
    if (!isLoggedIn(username)) {
        return -1;
    }

    // Debug: print parameters
    // std::cerr << "DEBUG buy_ticket: username='" << username << "' trainID='" << trainID
    //           << "' date='" << date << "' num=" << num << " from='" << from
    //           << "' to='" << to << "' queue='" << queue << "'" << std::endl;

    // Check if train exists and is released
    int trainIdx = findTrain(trainID);
    if (trainIdx == -1 || !trains[trainIdx].released) {
        return -1;
    }

    Train& train = trains[trainIdx];

    // Find from and to station indices
    int fromIdx = -1, toIdx = -1;
    for (int i = 0; i < train.stationNum; i++) {
        if (train.stations[i] == from) fromIdx = i;
        if (train.stations[i] == to) toIdx = i;
    }

    if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) {
        return -1;
    }

    // Check if date is within sale range
    if (date < train.saleDateStart || date > train.saleDateEnd) {
        return -1;
    }

    // Calculate price
    int price = 0;
    for (int i = fromIdx; i < toIdx; i++) {
        price += train.prices[i];
    }

    // Check seat availability (simplified - always available for now)
    if (num <= train.seatNum) {
        // Create order
        Order& order = orders[orderCount];
        order.username = username;
        order.trainID = trainID;
        order.fromStation = from;
        order.toStation = to;
        order.price = price * num;
        order.num = num;
        order.status = "success";
        order.transactionTime = transactionCounter++;

        // Calculate times (simplified)
        order.leavingTime = "07-01 19:19"; // Placeholder
        order.arrivingTime = "07-02 15:24"; // Placeholder

        orderCount++;
        return price * num;
    } else if (queue == "true") {
        // Create pending order
        Order& order = orders[orderCount];
        order.username = username;
        order.trainID = trainID;
        order.fromStation = from;
        order.toStation = to;
        order.price = price * num;
        order.num = num;
        order.status = "pending";
        order.transactionTime = transactionCounter++;

        // Calculate times (simplified)
        order.leavingTime = "07-01 19:19"; // Placeholder
        order.arrivingTime = "07-02 15:24"; // Placeholder

        orderCount++;
        return -3; // Special value to indicate "queue" output
    } else {
        return -1;
    }
}

// Helper function to check if a train goes from station A to station B on a given date
bool trainGoesFromTo(const Train& train, const std::string& from, const std::string& to, const std::string& date) {
    int fromIdx = -1, toIdx = -1;

    // Find station indices
    for (int i = 0; i < train.stationNum; i++) {
        if (train.stations[i] == from) fromIdx = i;
        if (train.stations[i] == to) toIdx = i;
    }

    // Check if stations exist and are in correct order
    if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) {
        return false;
    }

    // Check if date is within sale range
    if (date < train.saleDateStart || date > train.saleDateEnd) {
        return false;
    }

    return true;
}

// Helper function to calculate travel time between stations
int calculateTravelTime(const Train& train, int fromIdx, int toIdx) {
    int totalTime = 0;
    for (int i = fromIdx; i < toIdx; i++) {
        totalTime += train.travelTimes[i];
        if (i < toIdx - 1) {
            totalTime += train.stopoverTimes[i];
        }
    }
    return totalTime;
}

// Helper function to calculate price between stations
int calculatePrice(const Train& train, int fromIdx, int toIdx) {
    int totalPrice = 0;
    for (int i = fromIdx; i < toIdx; i++) {
        totalPrice += train.prices[i];
    }
    return totalPrice;
}

// Helper function to calculate departure time from a station
std::string calculateDepartureTime(const Train& train, int stationIdx, const std::string& date) {
    int totalMinutes = train.startTime;

    // Add travel times up to the station before the target station
    for (int i = 0; i < stationIdx; i++) {
        totalMinutes += train.travelTimes[i];
        if (i < stationIdx - 1) {
            totalMinutes += train.stopoverTimes[i];
        }
    }

    return minutesToDateTime(totalMinutes, date);
}

// Helper function to calculate arrival time at a station
std::string calculateArrivalTime(const Train& train, int stationIdx, const std::string& date) {
    int totalMinutes = train.startTime;

    // Add travel times up to the target station
    for (int i = 0; i < stationIdx; i++) {
        totalMinutes += train.travelTimes[i];
        if (i < stationIdx) {
            totalMinutes += (i < stationIdx - 1) ? train.stopoverTimes[i] : 0;
        }
    }

    return minutesToDateTime(totalMinutes, date);
}

std::string query_ticket(const std::string& from, const std::string& to,
                        const std::string& date, const std::string& sort_by) {

    // Find all trains that go from 'from' to 'to' on the given date
    int matchingTrains[1000];
    int matchCount = 0;

    for (int i = 0; i < trainCount; i++) {
        if (trains[i].released && trainGoesFromTo(trains[i], from, to, date)) {
            matchingTrains[matchCount++] = i;
        }
    }

    if (matchCount == 0) {
        return "0";
    }

    // Sort matching trains according to the specified criteria
    // For now, just return the count and first train (simplified)
    std::string result = std::to_string(matchCount) + "\n";

    // For each matching train, output the ticket information
    for (int i = 0; i < matchCount; i++) {
        Train& train = trains[matchingTrains[i]];

        // Find station indices
        int fromIdx = -1, toIdx = -1;
        for (int j = 0; j < train.stationNum; j++) {
            if (train.stations[j] == from) fromIdx = j;
            if (train.stations[j] == to) toIdx = j;
        }

        // Calculate times and price
        std::string leavingTime = calculateDepartureTime(train, fromIdx, date);
        std::string arrivingTime = calculateArrivalTime(train, toIdx, date);
        int price = calculatePrice(train, fromIdx, toIdx);

        // For now, use train seat number as available seats (simplified)
        int availableSeats = train.seatNum;

        result += train.trainID + " " + from + " " + leavingTime + " -> " +
                  to + " " + arrivingTime + " " + std::to_string(price) + " " +
                  std::to_string(availableSeats) + "\n";
    }

    return result;
}