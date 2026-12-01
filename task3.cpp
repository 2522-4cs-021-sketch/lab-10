#include <iostream>
#include <string>
using namespace std;


class Gradebook {
private:
    string courseName;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(string course) {
        courseName = course;
        count = 0;
    }

    bool addStudent(string name, int m) {
        if (count >= 10 || m < 0 || m > 100) {
            return false;
        }
        names[count] = name;
        marks[count] = m;
        count++;
        return true;
    }

    string getCourseName() const { return courseName; }
    int getCount() const { return count; }
    string getName(int i) const { return names[i]; }
    int getMarks(int i) const { return marks[i]; }

    char getGrade(int i) const {
        int m = marks[i];
        if (m >= 85) return 'A';
        if (m >= 70) return 'B';
        if (m >= 50) return 'C';
        return 'F';
    }

    double average() const {
        if (count == 0) return 0.0;
        int sum = 0;
        for (int i = 0; i < count; i++) {
            sum += marks[i];
        }
        return (double)sum / count;
    }

    int topIndex() const {
        if (count == 0) return -1;
        int top = 0;
        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) {
                top = i;
            }
        }
        return top;
    }
};


class ReportView {
public:
    virtual void showReport(const Gradebook& gb) = 0;
    virtual ~ReportView() {}
};


class TableView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << gb.getCourseName() << " (table)" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << ": " << gb.getMarks(i) << endl;
        }
    }
};


class ChartView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << gb.getCourseName() << " (chart, * = 10 marks)" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << ": ";
            int stars = gb.getMarks(i) / 10;
            for (int s = 0; s < stars; s++) {
                cout << "*";
            }
            cout << endl;
        }
    }
};


class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << gb.getCourseName() << " (summary)" << endl;
        cout << "Students: " << gb.getCount() << endl;
        cout << "Average : " << gb.average() << endl;
        int top = gb.topIndex();
        if (top != -1) {
            cout << "Top     : " << gb.getName(top) << endl;
        }
    }
};


class GradeView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << gb.getCourseName() << " (grades)" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << ": " << gb.getGrade(i) << endl;
        }
    }
};


class ReportController {
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& m) : model(m), view(nullptr) {}

    void setView(ReportView* v) {
        view = v;
    }

    void show() {
        if (view == nullptr) {
            cout << "No view selected" << endl;
        } else {
            view->showReport(model);
        }
    }
};

int main() {
    Gradebook gb("OOP");
    gb.addStudent("Ali", 78);
    gb.addStudent("Sara", 91);
    gb.addStudent("Omar", 55);
    gb.addStudent("Hina", 66);

    ReportController controller(gb);
    controller.show(); 

    TableView table;
    ChartView chart;
    SummaryView summary;
    GradeView grades;

    ReportView* views[4] = { &table, &chart, &summary, &grades };

    for (int i = 0; i < 4; i++) {
        cout << endl;
        controller.setView(views[i]);
        controller.show();
    }

    return 0;
}

