#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>1
#include <limits>
using namespace std;

const int MAX_STUDENTS = 100;

struct Student {
    int rollNo = 0;
    string name;
    float marks = 0.0f;
    char grade = 'F';
};

Student students[MAX_STUDENTS];
int studentCount = 0;
int langChoice = 1;

string lang[2][30] = {
    {
        "=== Login ===",
        "Enter Username: ",
        "Enter Password: ",
        "Login successful! Welcome, ",
        "Invalid username or password. Access denied.",
        "--- Student Record System ---",
        "1. Add Student",
        "2. Display All Students",
        "3. Search Student by Roll No",
        "4. Search Student by Name",
        "5. Update Student",
        "6. Delete Student",
        "7. Calculate Average Marks",
        "8. Show Top Scorer",
        "9. Sort by Marks (Desc)",
        "10. Exit",
        "Enter your choice: ",
        "Press ENTER to continue...",
        "Student limit reached!",
        "Enter Roll Number: ",
        "Roll Number already exists!",
        "Enter Name: ",
        "Enter Marks (0-100): ",
        "Invalid input.",
        "Invalid marks.",
        "Student added successfully.",
        "No students to display.",
        "--- Student List ---",
        "Roll No",
        "Name"
    },
    {
        "=== लॉगिन ===",
        "उपयोगकर्ता नाम दर्ज करें: ",
        "पासवर्ड दर्ज करें: ",
        "लॉगिन सफल! स्वागत है, ",
        "अमान्य उपयोगकर्ता नाम या पासवर्ड। प्रवेश अस्वीकृत।",
        "--- छात्र रिकॉर्ड सिस्टम ---",
        "1. छात्र जोड़ें",
        "2. सभी छात्रों को दिखाएं",
        "3. रोल नंबर से खोजें",
        "4. नाम से खोजें",
        "5. छात्र अपडेट करें",
        "6. छात्र हटाएं",
        "7. औसत अंक निकालें",
        "8. टॉपर दिखाएं",
        "9. अंकों के अनुसार क्रमबद्ध करें (अवरोही)",
        "10. बाहर निकलें",
        "अपना चयन दर्ज करें: ",
        "जारी रखने के लिए ENTER दबाएँ...",
        "छात्र सीमा पूरी हो गई!",
        "रोल नंबर दर्ज करें: ",
        "रोल नंबर पहले से मौजूद है!",
        "नाम दर्ज करें: ",
        "अंक दर्ज करें (0-100): ",
        "अमान्य इनपुट।",
        "अमान्य अंक।",
        "छात्र सफलतापूर्वक जोड़ा गया।",
        "दिखाने के लिए कोई छात्र नहीं है।",
        "--- छात्र सूची ---",
        "रोल नंबर",
        "नाम"
    }
};

char assignGrade(float marks) {
    if (marks >= 90) return 'A';
    if (marks >= 75) return 'B';
    if (marks >= 60) return 'C';
    if (marks >= 40) return 'D';
    return 'F';
}

void pauseForEnter() {
    cout << "\n" << lang[langChoice-1][17];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearScreen() {
#if defined(_WIN32)
    system("cls");
#else
    system("clear");
#endif
}

void saveToFile() {
    ofstream out("students.txt", ios::out | ios::trunc);
    if (!out.is_open()) {
        cout << "ERROR! Could not open students.txt for writing.\n";
        return;
    }
    for (int i = 0; i < studentCount; ++i) {
        out << students[i].rollNo << '|'
            << students[i].name << '|'
            << students[i].marks << '|'
            << students[i].grade << '\n';
    }
    out.close();
}

bool parseStudentLine(const string& line, Student& s) {
    size_t p1 = line.find('|');
    if (p1 == string::npos) return false;
    size_t p2 = line.find('|', p1 + 1);
    if (p2 == string::npos) return false;
    size_t p3 = line.find('|', p2 + 1);
    if (p3 == string::npos) return false;
    try {
        s.rollNo = stoi(line.substr(0, p1));
        s.name   = line.substr(p1 + 1, p2 - p1 - 1);
        string m = line.substr(p2 + 1, p3 - p2 - 1);
        s.marks = stof(m);
        string g = line.substr(p3 + 1);
        s.grade = g.empty() ? assignGrade(s.marks) : g[0];
    } catch (...) {
        return false;
    }
    return true;
}

void loadFromFile() {
    ifstream in("students.txt");
    if (!in.is_open()) return;
    studentCount = 0;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Student s;
        if (parseStudentLine(line, s)) {
            if (studentCount < MAX_STUDENTS) {
                students[studentCount++] = s;
            }
        }
    }
    in.close();
}

bool login() {
    const string adminUsername = "admin";
    const string adminPassword = "1234";
    cout << lang[langChoice-1][0] << "\n";
    cout << lang[langChoice-1][1];
    string username; cin >> username;
    cout << lang[langChoice-1][2];
    string password; cin >> password;
    if (username == adminUsername && password == adminPassword) {
        cout << lang[langChoice-1][3] << username << ".\n";
        return true;
    }
    cout << lang[langChoice-1][4] << "\n";
    return false;
}

bool rollExists(int rollNo) {
    for (int i = 0; i < studentCount; ++i)
        if (students[i].rollNo == rollNo) return true;
    return false;
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << lang[langChoice-1][18] << "\n";
        return;
    }
    Student s;
    cout << lang[langChoice-1][19];
    if (!(cin >> s.rollNo)) {
        cout << lang[langChoice-1][23] << "\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    if (rollExists(s.rollNo)) {
        cout << lang[langChoice-1][20] << "\n";
        return;
    }
    cout << lang[langChoice-1][21];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, s.name);
    cout << lang[langChoice-1][22];
    if (!(cin >> s.marks) || s.marks < 0 || s.marks > 100) {
        cout << lang[langChoice-1][24] << "\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    s.grade = assignGrade(s.marks);
    students[studentCount++] = s;
    saveToFile();
    cout << lang[langChoice-1][25] << "\n";
}

void displayStudents() {
    if (studentCount == 0) {
        cout << lang[langChoice-1][26] << "\n";
        return;
    }
    cout << "\n" << lang[langChoice-1][27] << "\n";
    cout << left << setw(10) << lang[langChoice-1][28]
         << setw(25) << lang[langChoice-1][29]
         << setw(10) << "Marks"
         << "Grade\n";
    cout << string(55, '-') << '\n';
    for (int i = 0; i < studentCount; ++i) {
        cout << left << setw(10) << students[i].rollNo
             << setw(25) << students[i].name
             << setw(10) << fixed << setprecision(2) << students[i].marks
             << students[i].grade << '\n';
    }
}

int main() {
    cout << "Select Language / भाषा चुनें:\n";
    cout << "1. English\n";
    cout << "2. हिंदी\n";
    cout << "Enter choice: ";
    cin >> langChoice;
    if (langChoice != 1 && langChoice != 2) langChoice = 1;
    loadFromFile();
    if (!login()) return 0;
    int choice;
    do {
        clearScreen();
        cout << lang[langChoice-1][5] << "\n";
        cout << lang[langChoice-1][6] << "\n";
        cout << lang[langChoice-1][7] << "\n";
        cout << lang[langChoice-1][8] << "\n";
        cout << lang[langChoice-1][9] << "\n";
        cout << lang[langChoice-1][10] << "\n";
        cout << lang[langChoice-1][11] << "\n";
        cout << lang[langChoice-1][12] << "\n";
        cout << lang[langChoice-1][13] << "\n";
        cout << lang[langChoice-1][14] << "\n";
        cout << lang[langChoice-1][15] << "\n";
        cout << lang[langChoice-1][16];
        if (!(cin >> choice)) {
            cout << lang[langChoice-1][23] << "\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pauseForEnter();
            continue;
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 10: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
        if (choice != 10) pauseForEnter();
    } while (choice != 10);
    return 0;
}
