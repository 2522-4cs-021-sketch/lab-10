#include <iostream>
#include <string>
using namespace std;

// MODEL
class Task {
private:
    string title;
    bool done;

public:
    Task() {
        title = "";
        done = false;
    }

    Task(string t) {
        title = t;
        done = false;
    }

    void markDone() { done = true; }
    string getTitle() const { return title; }
    bool isDone() const { return done; }
};


class TodoList {
private:
    Task tasks[10];
    int count;

public:
    TodoList() { count = 0; }

    bool add(string title) {
        if (count >= 10) {
            return false;
        }
        tasks[count] = Task(title);
        count++;
        return true;
    }

    bool markDone(int number) {
        if (number < 1 || number > count) {
            return false;
        }
        tasks[number - 1].markDone();
        return true;
    }

    int getCount() const { return count; }

    int countDone() const {
        int doneCount = 0;
        for (int i = 0; i < count; i++) {
            if (tasks[i].isDone()) {
                doneCount++;
            }
        }
        return doneCount;
    }

    const Task& getTask(int i) const {
        return tasks[i];
    }
};


class TodoView {
public:
    int showMenu() {
        int choice;
        cout << "1.Add 2.Done 3.Show 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    string askTitle() {
        string title;
        cout << "Task: ";
        getline(cin >> ws, title);
        return title;
    }

    int askNumber() {
        int num;
        cout << "Task number: ";
        cin >> num;
        return num;
    }

    void showTasks(const TodoList& list) {
        for (int i = 0; i < list.getCount(); i++) {
            const Task& t = list.getTask(i);
            cout << (i + 1) << ". [" << (t.isDone() ? 'x' : ' ') << "] " << t.getTitle() << endl;
        }
        cout << "Done: " << list.countDone() << "/" << list.getCount() << endl;
    }

    void showMessage(string msg) {
        cout << msg << endl;
    }
};


class TodoController {
private:
    TodoList& model;
    TodoView& view;

public:
    TodoController(TodoList& m, TodoView& v) : model(m), view(v) {}

    void run() {
        int choice = -1;
        while (choice != 0) {
            choice = view.showMenu();

            if (choice == 1) {
                string title = view.askTitle();
                if (model.add(title)) {
                    view.showMessage("Added");
                } else {
                    view.showMessage("List is full");
                }
            } else if (choice == 2) {
                int num = view.askNumber();
                if (model.markDone(num)) {
                    view.showMessage("Marked as done");
                } else {
                    view.showMessage("No such task");
                }
            } else if (choice == 3) {
                view.showTasks(model);
            }
        }
    }
};

int main() {
    TodoList list;
    TodoView view;
    TodoController controller(list, view);
    controller.run();
    return 0;
}

