#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
public:
    string id, name;
    int minor[5], major[5];
    int total;
    float percent;
    string grade;
    float cgpa;



    // -------- INPUT --------
    void readFromFile(ifstream &fin) {
        fin >> id;
        fin.ignore();
        getline(fin, name);
        for (int i = 0; i < 5; i++)
            fin >> minor[i] >> major[i];
    }

    // -------- VALIDATION --------
    bool validID(string ids[], int count) {
        for (int i = 0; i < id.length(); i++)
            if (id[i] < '0' || id[i] > '9')
                return false;

        for (int i = 0; i < count; i++)
            if (ids[i] == id)
                return false;

        return true;
    }

    bool validName() {
        for (int i = 0; i < name.length(); i++)
            if (!((name[i] >= 'A' && name[i] <= 'Z') ||
                  (name[i] >= 'a' && name[i] <= 'z') ||
                  name[i] == ' '))
                return false;
        return true;
    }

    bool validMarks() {
        for (int i = 0; i < 5; i++)
            if (minor[i] < 0 || minor[i] > 100 ||
                major[i] < 0 || major[i] > 100)
                return false;
        return true;
    }

    // -------- COMPUTATION --------
    void calculate() {
        total = 0;
        for (int i = 0; i < 5; i++)
            total += minor[i] + major[i];

        percent = (total / 500.0) * 100;

        if (percent >= 90) { grade = "O"; cgpa = 10; }
        else if (percent >= 85) { grade = "A+"; cgpa = 9; }
        else if (percent >= 75) { grade = "A"; cgpa = 8; }
        else if (percent >= 65) { grade = "B+"; cgpa = 7; }
        else if (percent >= 60) { grade = "B"; cgpa = 6; }
        else if (percent >= 55) { grade = "C"; cgpa = 5; }
        else if (percent >= 50) { grade = "D"; cgpa = 4; }
        else { grade = "F"; cgpa = 0; }
    }

    // -------- OUTPUT --------
    void writeRow(ofstream &fout) {
        fout << id << "\t"
             << name << "\t"
             << total << "\t"
             << percent << "\t"
             << grade << "\t"
             << cgpa << endl;
    }
};

int main() {
    ifstream fin("studentdata.txt");
    ofstream fout("result.txt");

    if (!fin) {
        cout << "Input file not found!" << endl;
        return 0;
    }

    int N;
    fin >> N;

    Student s[100];
    string storedIDs[100];
    int count = 0;

    float classSum = 0, highest = 0, lowest = 100;
    int gradeCount[8] = {0};

    for (int i = 0; i < N; i++) {
        s[count].readFromFile(fin);

        if (!s[count].validID(storedIDs, count)) {
            fout << "Invalid ID rejected: " << s[count].id << endl;
            continue;
        }

        if (!s[count].validName()) {
            fout << "Invalid Name rejected: " << s[count].name << endl;
            continue;
        }

        if (!s[count].validMarks()) {
            fout << "Invalid Marks rejected for ID: " << s[count].id << endl;
            continue;
        }

        storedIDs[count] = s[count].id;
        s[count].calculate();

        classSum += s[count].percent;
        if (s[count].percent > highest) highest = s[count].percent;
        if (s[count].percent < lowest) lowest = s[count].percent;

        if (s[count].grade == "O") gradeCount[0]++;
        else if (s[count].grade == "A+") gradeCount[1]++;
        else if (s[count].grade == "A") gradeCount[2]++;
        else if (s[count].grade == "B+") gradeCount[3]++;
        else if (s[count].grade == "B") gradeCount[4]++;
        else if (s[count].grade == "C") gradeCount[5]++;
        else if (s[count].grade == "D") gradeCount[6]++;
        else gradeCount[7]++;

        count++;
    }

    // -------- TABULAR REPORT --------
    fout << "\nID\tName\tTotal\tPercent\tGrade\tCGPA\n";
    fout << "---------------------------------------------\n";

    for (int i = 0; i < count; i++)
        s[i].writeRow(fout);

    // -------- CLASS STATISTICS --------
    fout << "\nClass Average Percentage: " << classSum / count << endl;
    fout << "Highest Percentage: " << highest << endl;
    fout << "Lowest Percentage: " << lowest << endl;

    fout << "\nGrade Distribution:\n";
    fout << "O  : " << gradeCount[0] << endl;
    fout << "A+ : " << gradeCount[1] << endl;
    fout << "A  : " << gradeCount[2] << endl;
    fout << "B+ : " << gradeCount[3] << endl;
    fout << "B  : " << gradeCount[4] << endl;
    fout << "C  : " << gradeCount[5] << endl;
    fout << "D  : " << gradeCount[6] << endl;
    fout << "F  : " << gradeCount[7] << endl;

    fin.close();
    fout.close();

    cout << "Output written successfully to result.txt" << endl;
    return 0;
}

