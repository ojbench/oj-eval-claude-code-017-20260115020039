#include <iostream>
#include <cstring>
#include <cstdio>
#include <string>
#include <cctype>

using namespace std;

const int MAX_USERS = 20000;
const int MAX_TRAINS = 20000;
const int MAX_STATIONS = 100;
const int MAX_ORDERS = 200000;
const int MAX_ORDERS_PER_USER = 500;

struct User {
    char username[25];
    char password[35];
    char name[20];
    char mailAddr[35];
    int privilege;
    bool isOnline;
    int orderCount;
    int orderIds[MAX_ORDERS_PER_USER];
};

struct Station {
    char name[15];
};

struct Train {
    char trainID[25];
    int stationNum;
    int seatNum;
    Station stations[MAX_STATIONS];
    int prices[MAX_STATIONS];
    char startTime[10];
    int travelTimes[MAX_STATIONS];
    int stopoverTimes[MAX_STATIONS];
    char saleDateStart[10];
    char saleDateEnd[10];
    char type;
    bool isReleased;
    int dailySeats[100][MAX_STATIONS];
};

struct Order {
    char username[25];
    char trainID[25];
    char date[10];
    char startStation[15];
    char endStation[15];
    char leaveTime[20];
    char arriveTime[20];
    int price;
    int num;
    char status[15];
    int timestamp;
};

User users[MAX_USERS];
Train trains[MAX_TRAINS];
Order orders[MAX_ORDERS];
int userCount = 0;
int trainCount = 0;
int orderCount = 0;
int globalTimestamp = 0;

char param_c[25];
char param_u[25];
char param_p[35];
char param_n[20];
char param_m[35];
int param_g;
char param_i[25];
int param_n_int;
int param_m_int;
char param_s[1000];
char param_p_str[1000];
char param_x[10];
char param_t[1000];
char param_o[1000];
char param_d[10];
char param_y;
char param_f[15];
char param_t_str[15];
char param_q[10];
int param_n_int2;

void resetParams() {
    param_c[0] = '\0';
    param_u[0] = '\0';
    param_p[0] = '\0';
    param_n[0] = '\0';
    param_m[0] = '\0';
    param_g = -1;
    param_i[0] = '\0';
    param_n_int = 0;
    param_m_int = 0;
    param_s[0] = '\0';
    param_p_str[0] = '\0';
    param_x[0] = '\0';
    param_t[0] = '\0';
    param_o[0] = '\0';
    param_d[0] = '\0';
    param_y = 'G';
    param_f[0] = '\0';
    param_t_str[0] = '\0';
    param_q[0] = '\0';
    strcpy(param_q, "false");
    param_n_int2 = 1;
}

void parseCommand(const string& cmd) {
    resetParams();
    size_t pos = 0;
    while (pos < cmd.length()) {
        if (cmd[pos] != ' ' && cmd[pos] != '-') {
            pos++;
            continue;
        }
        if (cmd[pos] == ' ') {
            pos++;
            continue;
        }
        if (pos + 1 >= cmd.length()) break;

        char key = cmd[pos + 1];
        pos += 3;
        if (pos >= cmd.length()) break;

        size_t end = cmd.length();
        size_t nextSpace = cmd.find(" -", pos);
        if (nextSpace != string::npos && nextSpace < end) {
            end = nextSpace;
        }

        string value = cmd.substr(pos, end - pos);

        switch (key) {
            case 'c': strncpy(param_c, value.c_str(), 24); param_c[24] = '\0'; break;
            case 'u': strncpy(param_u, value.c_str(), 24); param_u[24] = '\0'; break;
            case 'p': strncpy(param_p, value.c_str(), 34); param_p[34] = '\0'; break;
            case 'n':
                if (value.find_first_not_of("0123456789") == string::npos) {
                    param_n_int = atoi(value.c_str());
                    param_n_int2 = atoi(value.c_str());
                } else {
                    strncpy(param_n, value.c_str(), 19); param_n[19] = '\0';
                }
                break;
            case 'm':
                if (value.find_first_not_of("0123456789") == string::npos) {
                    param_m_int = atoi(value.c_str());
                } else {
                    strncpy(param_m, value.c_str(), 34); param_m[34] = '\0';
                }
                break;
            case 'g': param_g = atoi(value.c_str()); break;
            case 'i': strncpy(param_i, value.c_str(), 24); param_i[24] = '\0'; break;
            case 's': strncpy(param_s, value.c_str(), 999); param_s[999] = '\0'; break;
            case 'x': strncpy(param_x, value.c_str(), 9); param_x[9] = '\0'; break;
            case 't':
                if (value.find('|') != string::npos || value.find_first_not_of("0123456789") == string::npos) {
                    strncpy(param_t, value.c_str(), 999); param_t[999] = '\0';
                } else {
                    strncpy(param_t_str, value.c_str(), 14); param_t_str[14] = '\0';
                }
                break;
            case 'o': strncpy(param_o, value.c_str(), 999); param_o[999] = '\0'; break;
            case 'd': strncpy(param_d, value.c_str(), 9); param_d[9] = '\0'; break;
            case 'y': param_y = value[0]; break;
            case 'f': strncpy(param_f, value.c_str(), 14); param_f[14] = '\0'; break;
            case 'q': strncpy(param_q, value.c_str(), 9); param_q[9] = '\0'; break;
        }

        pos = end;
    }
}

int findUser(const char* username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i;
        }
    }
    return -1;
}

int findTrain(const char* trainID) {
    for (int i = 0; i < trainCount; i++) {
        if (strcmp(trains[i].trainID, trainID) == 0) {
            return i;
        }
    }
    return -1;
}

int findStationInTrain(Train& train, const char* station) {
    for (int i = 0; i < train.stationNum; i++) {
        if (strcmp(train.stations[i].name, station) == 0) {
            return i;
        }
    }
    return -1;
}

int dateToDays(const char* date) {
    int month, day;
    sscanf(date, "%d-%d", &month, &day);
    int days = 0;
    for (int m = 6; m < month; m++) {
        if (m == 6 || m == 8) days += 30;
        else if (m == 7) days += 31;
    }
    days += day;
    return days;
}

void addTimeToDate(const char* date, const char* time, int minutes, char* result) {
    int month, day, hour, minute;
    sscanf(date, "%d-%d", &month, &day);
    sscanf(time, "%d:%d", &hour, &minute);

    minute += minutes;
    while (minute >= 60) {
        minute -= 60;
        hour++;
    }
    while (hour >= 24) {
        hour -= 24;
        day++;
    }

    int daysInMonth[] = {0, 30, 31, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (month <= 12 && day > daysInMonth[month - 5]) {
        day -= daysInMonth[month - 5];
        month++;
    }

    sprintf(result, "%02d-%02d %02d:%02d", month, day, hour, minute);
}

void addUser() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    if (strlen(param_u) == 0 || strlen(param_p) == 0 ||
        strlen(param_n) == 0 || strlen(param_m) == 0) {
        cout << -1 << endl;
        return;
    }

    if (userCount == 0) {
        param_g = 10;
        if (findUser(param_u) != -1) {
            cout << -1 << endl;
            return;
        }
        strcpy(users[userCount].username, param_u);
        strcpy(users[userCount].password, param_p);
        strcpy(users[userCount].name, param_n);
        strcpy(users[userCount].mailAddr, param_m);
        users[userCount].privilege = param_g;
        users[userCount].isOnline = false;
        users[userCount].orderCount = 0;
        userCount++;
        cout << 0 << endl;
        return;
    }

    if (strlen(param_c) == 0) {
        cout << -1 << endl;
        return;
    }

    int cIdx = findUser(param_c);
    if (cIdx == -1 || !users[cIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    if (findUser(param_u) != -1) {
        cout << -1 << endl;
        return;
    }

    if (param_g >= users[cIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    strcpy(users[userCount].username, param_u);
    strcpy(users[userCount].password, param_p);
    strcpy(users[userCount].name, param_n);
    strcpy(users[userCount].mailAddr, param_m);
    users[userCount].privilege = param_g;
    users[userCount].isOnline = false;
    users[userCount].orderCount = 0;
    userCount++;
    cout << 0 << endl;
}

void login() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findUser(param_u);
    if (idx == -1 || strcmp(users[idx].password, param_p) != 0 || users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    users[idx].isOnline = true;
    cout << 0 << endl;
}

void logout() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findUser(param_u);
    if (idx == -1 || !users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    users[idx].isOnline = false;
    cout << 0 << endl;
}

void queryProfile() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int cIdx = findUser(param_c);
    int uIdx = findUser(param_u);

    if (cIdx == -1 || uIdx == -1 || !users[cIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    if (cIdx != uIdx && users[cIdx].privilege <= users[uIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    cout << users[uIdx].username << " " << users[uIdx].name << " "
         << users[uIdx].mailAddr << " " << users[uIdx].privilege << endl;
}

void modifyProfile() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int cIdx = findUser(param_c);
    int uIdx = findUser(param_u);

    if (cIdx == -1 || uIdx == -1 || !users[cIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    if (cIdx != uIdx && users[cIdx].privilege <= users[uIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    if (param_g != -1 && param_g >= users[cIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    if (strlen(param_p) > 0) strcpy(users[uIdx].password, param_p);
    if (strlen(param_n) > 0) strcpy(users[uIdx].name, param_n);
    if (strlen(param_m) > 0) strcpy(users[uIdx].mailAddr, param_m);
    if (param_g != -1) users[uIdx].privilege = param_g;

    cout << users[uIdx].username << " " << users[uIdx].name << " "
         << users[uIdx].mailAddr << " " << users[uIdx].privilege << endl;
}

void addTrain() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    if (findTrain(param_i) != -1) {
        cout << -1 << endl;
        return;
    }

    int stationNum = param_n_int;
    int seatNum = param_m_int;

    strcpy(trains[trainCount].trainID, param_i);
    trains[trainCount].stationNum = stationNum;
    trains[trainCount].seatNum = seatNum;
    strcpy(trains[trainCount].startTime, param_x);
    trains[trainCount].type = param_y;
    trains[trainCount].isReleased = false;

    char tempS[1000];
    strcpy(tempS, param_s);
    char* token = strtok(tempS, "|");
    for (int j = 0; j < stationNum && token != NULL; j++) {
        strcpy(trains[trainCount].stations[j].name, token);
        token = strtok(NULL, "|");
    }

    char tempP[1000];
    strcpy(tempP, param_p_str);
    token = strtok(tempP, "|");
    for (int j = 0; j < stationNum - 1 && token != NULL; j++) {
        trains[trainCount].prices[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    char tempT[1000];
    strcpy(tempT, param_t);
    token = strtok(tempT, "|");
    for (int j = 0; j < stationNum - 1 && token != NULL; j++) {
        trains[trainCount].travelTimes[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    char tempO[1000];
    strcpy(tempO, param_o);
    token = strtok(tempO, "|");
    for (int j = 0; j < stationNum - 2 && token != NULL; j++) {
        trains[trainCount].stopoverTimes[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    char tempD[100];
    strcpy(tempD, param_d);
    token = strtok(tempD, "|");
    strcpy(trains[trainCount].saleDateStart, token);
    token = strtok(NULL, "|");
    strcpy(trains[trainCount].saleDateEnd, token);

    for (int d = 0; d < 100; d++) {
        for (int j = 0; j < stationNum; j++) {
            trains[trainCount].dailySeats[d][j] = seatNum;
        }
    }

    trainCount++;
    cout << 0 << endl;
}

void releaseTrain() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findTrain(param_i);
    if (idx == -1 || trains[idx].isReleased) {
        cout << -1 << endl;
        return;
    }

    trains[idx].isReleased = true;
    cout << 0 << endl;
}

void queryTrain() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findTrain(param_i);
    if (idx == -1) {
        cout << -1 << endl;
        return;
    }

    Train& train = trains[idx];
    int dateOffset = dateToDays(param_d) - dateToDays(train.saleDateStart);

    cout << train.trainID << " " << train.type << endl;

    int accumPrice = 0;
    int accumTime = 0;
    char timeBuf[20];

    for (int j = 0; j < train.stationNum; j++) {
        cout << train.stations[j].name << " ";

        if (j == 0) {
            cout << "xx-xx xx:xx";
        } else {
            addTimeToDate(param_d, train.startTime, accumTime, timeBuf);
            cout << timeBuf;
        }

        cout << " -> ";

        if (j == train.stationNum - 1) {
            cout << "xx-xx xx:xx";
        } else {
            addTimeToDate(param_d, train.startTime, accumTime, timeBuf);
            cout << timeBuf;
        }

        cout << " " << accumPrice;

        if (j == train.stationNum - 1) {
            cout << " x" << endl;
        } else {
            cout << " " << train.dailySeats[dateOffset][j] << endl;
        }

        if (j < train.stationNum - 1) {
            accumPrice += train.prices[j];
            accumTime += train.travelTimes[j];
        }
        if (j > 0 && j < train.stationNum - 1) {
            accumTime += train.stopoverTimes[j - 1];
        }
    }
}

void deleteTrain() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findTrain(param_i);
    if (idx == -1 || trains[idx].isReleased) {
        cout << -1 << endl;
        return;
    }

    for (int j = idx; j < trainCount - 1; j++) {
        trains[j] = trains[j + 1];
    }
    trainCount--;
    cout << 0 << endl;
}

void queryTicket() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    static struct TicketResult {
        char trainID[25];
        char from[15];
        char to[15];
        char leaveTime[20];
        char arriveTime[20];
        int price;
        int seat;
        int duration;
    } results[5000];

    int resultCount = 0;

    for (int i = 0; i < trainCount; i++) {
        if (!trains[i].isReleased) continue;

        int fromIdx = findStationInTrain(trains[i], param_f);
        int toIdx = findStationInTrain(trains[i], param_t_str);

        if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) continue;

        int dateOffset = dateToDays(param_d) - dateToDays(trains[i].saleDateStart);
        if (dateOffset < 0 || dateOffset > 99) continue;

        int minSeat = trains[i].seatNum;
        for (int j = fromIdx; j < toIdx; j++) {
            if (trains[i].dailySeats[dateOffset][j] < minSeat) {
                minSeat = trains[i].dailySeats[dateOffset][j];
            }
        }

        int price = 0;
        for (int j = fromIdx; j < toIdx; j++) {
            price += trains[i].prices[j];
        }

        int duration = 0;
        for (int j = fromIdx; j < toIdx; j++) {
            duration += trains[i].travelTimes[j];
        }
        for (int j = fromIdx + 1; j < toIdx; j++) {
            duration += trains[i].stopoverTimes[j - 1];
        }

        strcpy(results[resultCount].trainID, trains[i].trainID);
        strcpy(results[resultCount].from, param_f);
        strcpy(results[resultCount].to, param_t_str);

        char timeBuf[20];
        int timeFromStart = 0;
        for (int j = 0; j < fromIdx; j++) {
            timeFromStart += trains[i].travelTimes[j];
            if (j > 0) timeFromStart += trains[i].stopoverTimes[j - 1];
        }

        addTimeToDate(param_d, trains[i].startTime, timeFromStart, timeBuf);
        strcpy(results[resultCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart + duration;
        addTimeToDate(param_d, trains[i].startTime, timeToStart, timeBuf);
        strcpy(results[resultCount].arriveTime, timeBuf);

        results[resultCount].price = price;
        results[resultCount].seat = minSeat;
        results[resultCount].duration = duration;
        resultCount++;
    }

    for (int i = 0; i < resultCount - 1; i++) {
        for (int j = i + 1; j < resultCount; j++) {
            bool swap = false;
            if (strcmp(param_q, "time") == 0) {
                if (results[j].duration < results[i].duration ||
                    (results[j].duration == results[i].duration && strcmp(results[j].trainID, results[i].trainID) < 0)) {
                    swap = true;
                }
            } else {
                if (results[j].price < results[i].price ||
                    (results[j].price == results[i].price && strcmp(results[j].trainID, results[i].trainID) < 0)) {
                    swap = true;
                }
            }
            if (swap) {
                TicketResult temp = results[i];
                results[i] = results[j];
                results[j] = temp;
            }
        }
    }

    cout << resultCount << endl;
    for (int i = 0; i < resultCount; i++) {
        cout << results[i].trainID << " " << results[i].from << " " << results[i].leaveTime
             << " -> " << results[i].to << " " << results[i].arriveTime << " "
             << results[i].price << " " << results[i].seat << endl;
    }
}

void queryTransfer() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);
    cout << 0 << endl;
}

void buyTicket() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int uIdx = findUser(param_u);
    if (uIdx == -1 || !users[uIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    int trainIdx = findTrain(param_i);
    if (trainIdx == -1 || !trains[trainIdx].isReleased) {
        cout << -1 << endl;
        return;
    }

    int fromIdx = findStationInTrain(trains[trainIdx], param_f);
    int toIdx = findStationInTrain(trains[trainIdx], param_t_str);
    if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) {
        cout << -1 << endl;
        return;
    }

    int num = param_n_int;
    if (num <= 0 || num > trains[trainIdx].seatNum) {
        cout << -1 << endl;
        return;
    }

    int dateOffset = dateToDays(param_d) - dateToDays(trains[trainIdx].saleDateStart);
    if (dateOffset < 0 || dateOffset > 99) {
        cout << -1 << endl;
        return;
    }

    int minSeat = trains[trainIdx].seatNum;
    for (int j = fromIdx; j < toIdx; j++) {
        if (trains[trainIdx].dailySeats[dateOffset][j] < minSeat) {
            minSeat = trains[trainIdx].dailySeats[dateOffset][j];
        }
    }

    int price = 0;
    for (int j = fromIdx; j < toIdx; j++) {
        price += trains[trainIdx].prices[j];
    }

    if (minSeat >= num) {
        for (int j = fromIdx; j < toIdx; j++) {
            trains[trainIdx].dailySeats[dateOffset][j] -= num;
        }

        strcpy(orders[orderCount].username, param_u);
        strcpy(orders[orderCount].trainID, param_i);
        strcpy(orders[orderCount].date, param_d);
        strcpy(orders[orderCount].startStation, param_f);
        strcpy(orders[orderCount].endStation, param_t_str);
        strcpy(orders[orderCount].status, "success");
        orders[orderCount].price = price;
        orders[orderCount].num = num;
        orders[orderCount].timestamp = ++globalTimestamp;

        char timeBuf[20];
        int timeFromStart = 0;
        for (int j = 0; j < fromIdx; j++) {
            timeFromStart += trains[trainIdx].travelTimes[j];
            if (j > 0) timeFromStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(param_d, trains[trainIdx].startTime, timeFromStart, timeBuf);
        strcpy(orders[orderCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart;
        for (int j = fromIdx; j < toIdx; j++) {
            timeToStart += trains[trainIdx].travelTimes[j];
            if (j > fromIdx) timeToStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(param_d, trains[trainIdx].startTime, timeToStart, timeBuf);
        strcpy(orders[orderCount].arriveTime, timeBuf);

        users[uIdx].orderIds[users[uIdx].orderCount++] = orderCount;
        orderCount++;

        cout << price * num << endl;
    } else if (strcmp(param_q, "true") == 0) {
        strcpy(orders[orderCount].username, param_u);
        strcpy(orders[orderCount].trainID, param_i);
        strcpy(orders[orderCount].date, param_d);
        strcpy(orders[orderCount].startStation, param_f);
        strcpy(orders[orderCount].endStation, param_t_str);
        strcpy(orders[orderCount].status, "pending");
        orders[orderCount].price = price;
        orders[orderCount].num = num;
        orders[orderCount].timestamp = ++globalTimestamp;

        char timeBuf[20];
        int timeFromStart = 0;
        for (int j = 0; j < fromIdx; j++) {
            timeFromStart += trains[trainIdx].travelTimes[j];
            if (j > 0) timeFromStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(param_d, trains[trainIdx].startTime, timeFromStart, timeBuf);
        strcpy(orders[orderCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart;
        for (int j = fromIdx; j < toIdx; j++) {
            timeToStart += trains[trainIdx].travelTimes[j];
            if (j > fromIdx) timeToStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(param_d, trains[trainIdx].startTime, timeToStart, timeBuf);
        strcpy(orders[orderCount].arriveTime, timeBuf);

        users[uIdx].orderIds[users[uIdx].orderCount++] = orderCount;
        orderCount++;

        cout << "queue" << endl;
    } else {
        cout << -1 << endl;
    }
}

void queryOrder() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findUser(param_u);
    if (idx == -1 || !users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    cout << users[idx].orderCount << endl;
    for (int i = users[idx].orderCount - 1; i >= 0; i--) {
        int orderId = users[idx].orderIds[i];
        Order& order = orders[orderId];
        cout << "[" << order.status << "] " << order.trainID << " "
             << order.startStation << " " << order.leaveTime << " -> "
             << order.endStation << " " << order.arriveTime << " "
             << order.price << " " << order.num << endl;
    }
}

void refundTicket() {
    string cmd;
    getline(cin, cmd);
    parseCommand(cmd);

    int idx = findUser(param_u);
    if (idx == -1 || !users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    int n = param_n_int2;
    if (n < 1 || n > users[idx].orderCount) {
        cout << -1 << endl;
        return;
    }

    int orderId = users[idx].orderIds[users[idx].orderCount - n];
    Order& order = orders[orderId];

    if (strcmp(order.status, "refunded") == 0) {
        cout << -1 << endl;
        return;
    }

    if (strcmp(order.status, "success") == 0) {
        int trainIdx = findTrain(order.trainID);
        int fromIdx = findStationInTrain(trains[trainIdx], order.startStation);
        int toIdx = findStationInTrain(trains[trainIdx], order.endStation);
        int dateOffset = dateToDays(order.date) - dateToDays(trains[trainIdx].saleDateStart);

        for (int j = fromIdx; j < toIdx; j++) {
            trains[trainIdx].dailySeats[dateOffset][j] += order.num;
        }
    }

    strcpy(order.status, "refunded");
    cout << 0 << endl;
}

void clean() {
    userCount = 0;
    trainCount = 0;
    orderCount = 0;
    globalTimestamp = 0;
    cout << 0 << endl;
}

void exitProgram() {
    for (int i = 0; i < userCount; i++) {
        users[i].isOnline = false;
    }
    cout << "bye" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string command;
    while (cin >> command) {
        if (command == "add_user") {
            addUser();
        } else if (command == "login") {
            login();
        } else if (command == "logout") {
            logout();
        } else if (command == "query_profile") {
            queryProfile();
        } else if (command == "modify_profile") {
            modifyProfile();
        } else if (command == "add_train") {
            addTrain();
        } else if (command == "release_train") {
            releaseTrain();
        } else if (command == "query_train") {
            queryTrain();
        } else if (command == "delete_train") {
            deleteTrain();
        } else if (command == "query_ticket") {
            queryTicket();
        } else if (command == "query_transfer") {
            queryTransfer();
        } else if (command == "buy_ticket") {
            buyTicket();
        } else if (command == "query_order") {
            queryOrder();
        } else if (command == "refund_ticket") {
            refundTicket();
        } else if (command == "clean") {
            clean();
        } else if (command == "exit") {
            exitProgram();
            break;
        }
    }

    return 0;
}
