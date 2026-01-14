#include <iostream>
#include <cstring>
#include <cstdio>
#include <string>

using namespace std;

const int MAX_USERS = 20000;
const int MAX_TRAINS = 20000;
const int MAX_STATIONS = 100;
const int MAX_ORDERS = 200000;
const int MAX_STANDBY = 200000;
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

void daysToDate(int days, char* date) {
    int month = 6, day = days;
    int daysInMonth[] = {0, 30, 31, 30, 31, 31, 30, 31, 30, 31, 31, 30};
    while (day > daysInMonth[month - 5]) {
        day -= daysInMonth[month - 5];
        month++;
    }
    sprintf(date, "%02d-%02d", month, day);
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

    int daysInMonth[] = {0, 30, 31, 30, 31, 31, 30, 31, 30, 31, 31, 30};
    while (day > daysInMonth[month - 5]) {
        day -= daysInMonth[month - 5];
        month++;
    }

    sprintf(result, "%02d-%02d %02d:%02d", month, day, hour, minute);
}

void addUser() {
    char c[25], u[25], p[35], n[20], m[35];
    int g = 10;
    strcpy(c, "");
    strcpy(u, "");
    strcpy(p, "");
    strcpy(n, "");
    strcpy(m, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    while ((pos = cmd.find(" -c ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(c, val.c_str(), 24);
        c[24] = '\0';
    }
    while ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }
    while ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(p, val.c_str(), 34);
        p[34] = '\0';
    }
    while ((pos = cmd.find(" -n ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(n, val.c_str(), 19);
        n[19] = '\0';
    }
    while ((pos = cmd.find(" -m ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(m, val.c_str(), 34);
        m[34] = '\0';
    }
    while ((pos = cmd.find(" -g ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        g = atoi(val.c_str());
    }

    if (userCount == 0) {
        g = 10;
        if (findUser(u) != -1) {
            cout << -1 << endl;
            return;
        }
        strcpy(users[userCount].username, u);
        strcpy(users[userCount].password, p);
        strcpy(users[userCount].name, n);
        strcpy(users[userCount].mailAddr, m);
        users[userCount].privilege = g;
        users[userCount].isOnline = false;
        users[userCount].orderCount = 0;
        userCount++;
        cout << 0 << endl;
        return;
    }

    if (strlen(c) == 0 || strlen(u) == 0 || strlen(p) == 0 || strlen(n) == 0 || strlen(m) == 0) {
        cout << -1 << endl;
        return;
    }

    int cIdx = findUser(c);
    if (cIdx == -1 || !users[cIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    if (findUser(u) != -1) {
        cout << -1 << endl;
        return;
    }

    if (g >= users[cIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    strcpy(users[userCount].username, u);
    strcpy(users[userCount].password, p);
    strcpy(users[userCount].name, n);
    strcpy(users[userCount].mailAddr, m);
    users[userCount].privilege = g;
    users[userCount].isOnline = false;
    users[userCount].orderCount = 0;
    userCount++;
    cout << 0 << endl;
}

void login() {
    char u[25], p[35];
    strcpy(u, "");
    strcpy(p, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    while ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }
    while ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(p, val.c_str(), 34);
        p[34] = '\0';
    }

    int idx = findUser(u);
    if (idx == -1 || strcmp(users[idx].password, p) != 0 || users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    users[idx].isOnline = true;
    cout << 0 << endl;
}

void logout() {
    char u[25];
    strcpy(u, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }

    int idx = findUser(u);
    if (idx == -1 || !users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    users[idx].isOnline = false;
    cout << 0 << endl;
}

void queryProfile() {
    char c[25], u[25];
    strcpy(c, "");
    strcpy(u, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    while ((pos = cmd.find(" -c ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(c, val.c_str(), 24);
        c[24] = '\0';
    }
    while ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }

    int cIdx = findUser(c);
    int uIdx = findUser(u);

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
    char c[25], u[25], p[35], n[20], m[35];
    int g = -1;
    strcpy(c, "");
    strcpy(u, "");
    strcpy(p, "");
    strcpy(n, "");
    strcpy(m, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    while ((pos = cmd.find(" -c ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(c, val.c_str(), 24);
        c[24] = '\0';
    }
    while ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }
    while ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(p, val.c_str(), 34);
        p[34] = '\0';
    }
    while ((pos = cmd.find(" -n ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(n, val.c_str(), 19);
        n[19] = '\0';
    }
    while ((pos = cmd.find(" -m ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(m, val.c_str(), 34);
        m[34] = '\0';
    }
    while ((pos = cmd.find(" -g ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        g = atoi(val.c_str());
    }

    int cIdx = findUser(c);
    int uIdx = findUser(u);

    if (cIdx == -1 || uIdx == -1 || !users[cIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    if (cIdx != uIdx && users[cIdx].privilege <= users[uIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    if (g != -1 && g >= users[cIdx].privilege) {
        cout << -1 << endl;
        return;
    }

    if (strlen(p) > 0) strcpy(users[uIdx].password, p);
    if (strlen(n) > 0) strcpy(users[uIdx].name, n);
    if (strlen(m) > 0) strcpy(users[uIdx].mailAddr, m);
    if (g != -1) users[uIdx].privilege = g;

    cout << users[uIdx].username << " " << users[uIdx].name << " "
         << users[uIdx].mailAddr << " " << users[uIdx].privilege << endl;
}

void addTrain() {
    char i[25], nStr[10], mStr[10], sStr[1000], pStr[1000];
    char x[10], tStr[1000], oStr[1000], dStr[50], y = 'G';

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -i ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(i, val.c_str(), 24);
        i[24] = '\0';
    }
    if ((pos = cmd.find(" -n ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(nStr, val.c_str(), 9);
        nStr[9] = '\0';
    }
    if ((pos = cmd.find(" -m ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(mStr, val.c_str(), 9);
        mStr[9] = '\0';
    }
    if ((pos = cmd.find(" -s ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(sStr, val.c_str(), 999);
        sStr[999] = '\0';
    }
    if ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(pStr, val.c_str(), 999);
        pStr[999] = '\0';
    }
    if ((pos = cmd.find(" -x ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(x, val.c_str(), 9);
        x[9] = '\0';
    }
    if ((pos = cmd.find(" -t ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(tStr, val.c_str(), 999);
        tStr[999] = '\0';
    }
    if ((pos = cmd.find(" -o ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(oStr, val.c_str(), 999);
        oStr[999] = '\0';
    }
    if ((pos = cmd.find(" -d ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(dStr, val.c_str(), 49);
        dStr[49] = '\0';
    }
    if ((pos = cmd.find(" -y ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        y = cmd[pos];
    }

    if (findTrain(i) != -1) {
        cout << -1 << endl;
        return;
    }

    int stationNum = atoi(nStr);
    int seatNum = atoi(mStr);

    strcpy(trains[trainCount].trainID, i);
    trains[trainCount].stationNum = stationNum;
    trains[trainCount].seatNum = seatNum;
    strcpy(trains[trainCount].startTime, x);
    trains[trainCount].type = y;
    trains[trainCount].isReleased = false;

    char* token = strtok(sStr, "|");
    for (int j = 0; j < stationNum && token != NULL; j++) {
        strcpy(trains[trainCount].stations[j].name, token);
        token = strtok(NULL, "|");
    }

    token = strtok(pStr, "|");
    for (int j = 0; j < stationNum - 1 && token != NULL; j++) {
        trains[trainCount].prices[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    token = strtok(tStr, "|");
    for (int j = 0; j < stationNum - 1 && token != NULL; j++) {
        trains[trainCount].travelTimes[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    token = strtok(oStr, "|");
    for (int j = 0; j < stationNum - 2 && token != NULL; j++) {
        trains[trainCount].stopoverTimes[j] = atoi(token);
        token = strtok(NULL, "|");
    }

    token = strtok(dStr, "|");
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
    char i[25];
    strcpy(i, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -i ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(i, val.c_str(), 24);
        i[24] = '\0';
    }

    int idx = findTrain(i);
    if (idx == -1 || trains[idx].isReleased) {
        cout << -1 << endl;
        return;
    }

    trains[idx].isReleased = true;
    cout << 0 << endl;
}

void queryTrain() {
    char i[25], d[10];
    strcpy(i, "");
    strcpy(d, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -i ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(i, val.c_str(), 24);
        i[24] = '\0';
    }
    if ((pos = cmd.find(" -d ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(d, val.c_str(), 9);
        d[9] = '\0';
    }

    int idx = findTrain(i);
    if (idx == -1) {
        cout << -1 << endl;
        return;
    }

    Train& train = trains[idx];
    int dateOffset = dateToDays(d) - dateToDays(train.saleDateStart);

    cout << train.trainID << " " << train.type << endl;

    int accumPrice = 0;
    char timeBuf[20];

    for (int j = 0; j < train.stationNum; j++) {
        cout << train.stations[j].name << " ";

        if (j == 0) {
            cout << "xx-xx xx:xx";
        } else {
            addTimeToDate(d, train.startTime, accumPrice, timeBuf);
            cout << timeBuf;
        }

        cout << " -> ";

        if (j == train.stationNum - 1) {
            cout << "xx-xx xx:xx";
        } else {
            addTimeToDate(d, train.startTime, accumPrice, timeBuf);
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
        }
    }
}

void deleteTrain() {
    char i[25];
    strcpy(i, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -i ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(i, val.c_str(), 24);
        i[24] = '\0';
    }

    int idx = findTrain(i);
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
    char s[15], t[15], d[10], p[10];
    strcpy(s, "");
    strcpy(t, "");
    strcpy(d, "");
    strcpy(p, "time");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -s ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(s, val.c_str(), 14);
        s[14] = '\0';
    }
    if ((pos = cmd.find(" -t ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(t, val.c_str(), 14);
        t[14] = '\0';
    }
    if ((pos = cmd.find(" -d ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(d, val.c_str(), 9);
        d[9] = '\0';
    }
    if ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(p, val.c_str(), 9);
        p[9] = '\0';
    }

    struct TicketResult {
        char trainID[25];
        char from[15];
        char to[15];
        char leaveTime[20];
        char arriveTime[20];
        int price;
        int seat;
        int duration;
    };

    TicketResult results[5000];
    int resultCount = 0;

    for (int i = 0; i < trainCount; i++) {
        if (!trains[i].isReleased) continue;

        int fromIdx = findStationInTrain(trains[i], s);
        int toIdx = findStationInTrain(trains[i], t);

        if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) continue;

        int dateOffset = dateToDays(d) - dateToDays(trains[i].saleDateStart);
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
        strcpy(results[resultCount].from, s);
        strcpy(results[resultCount].to, t);

        char timeBuf[20];
        int timeFromStart = 0;
        for (int j = 0; j < fromIdx; j++) {
            timeFromStart += trains[i].travelTimes[j];
            if (j > 0) timeFromStart += trains[i].stopoverTimes[j - 1];
        }

        addTimeToDate(d, trains[i].startTime, timeFromStart, timeBuf);
        strcpy(results[resultCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart + duration;
        addTimeToDate(d, trains[i].startTime, timeToStart, timeBuf);
        strcpy(results[resultCount].arriveTime, timeBuf);

        results[resultCount].price = price;
        results[resultCount].seat = minSeat;
        results[resultCount].duration = duration;
        resultCount++;
    }

    for (int i = 0; i < resultCount - 1; i++) {
        for (int j = i + 1; j < resultCount; j++) {
            bool swap = false;
            if (strcmp(p, "time") == 0) {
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
    char s[15], t[15], d[10], p[10];
    strcpy(s, "");
    strcpy(t, "");
    strcpy(d, "");
    strcpy(p, "time");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -s ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(s, val.c_str(), 14);
        s[14] = '\0';
    }
    if ((pos = cmd.find(" -t ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(t, val.c_str(), 14);
        t[14] = '\0';
    }
    if ((pos = cmd.find(" -d ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(d, val.c_str(), 9);
        d[9] = '\0';
    }
    if ((pos = cmd.find(" -p ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(p, val.c_str(), 9);
        p[9] = '\0';
    }

    cout << 0 << endl;
}

void buyTicket() {
    char u[25], i[25], d[10], f[15], t[15], nStr[10], q[10];
    strcpy(u, "");
    strcpy(i, "");
    strcpy(d, "");
    strcpy(f, "");
    strcpy(t, "");
    strcpy(nStr, "");
    strcpy(q, "false");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }
    if ((pos = cmd.find(" -i ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(i, val.c_str(), 24);
        i[24] = '\0';
    }
    if ((pos = cmd.find(" -d ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(d, val.c_str(), 9);
        d[9] = '\0';
    }
    if ((pos = cmd.find(" -n ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(nStr, val.c_str(), 9);
        nStr[9] = '\0';
    }
    if ((pos = cmd.find(" -f ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(f, val.c_str(), 14);
        f[14] = '\0';
    }
    if ((pos = cmd.find(" -t ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(t, val.c_str(), 14);
        t[14] = '\0';
    }
    if ((pos = cmd.find(" -q ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(q, val.c_str(), 9);
        q[9] = '\0';
    }

    int uIdx = findUser(u);
    if (uIdx == -1 || !users[uIdx].isOnline) {
        cout << -1 << endl;
        return;
    }

    int trainIdx = findTrain(i);
    if (trainIdx == -1 || !trains[trainIdx].isReleased) {
        cout << -1 << endl;
        return;
    }

    int fromIdx = findStationInTrain(trains[trainIdx], f);
    int toIdx = findStationInTrain(trains[trainIdx], t);
    if (fromIdx == -1 || toIdx == -1 || fromIdx >= toIdx) {
        cout << -1 << endl;
        return;
    }

    int num = atoi(nStr);
    if (num <= 0 || num > trains[trainIdx].seatNum) {
        cout << -1 << endl;
        return;
    }

    int dateOffset = dateToDays(d) - dateToDays(trains[trainIdx].saleDateStart);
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

        strcpy(orders[orderCount].username, u);
        strcpy(orders[orderCount].trainID, i);
        strcpy(orders[orderCount].date, d);
        strcpy(orders[orderCount].startStation, f);
        strcpy(orders[orderCount].endStation, t);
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
        addTimeToDate(d, trains[trainIdx].startTime, timeFromStart, timeBuf);
        strcpy(orders[orderCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart;
        for (int j = fromIdx; j < toIdx; j++) {
            timeToStart += trains[trainIdx].travelTimes[j];
            if (j > fromIdx) timeToStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(d, trains[trainIdx].startTime, timeToStart, timeBuf);
        strcpy(orders[orderCount].arriveTime, timeBuf);

        users[uIdx].orderIds[users[uIdx].orderCount++] = orderCount;
        orderCount++;

        cout << price * num << endl;
    } else if (strcmp(q, "true") == 0) {
        strcpy(orders[orderCount].username, u);
        strcpy(orders[orderCount].trainID, i);
        strcpy(orders[orderCount].date, d);
        strcpy(orders[orderCount].startStation, f);
        strcpy(orders[orderCount].endStation, t);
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
        addTimeToDate(d, trains[trainIdx].startTime, timeFromStart, timeBuf);
        strcpy(orders[orderCount].leaveTime, timeBuf);

        int timeToStart = timeFromStart;
        for (int j = fromIdx; j < toIdx; j++) {
            timeToStart += trains[trainIdx].travelTimes[j];
            if (j > fromIdx) timeToStart += trains[trainIdx].stopoverTimes[j - 1];
        }
        addTimeToDate(d, trains[trainIdx].startTime, timeToStart, timeBuf);
        strcpy(orders[orderCount].arriveTime, timeBuf);

        users[uIdx].orderIds[users[uIdx].orderCount++] = orderCount;
        orderCount++;

        cout << "queue" << endl;
    } else {
        cout << -1 << endl;
    }
}

void queryOrder() {
    char u[25];
    strcpy(u, "");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }

    int idx = findUser(u);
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
    char u[25], nStr[10];
    strcpy(u, "");
    strcpy(nStr, "1");

    string cmd;
    getline(cin, cmd);

    size_t pos = 0;
    if ((pos = cmd.find(" -u ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(u, val.c_str(), 24);
        u[24] = '\0';
    }
    if ((pos = cmd.find(" -n ")) != string::npos) {
        cmd.erase(pos, 4);
        size_t end = cmd.find(" -", pos);
        if (end == string::npos) end = cmd.length();
        string val = cmd.substr(pos, end - pos);
        strncpy(nStr, val.c_str(), 9);
        nStr[9] = '\0';
    }

    int idx = findUser(u);
    if (idx == -1 || !users[idx].isOnline) {
        cout << -1 << endl;
        return;
    }

    int n = atoi(nStr);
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
