
#include <iostream>
#include <fstream>
#include <algorithm>
#include <stdexcept>
using namespace std;

// Student Class
class Student {
public:
    int id, marks, attendance, sports;
    double income;
    string name;
    bool awarded = false;

    Student(int i, string n, int m, int a, double inc, int sp) {
        if (m < 0 || m > 100 || a < 0 || a > 100 ||
            inc < 0 || sp < 0 || sp > 5)
            throw invalid_argument("Invalid student record!");

        id = i;
        name = n;
        marks = m;
        attendance = a;
        income = inc;
        sports = sp;
    }
};

// Base Scholarship Class
class Scholarship {
public:
    virtual bool eligible(Student s) = 0;
    virtual int amount() = 0;
    virtual double rankScore(Student s) = 0;
    virtual string type() = 0;
    virtual ~Scholarship() {}
};

// Merit Scholarship
class MeritScholarship : public Scholarship {
public:
    bool eligible(Student s) override {
        return s.marks >= 80 && s.attendance >= 75;
    }
    int amount() override { return 10000; }
    double rankScore(Student s) override { return s.marks; }
    string type() override { return "Merit"; }
};

// Need Based Scholarship
class NeedScholarship : public Scholarship {
public:
    bool eligible(Student s) override {
        return s.income <= 300000;
    }
    int amount() override { return 8000; }
    double rankScore(Student s) override {
        return 100 - (s.income / 3000);
    }
    string type() override { return "Need Based"; }
};

// Sports Scholarship
class SportsScholarship : public Scholarship {
public:
    bool eligible(Student s) override {
        return s.sports >= 3;
    }
    int amount() override { return 7000; }
    double rankScore(Student s) override {
        return s.sports * 20;
    }
    string type() override { return "Sports"; }
};

// Fund Manager Class
class FundManager {
    const int totalFund;
    int remaining;

public:
    FundManager(int fund) : totalFund(fund), remaining(fund) {}

    bool allocate(int amount) {
        if (remaining >= amount) {
            remaining -= amount;
            return true;
        }
        return false;
    }

    int getRemaining() { return remaining; }
    int getTotal() { return totalFund; }
};

// Candidate Structure
struct Candidate {
    Student* student;
    Scholarship* scholarship;
    double score;
};

int main() {
    try {
        int n, fund;
        cout << "Enter number of students: ";
        cin >> n;

        if (n <= 0 || n > 20)
            throw invalid_argument("Invalid student count!");

        cout << "Enter total scholarship fund: ";
        cin >> fund;

        if (fund <= 0)
            throw invalid_argument("Invalid fund amount!");

        Student* students[20];
        Candidate candidates[60];
        int count = 0;

        MeritScholarship merit;
        NeedScholarship need;
        SportsScholarship sports;

        Scholarship* scholarships[] = {
            &merit, &need, &sports
        };

        for (int i = 0; i < n; i++) {
            int id, marks, attendance, sp;
            double income;
            string name;

            cout << "\nEnter ID, Name, Marks, Attendance, Income, Sports Level:\n";
            cin >> id >> name >> marks >> attendance >> income >> sp;

            students[i] = new Student(
                id, name, marks, attendance, income, sp
            );

            for (auto sch : scholarships) {
                if (sch->eligible(*students[i])) {
                    candidates[count++] = {
                        students[i], sch,
                        sch->rankScore(*students[i])
                    };
                }
            }
        }

        // Sort candidates by ranking
        sort(candidates, candidates + count,
             [](Candidate a, Candidate b) {
                 return a.score > b.score;
             });

        FundManager manager(fund);
        ofstream file("allocation_report.txt");

        cout << "\n--- Scholarship Allocation Report ---\n";
        file << "--- Scholarship Allocation Report ---\n";

        for (int i = 0; i < count; i++) {
            Student* s = candidates[i].student;
            Scholarship* sch = candidates[i].scholarship;

            if (!s->awarded && manager.allocate(sch->amount())) {
                s->awarded = true;

                cout << s->name << " - "
                     << sch->type() << " - Rs."
                     << sch->amount() << endl;

                file << s->name << " - "
                     << sch->type() << " - Rs."
                     << sch->amount() << endl;
            }
        }

        cout << "\nTotal Fund: Rs." << manager.getTotal();
        cout << "\nRemaining Fund: Rs." << manager.getRemaining();

        file << "\nTotal Fund: Rs." << manager.getTotal();
        file << "\nRemaining Fund: Rs." << manager.getRemaining();

        file.close();

        for (int i = 0; i < n; i++)
            delete students[i];

        cout << "\n\nReport saved successfully!\n";
    }
    catch (exception& e) {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
