#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Donor {
    int id;
    string name;
    int age;
    string gender;
    string phone;
    string address;
    string bloodGroup;
};

struct BloodStock {
    string bloodGroup;
    int units;
};

struct Request {
    int id;
    string patientName;
    int age;
    string gender;
    string disease;
    string bloodGroup;
    int unitsRequired;
    string status;
};

struct Issue {
    int id;
    string patientName;
    string bloodGroup;
    int unitsIssued;
};

class BloodBankSystem {
private:
    vector<Donor> donors;
    vector<BloodStock> stock;
    vector<Request> requests;
    vector<Issue> issues;

    int donorIdCounter = 1;
    int requestIdCounter = 1;
    int issueIdCounter = 1;

    const string donorFile = "donors.txt";
    const string stockFile = "stock.txt";
    const string requestFile = "requests.txt";
    const string issueFile = "issues.txt";

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int findBloodGroup(const string &bg) {
        for (int i = 0; i < (int)stock.size(); i++) {
            if (stock[i].bloodGroup == bg) {
                return i;
            }
        }
        return -1;
    }

    void saveDonors() {
        ofstream fout(donorFile);
        for (auto &d : donors) {
            fout << d.id << "|"
                 << d.name << "|"
                 << d.age << "|"
                 << d.gender << "|"
                 << d.phone << "|"
                 << d.address << "|"
                 << d.bloodGroup << "\n";
        }
        fout.close();
    }

    void loadDonors() {
        ifstream fin(donorFile);
        if (!fin) return;

        donors.clear();
        Donor d;
        string line;
        while (getline(fin, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            size_t p5 = line.find('|', p4 + 1);
            size_t p6 = line.find('|', p5 + 1);

            if (p1 == string::npos || p2 == string::npos || p3 == string::npos ||
                p4 == string::npos || p5 == string::npos || p6 == string::npos)
                continue;

            d.id = stoi(line.substr(0, p1));
            d.name = line.substr(p1 + 1, p2 - p1 - 1);
            d.age = stoi(line.substr(p2 + 1, p3 - p2 - 1));
            d.gender = line.substr(p3 + 1, p4 - p3 - 1);
            d.phone = line.substr(p4 + 1, p5 - p4 - 1);
            d.address = line.substr(p5 + 1, p6 - p5 - 1);
            d.bloodGroup = line.substr(p6 + 1);

            donors.push_back(d);
            donorIdCounter = max(donorIdCounter, d.id + 1);
        }
        fin.close();
    }

    void saveStock() {
        ofstream fout(stockFile);
        for (auto &s : stock) {
            fout << s.bloodGroup << "|" << s.units << "\n";
        }
        fout.close();
    }

    void loadStock() {
        ifstream fin(stockFile);
        if (!fin) return;

        stock.clear();
        BloodStock s;
        string line;
        while (getline(fin, line)) {
            size_t p = line.find('|');
            if (p == string::npos) continue;

            s.bloodGroup = line.substr(0, p);
            s.units = stoi(line.substr(p + 1));
            stock.push_back(s);
        }
        fin.close();
    }

    void saveRequests() {
        ofstream fout(requestFile);
        for (auto &r : requests) {
            fout << r.id << "|"
                 << r.patientName << "|"
                 << r.age << "|"
                 << r.gender << "|"
                 << r.disease << "|"
                 << r.bloodGroup << "|"
                 << r.unitsRequired << "|"
                 << r.status << "\n";
        }
        fout.close();
    }

    void loadRequests() {
        ifstream fin(requestFile);
        if (!fin) return;

        requests.clear();
        Request r;
        string line;
        while (getline(fin, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            size_t p5 = line.find('|', p4 + 1);
            size_t p6 = line.find('|', p5 + 1);
            size_t p7 = line.find('|', p6 + 1);

            if (p1 == string::npos || p2 == string::npos || p3 == string::npos ||
                p4 == string::npos || p5 == string::npos || p6 == string::npos ||
                p7 == string::npos)
                continue;

            r.id = stoi(line.substr(0, p1));
            r.patientName = line.substr(p1 + 1, p2 - p1 - 1);
            r.age = stoi(line.substr(p2 + 1, p3 - p2 - 1));
            r.gender = line.substr(p3 + 1, p4 - p3 - 1);
            r.disease = line.substr(p4 + 1, p5 - p4 - 1);
            r.bloodGroup = line.substr(p5 + 1, p6 - p5 - 1);
            r.unitsRequired = stoi(line.substr(p6 + 1, p7 - p6 - 1));
            r.status = line.substr(p7 + 1);

            requests.push_back(r);
            requestIdCounter = max(requestIdCounter, r.id + 1);
        }
        fin.close();
    }

    void saveIssues() {
        ofstream fout(issueFile);
        for (auto &i : issues) {
            fout << i.id << "|"
                 << i.patientName << "|"
                 << i.bloodGroup << "|"
                 << i.unitsIssued << "\n";
        }
        fout.close();
    }

    void loadIssues() {
        ifstream fin(issueFile);
        if (!fin) return;

        issues.clear();
        Issue i;
        string line;
        while (getline(fin, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos || p2 == string::npos || p3 == string::npos)
                continue;

            i.id = stoi(line.substr(0, p1));
            i.patientName = line.substr(p1 + 1, p2 - p1 - 1);
            i.bloodGroup = line.substr(p2 + 1, p3 - p2 - 1);
            i.unitsIssued = stoi(line.substr(p3 + 1));

            issues.push_back(i);
            issueIdCounter = max(issueIdCounter, i.id + 1);
        }
        fin.close();
    }

public:
    BloodBankSystem() {
        loadDonors();
        loadStock();
        loadRequests();
        loadIssues();
    }

    void addDonor() {
        Donor d;
        d.id = donorIdCounter++;

        cout << "\nEnter donor name: ";
        clearInput();
        getline(cin, d.name);

        cout << "Enter age: ";
        cin >> d.age;

        cout << "Enter gender: ";
        clearInput();
        getline(cin, d.gender);

        cout << "Enter phone: ";
        getline(cin, d.phone);

        cout << "Enter address: ";
        getline(cin, d.address);

        cout << "Enter blood group: ";
        getline(cin, d.bloodGroup);

        donors.push_back(d);
        saveDonors();

        cout << "\nDonor added successfully.\n";
    }

    void viewDonors() {
        if (donors.empty()) {
            cout << "\nNo donors found.\n";
            return;
        }

        cout << "\n================ Donor List ================\n";
        for (auto &d : donors) {
            cout << "ID          : " << d.id << "\n";
            cout << "Name        : " << d.name << "\n";
            cout << "Age         : " << d.age << "\n";
            cout << "Gender      : " << d.gender << "\n";
            cout << "Phone       : " << d.phone << "\n";
            cout << "Address     : " << d.address << "\n";
            cout << "Blood Group : " << d.bloodGroup << "\n";
            cout << "--------------------------------------------\n";
        }
    }

    void addBloodStock() {
        string bg;
        int units;

        cout << "\nEnter blood group: ";
        clearInput();
        getline(cin, bg);

        cout << "Enter units to add: ";
        cin >> units;

        int index = findBloodGroup(bg);

        if (index == -1) {
            BloodStock b;
            b.bloodGroup = bg;
            b.units = units;
            stock.push_back(b);
        } else {
            stock[index].units += units;
        }

        saveStock();
        cout << "\nBlood stock updated successfully.\n";
    }

    void viewBloodStock() {
        if (stock.empty()) {
            cout << "\nNo blood stock available.\n";
            return;
        }

        cout << "\n=========== Blood Stock ===========\n";
        cout << left << setw(15) << "Blood Group" << setw(10) << "Units" << "\n";
        cout << "-----------------------------------\n";
        for (auto &s : stock) {
            cout << left << setw(15) << s.bloodGroup << setw(10) << s.units << "\n";
        }
    }

    void requestBlood() {
        Request r;
        r.id = requestIdCounter++;

        cout << "\nEnter patient name: ";
        clearInput();
        getline(cin, r.patientName);

        cout << "Enter age: ";
        cin >> r.age;

        cout << "Enter gender: ";
        clearInput();
        getline(cin, r.gender);

        cout << "Enter disease/problem: ";
        getline(cin, r.disease);

        cout << "Enter required blood group: ";
        getline(cin, r.bloodGroup);

        cout << "Enter units required: ";
        cin >> r.unitsRequired;

        int index = findBloodGroup(r.bloodGroup);

        if (index != -1 && stock[index].units >= r.unitsRequired) {
            r.status = "Approved";
        } else {
            r.status = "Pending";
        }

        requests.push_back(r);
        saveRequests();

        cout << "\nBlood request submitted successfully.\n";
        cout << "Status: " << r.status << "\n";
    }

    void viewRequests() {
        if (requests.empty()) {
            cout << "\nNo blood requests found.\n";
            return;
        }

        cout << "\n================ Blood Requests ================\n";
        for (auto &r : requests) {
            cout << "Request ID   : " << r.id << "\n";
            cout << "Patient Name : " << r.patientName << "\n";
            cout << "Age          : " << r.age << "\n";
            cout << "Gender       : " << r.gender << "\n";
            cout << "Disease      : " << r.disease << "\n";
            cout << "Blood Group  : " << r.bloodGroup << "\n";
            cout << "Units Needed : " << r.unitsRequired << "\n";
            cout << "Status       : " << r.status << "\n";
            cout << "-----------------------------------------------\n";
        }
    }

    void issueBlood() {
        string patientName, bg;
        int units;

        cout << "\nEnter patient name: ";
        clearInput();
        getline(cin, patientName);

        cout << "Enter blood group to issue: ";
        getline(cin, bg);

        cout << "Enter units to issue: ";
        cin >> units;

        int index = findBloodGroup(bg);

        if (index == -1) {
            cout << "\nBlood group not found in stock.\n";
            return;
        }

        if (stock[index].units < units) {
            cout << "\nNot enough blood units available.\n";
            return;
        }

        stock[index].units -= units;
        saveStock();

        Issue i;
        i.id = issueIdCounter++;
        i.patientName = patientName;
        i.bloodGroup = bg;
        i.unitsIssued = units;
        issues.push_back(i);
        saveIssues();

        for (auto &r : requests) {
            if (r.patientName == patientName && r.bloodGroup == bg &&
                r.unitsRequired == units && r.status != "Completed") {
                r.status = "Completed";
                break;
            }
        }
        saveRequests();

        cout << "\nBlood issued successfully.\n";
    }

    void viewIssues() {
        if (issues.empty()) {
            cout << "\nNo blood issue records found.\n";
            return;
        }

        cout << "\n============= Blood Issue Records =============\n";
        for (auto &i : issues) {
            cout << "Issue ID     : " << i.id << "\n";
            cout << "Patient Name : " << i.patientName << "\n";
            cout << "Blood Group  : " << i.bloodGroup << "\n";
            cout << "Units Issued : " << i.unitsIssued << "\n";
            cout << "-----------------------------------------------\n";
        }
    }

    void menu() {
        int choice;
        do {
            cout << "\n=================================================\n";
            cout << "      HOSPITAL BLOOD BANK MANAGEMENT SYSTEM\n";
            cout << "=================================================\n";
            cout << "1. Add Donor\n";
            cout << "2. View Donors\n";
            cout << "3. Add Blood Stock\n";
            cout << "4. View Blood Stock\n";
            cout << "5. Request Blood\n";
            cout << "6. View Blood Requests\n";
            cout << "7. Issue Blood\n";
            cout << "8. View Blood Issue Records\n";
            cout << "9. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addDonor();
                    break;
                case 2:
                    viewDonors();
                    break;
                case 3:
                    addBloodStock();
                    break;
                case 4:
                    viewBloodStock();
                    break;
                case 5:
                    requestBlood();
                    break;
                case 6:
                    viewRequests();
                    break;
                case 7:
                    issueBlood();
                    break;
                case 8:
                    viewIssues();
                    break;
                case 9:
                    cout << "\nProject closed successfully.\n";
                    break;
                default:
                    cout << "\nInvalid choice. Try again.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    BloodBankSystem system;
    system.menu();
    return 0;
}