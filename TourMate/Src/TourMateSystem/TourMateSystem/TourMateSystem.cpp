/* TourMate Cab Service - Console App
   Save this as main.cpp and compile with -std=c++17
   (Works in Code::Blocks, Dev-C++, or g++)
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <chrono>
#include <cstdio>
#include <limits>
#include <cctype>
#include <cstdlib>

using namespace std;

struct Vehicle {
    string id, model, type, status;
};

struct Sale {
    string id, vehicleId, date;
    double amount;
};

//  Utilities 
string nowDate() {
    auto t = chrono::system_clock::now();
    time_t tt = chrono::system_clock::to_time_t(t);
    tm local_tm;
#if defined(_MSC_VER)
    localtime_s(&local_tm, &tt);
#else
    localtime_r(&tt, &local_tm);
#endif
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d", &local_tm);
    return string(buf);
}

string nowDateTime() {
    auto t = chrono::system_clock::now();
    time_t tt = chrono::system_clock::to_time_t(t);
    tm local_tm;
#if defined(_MSC_VER)
    localtime_s(&local_tm, &tt);
#else
    localtime_r(&tt, &local_tm);
#endif
    char buf[30];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &local_tm);
    return string(buf);
}

void pauseConsole() {
    cout << "\nPress Enter to continue...";
    string _tmp;
    getline(cin, _tmp);
}

// Trim helpers
static inline void ltrim(string& s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
}
static inline void rtrim(string& s) {
    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
}
static inline void trim(string& s) { ltrim(s); rtrim(s); }

// -------------------------------------------------------------- File Helpers ---------------------------------------------------------------------------
vector<string> splitLine(const string& line, char delim = '|') {
    vector<string> parts;
    string cur;
    stringstream ss(line);
    while (getline(ss, cur, delim)) {
        trim(cur);
        parts.push_back(cur);
    }
    return parts;
}

vector<Vehicle> loadVehicles(const string& fname = "vehicles.txt") {
    vector<Vehicle> list;
    ifstream file(fname);
    if (!file) return list;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto p = splitLine(line, '|');
        if (p.size() >= 4) {
            Vehicle v{ p[0], p[1], p[2], p[3] };
            list.push_back(v);
        }
    }
    file.close();
    return list;
}

bool saveVehicles(const vector<Vehicle>& list, const string& fname = "vehicles.txt") {
    ofstream file(fname);
    if (!file) return false;
    for (const auto& v : list) {
        file << v.id << '|' << v.model << '|' << v.type << '|' << v.status << '\n';
    }
    file.close();
    return true;
}

vector<Sale> loadSales(const string& fname = "sales.txt") {
    vector<Sale> list;
    ifstream file(fname);
    if (!file) return list;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto p = splitLine(line, '|');
        if (p.size() >= 4) {
            Sale s;
            s.id = p[0];
            s.vehicleId = p[1];
            s.amount = atof(p[2].c_str());
            s.date = p[3];
            list.push_back(s);
        }
    }
    file.close();
    return list;
}

bool saveSales(const vector<Sale>& list, const string& fname = "sales.txt") {
    ofstream file(fname);
    if (!file) return false;
    for (const auto& s : list) {
        file << s.id << '|' << s.vehicleId << '|' << s.amount << '|' << s.date << '\n';
    }
    file.close();
    return true;
}

// Ensure initial data files exist and create defaults if needed
void ensureDataFiles() {
    // users.txt - default admin account
    ifstream f1("users.txt");
    if (!f1) {
        ofstream out("users.txt");
        out << "admin|1234\n";
        out << "staff|abc\n";
        out.close();
    }
    else f1.close();

    // vehicles.txt - create if missing 
    ifstream f2("vehicles.txt");
    if (!f2) {
        ofstream out("vehicles.txt");
        out << "V101|Toyota Corolla|Car|Available\n";
        out << "V102|Nissan Urvan|Van|Booked\n";
        out.close();
    }
    else f2.close();

    // sales.txt - create if missing
    ifstream f3("sales.txt");
    if (!f3) {
        ofstream out("sales.txt");
        out.close();
    }
    else f3.close();
}

// ----------------------------------------------------------------------- Authentication ---------------------------------------------------------------------------------------------
bool authenticateUser(const string& user, const string& pass) {
    ifstream file("users.txt");
    if (!file) return false;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        auto p = splitLine(line, '|');
        if (p.size() >= 2) {
            if (p[0] == user && p[1] == pass) {
                return true;
            }
        }
    }
    return false;
}

bool login() {
    string user, pass;
    int attempts = 0;
    while (attempts < 3) {
        cout << "Username: ";
        getline(cin, user);
        cout << "Password: ";
        getline(cin, pass);
        if (authenticateUser(user, pass)) {
            cout << "\nWelcome to TourMate, " << user << "! Logged in at " << nowDateTime() << "\n";
            return true;
        }
        else {
            cout << "Invalid username/password. (" << (2 - attempts) << " attempts left)\n\n";
        }
        attempts++;
    }
    return false;
}

// --------------------------------------------------------------------------- Company Information ---------------------------------------------------------------------------------
void companyDetails() {
    cout << "\n<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< TourMate CAB SERVICE >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
    cout << "Address : 425 Flower Rd, Colombo 7\n";
    cout << "Phone   : +94 77 425 4567\n";
    cout << "Email   : tourmate@gmail.com\n";
    cout << "Mission : To provide safe, reliable, and efficient transportation for every customer \n";
    cout << "-----------------------------------------\n";
    pauseConsole();
}

// ------------------------------------------------------------------------- Vehicle Management ---------------------------------------------------------------------------------------
void viewVehicles() {
    auto list = loadVehicles();
    if (list.empty()) {
        cout << "No vehicles found.\n";
        pauseConsole();
        return;
    }
    cout << "\n----------------------------------------------------------- Vehicle List -------------------------------------------------------------------------------------------\n";
    cout << left << setw(8) << "ID" << setw(20) << "Model" << setw(12) << "Type" << setw(12) << "Status" << '\n';
    cout << string(52, '-') << '\n';
    for (const auto& v : list) {
        cout << left << setw(8) << v.id << setw(20) << v.model << setw(12) << v.type << setw(12) << v.status << '\n';
    }
    pauseConsole();
}

void searchVehicle() {
    cout << "Enter Vehicle ID to search: ";
    string id; getline(cin, id); trim(id);
    if (id.empty()) {
        cout << "No ID entered.\n";
        pauseConsole();
        return;
    }
    auto list = loadVehicles();
    bool found = false;
    for (const auto& v : list) {
        if (v.id == id) {
            cout << "\nVehicle Found:\n";
            cout << "ID: " << v.id << "\nModel: " << v.model << "\nType: " << v.type << "\nStatus: " << v.status << '\n';
            found = true;
            break;
        }
    }
    if (!found) cout << "Vehicle with ID '" << id << "' not found.\n";
    pauseConsole();
}

void addVehicle() {
    Vehicle v;
    cout << "Enter new Vehicle ID: ";
    getline(cin, v.id); trim(v.id);
    if (v.id.empty()) {
        cout << "Vehicle ID cannot be empty.\n";
        pauseConsole();
        return;
    }
    auto list = loadVehicles();
    for (const auto& ex : list) if (ex.id == v.id) {
        cout << "ID already exists. Please use update if you want to change it again.\n";
        pauseConsole();
        return;
    }
    cout << "Enter Model (e.g. Toyota Corolla): ";
    getline(cin, v.model); trim(v.model);
    cout << "Enter Type (Car/Van/Taxi/etc): ";
    getline(cin, v.type); trim(v.type);
    cout << "Enter Status (Available/Booked): ";
    getline(cin, v.status); trim(v.status);
    if (v.model.empty() || v.type.empty() || v.status.empty()) {
        cout << "All fields are required.\n";
        pauseConsole();
        return;
    }
    list.push_back(v);
    if (saveVehicles(list)) cout << "Vehicle added successfully to the system.\n";
    else cout << "Failed to save vehicle try again.\n";
    pauseConsole();
}

void updateVehicle() {
    cout << "Enter Vehicle ID to update: ";
    string id; getline(cin, id); trim(id);
    if (id.empty()) {
        cout << "No ID entered.\n";
        pauseConsole();
        return;
    }
    auto list = loadVehicles();
    bool found = false;
    for (auto& v : list) {
        if (v.id == id) {
            cout << "Current Model: " << v.model << "\nEnter new Model (or press Enter to keep): ";
            string s; getline(cin, s); if (!s.empty()) { v.model = s; trim(v.model); }
            cout << "Current Type: " << v.type << "\nEnter new Type (or press Enter to keep): ";
            getline(cin, s); if (!s.empty()) { v.type = s; trim(v.type); }
            cout << "Current Status: " << v.status << "\nEnter new Status (or press Enter to keep): ";
            getline(cin, s); if (!s.empty()) { v.status = s; trim(v.status); }
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Vehicle not found.\n";
        pauseConsole();
        return;
    }
    if (saveVehicles(list)) cout << "Vehicle updated successfully.\n";
    else cout << "Failed to save update.\n";
    pauseConsole();
}

void deleteVehicle() {
    cout << "Enter Vehicle ID to delete: ";
    string id; getline(cin, id); trim(id);
    if (id.empty()) {
        cout << "No ID entered.\n";
        pauseConsole();
        return;
    }
    auto list = loadVehicles();
    auto it = remove_if(list.begin(), list.end(), [&](const Vehicle& v) { return v.id == id; });
    if (it == list.end()) {
        cout << "Vehicle not found.\n";
        pauseConsole();
        return;
    }
    list.erase(it, list.end());
    if (saveVehicles(list)) cout << "Vehicle deleted successfully.\n";
    else cout << "Failed to save changes.\n";
    pauseConsole();
}

// ---------------------------------------------------------------------------Sales Management -------------------------------------------------------------------------------------
string nextSaleId(const vector<Sale>& slist) {
    int maxId = 0;
    for (const auto& s : slist) {
        if (s.id.size() > 1 && (s.id[0] == 'S' || s.id[0] == 's')) {
            string num = s.id.substr(1);
            int n = atoi(num.c_str());
            if (n > maxId) maxId = n;
        }
    }
    int next = maxId + 1;
    stringstream ss; ss << 'S' << setw(3) << setfill('0') << next;
    return ss.str();
}

void viewSales() {
    auto list = loadSales();
    if (list.empty()) {
        cout << "Oops...No sales records found.\n";
        pauseConsole();
        return;
    }
    cout << "\n--------------------------------------------------------------------- Sales List ----------------------------------------------------------------------------\n";
    cout << left << setw(8) << "SaleID" << setw(10) << "VehID" << setw(12) << "Amount" << setw(14) << "Date" << '\n';
    cout << string(44, '-') << '\n';
    for (const auto& s : list) {
        cout << left << setw(8) << s.id << setw(10) << s.vehicleId << setw(12) << fixed << setprecision(2) << s.amount << setw(14) << s.date << '\n';
    }
    pauseConsole();
}

void addSale() {
    string vehId;
    cout << "Enter Vehicle ID for sale: ";
    getline(cin, vehId); trim(vehId);
    if (vehId.empty()) {
        cout << "No vehicle ID entered.\n";
        pauseConsole();
        return;
    }
    auto vehicles = loadVehicles();
    bool exists = false;
    for (const auto& v : vehicles) if (v.id == vehId) { exists = true; break; }
    if (!exists) {
        cout << "Vehicle not found. Cannot record sale.\n";
        pauseConsole();
        return;
    }
    cout << "Enter sale amount: ";
    string amtStr; getline(cin, amtStr);
    double amount = atof(amtStr.c_str());
    if (amount <= 0) {
        cout << "Invalid amount.Enter valid amount\n";
        pauseConsole();
        return;
    }
    auto slist = loadSales();
    Sale s;
    s.id = nextSaleId(slist);
    s.vehicleId = vehId;
    s.amount = amount;
    s.date = nowDate();
    slist.push_back(s);
    if (saveSales(slist)) cout << "Sale recorded successfully added with SaleID: " << s.id << '\n';
    else cout << "Failed to save sale. try again\n";
    pauseConsole();
}

// ------------------------------------------------------------------------- Backup ---------------------------------------------------------------------------------------------------
void backupFiles() {
    string timestamp = nowDate();
    vector<pair<string, string>> files = { {"users.txt", "backup_users_" + timestamp + ".txt"},
                                        {"vehicles.txt", "backup_vehicles_" + timestamp + ".txt"},
                                        {"sales.txt", "backup_sales_" + timestamp + ".txt"} };
    for (auto& p : files) {
        ifstream in(p.first, ios::binary);
        ofstream out(p.second, ios::binary);
        if (in && out) {
            out << in.rdbuf();
            cout << "Backed up " << p.first << " -> " << p.second << '\n';
        }
        else {
            cout << "Failed to backup " << p.first << '\n';
        }
    }
    pauseConsole();
}

// ------------------------------------------------------------------------------------------ Main Menu -----------------------------------------------------------------------------
void mainMenu() {
    while (true) {
        cout << "\n<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< TourMATE CAB SERVICE >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
        cout << "1. Company Details\n";
        cout << "2. View Vehicles\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Add Vehicle\n";
        cout << "5. Update Vehicle\n";
        cout << "6. Delete Vehicle\n";
        cout << "7. View Sales\n";
        cout << "8. Add Sale\n";
        cout << "9. Backup Data\n";
        cout << "10. Logout\n";
        cout << "11. Exit\n";
        cout << "Enter choice (1-11): ";
        string choiceStr; getline(cin, choiceStr);
        int choice = atoi(choiceStr.c_str());
        switch (choice) {
        case 1: companyDetails(); break;
        case 2: viewVehicles(); break;
        case 3: searchVehicle(); break;
        case 4: addVehicle(); break;
        case 5: updateVehicle(); break;
        case 6: deleteVehicle(); break;
        case 7: viewSales(); break;
        case 8: addSale(); break;
        case 9: backupFiles(); break;
        case 10: cout << "Logging out...\n"; return; // return to login
        case 11: cout << "Exiting program. Goodbye!\n"; exit(0);
        default: cout << "Invalid choice. Please enter 1-11.\n"; break;
        }
    }
}

// ----------------- Program Entry -----------------
int main_program() {
    ensureDataFiles();
    while (true) {
        cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Welcome to TourMate Cab Service Management System >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
        cout << "Please login to continue.\n\n";
        if (login()) {
            mainMenu();
            cout << "You have been logged out.\n\n";
        }
        else {
            cout << "Failed to login after multiple attempts. Program will now exit.\n";
            return 0;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return main_program();
}
