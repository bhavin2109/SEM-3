#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
using namespace std;

// ===================== STRUCT: Student =====================
struct Student {
    int id;
    char name[50];
    char course[20];

    void display() const {
        cout << " Student ID: " << id << endl;
        cout << " Student Name: " << name << endl;
        cout << " Student Course: " << course << endl;
        cout << endl;
    }

    void writeToFile(ofstream &file) const {
        file << " Student ID: " << id << endl;
        file << " Student Name: " << name << endl;
        file << " Student Course: " << course << endl;
        file << endl;
    }
};

// ===================== STRUCT: Question =====================
struct Question {
    char text[200];
    char options[4][50]; // A, B, C, D
    char correctAnswer;

    void display(int questionNumber) const {
        cout << endl;
        cout << "Q" << questionNumber << ": " << text << endl;
        cout << "A. " << options[0] << endl;
        cout << "B. " << options[1] << endl;
        cout << "C. " << options[2] << endl;
        cout << "D. " << options[3] << endl;
    }

    void writeToFile(ofstream &file) const {
        file << "Que: " << text << endl;
        file << "A. " << options[0] << endl;
        file << "B. " << options[1] << endl;
        file << "C. " << options[2] << endl;
        file << "D. " << options[3] << endl;
        file << "Correct Answer: " << correctAnswer << endl;
        file << endl;
    }
};

// ===================== UNION: ScoreValue =====================
union ScoreValue {
    int rawScore;
    float percentage;
};

// ===================== STRUCT: Result =====================
struct Result {
    int studentID;
    ScoreValue score;
    bool isPercentage; // true = percentage, false = rawScore

    void displayAsRaw() const {
        cout << "Student ID: " << studentID
             << ", Score: " << score.rawScore << endl;
    }

    void displayAsPercentage() const {
        cout << "Student ID: " << studentID
             << ", Percentage: " << score.percentage << "%" << endl;
    }

    void display() const {
        if (isPercentage)
            displayAsPercentage();
        else
            displayAsRaw();
    }
};

// ===================== CLASS: ExamSystem =====================
class ExamSystem {
private:
    // Utility: show a numbered menu and return the user's choice
    int showMenu(const char *title, const char *options[], int count) {
        cout << endl;
        if (strlen(title) > 0)
            cout << " " << title << endl;
        for (int i = 0; i < count; i++) {
            cout << " " << (i + 1) << ". " << options[i] << endl;
        }
        cout << " Enter Your Choice: ";
        int choice;
        cin >> choice;
        return choice;
    }

    // Utility: check if a student ID exists in student.txt
    bool findStudentByID(int id) {
        ifstream file("student.txt");
        if (!file) return false;

        char line[256];
        while (file.getline(line, 256)) {
            if (strstr(line, "Student ID: ") != NULL) {
                int fileID = atoi(line + strlen(" Student ID: "));
                if (fileID == id) {
                    file.close();
                    return true;
                }
            }
        }
        file.close();
        return false;
    }

public:
    // ---- Main loop (replaces recursive main calls) ----
    void run() {
        while (true) {
            system("cls");
            const char *opts[] = {"Admin", "Play", "Exit"};
            int choice = showMenu("Home Page", opts, 3);

            switch (choice) {
            case 1:
                system("cls");
                adminMenu();
                break;
            case 2:
                system("cls");
                playExam();
                break;
            case 3:
                cout << " Goodbye!" << endl;
                return;
            default:
                cout << " Error: Invalid Choice. Try again." << endl;
                break;
            }
        }
    }

    // ---- Admin menu ----
    void adminMenu() {
        while (true) {
            const char *opts[] = {
                "Add New Student", "View Student List",
                "View Student Result", "Add New Question",
                "View Question List", "Home Page", "Exit"};
            int choice = showMenu("Admin Panel", opts, 7);

            switch (choice) {
            case 1:
                system("cls");
                cout << " Add New Student" << endl;
                addStudent();
                break;
            case 2:
                system("cls");
                viewStudents();
                break;
            case 3:
                system("cls");
                cout << " Student Results:" << endl;
                viewResults();
                break;
            case 4:
                system("cls");
                addQuestion();
                break;
            case 5:
                system("cls");
                viewQuestions();
                break;
            case 6:
                return; // go back to Home Page (run loop)
            case 7:
                exit(0);
            default:
                system("cls");
                cout << " Invalid Choice. Try again." << endl;
                break;
            }
        }
    }

    // ---- Add Student using Student struct ----
    void addStudent() {
        Student s;
        cin.ignore();
        cout << " Enter Student ID: ";
        cin >> s.id;
        cout << " Enter Student Name: ";
        cin >> s.name;
        cout << " Enter Student Course: ";
        cin >> s.course;

        ofstream file("student.txt", ios::app);
        s.writeToFile(file);
        file.close();

        system("cls");
        cout << " Student Has Been Added Successfully!" << endl;

        const char *opts[] = {"Add Another Student", "Go To Admin Page", "Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 4);

        switch (choice) {
        case 1:
            system("cls");
            addStudent();
            break;
        case 2:
            return; // back to adminMenu loop
        case 3:
            return; // admin loop will also return on next iteration check — handled via flow
        case 4:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }

    // ---- View Students ----
    void viewStudents() {
        ifstream file("student.txt");
        if (!file) {
            cout << " Unable to open student file." << endl;
            return;
        }

        cout << " Student List:" << endl;
        cout << " ========================" << endl;
        char ch;
        while (file.get(ch)) {
            cout << ch;
        }
        file.close();
        cout << endl;

        const char *opts[] = {"Go To Admin Page", "Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 3);

        switch (choice) {
        case 1:
            system("cls");
            return;
        case 2:
            system("cls");
            return;
        case 3:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }

    // ---- Add Question using Question struct ----
    void addQuestion() {
        Question q;
        cin.ignore();
        cout << " Add New Question" << endl;
        cout << " Question: ";
        cin.getline(q.text, 200);
        cout << " Option A: ";
        cin.getline(q.options[0], 50);
        cout << " Option B: ";
        cin.getline(q.options[1], 50);
        cout << " Option C: ";
        cin.getline(q.options[2], 50);
        cout << " Option D: ";
        cin.getline(q.options[3], 50);
        cout << " Correct Answer (A/B/C/D): ";
        cin >> q.correctAnswer;

        ofstream file("questions.txt", ios::app);
        q.writeToFile(file);
        file.close();

        system("cls");
        cout << " Question Has Been Added Successfully!" << endl;

        const char *opts[] = {"Add Another Question", "Go To Admin Page", "Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 4);

        switch (choice) {
        case 1:
            system("cls");
            addQuestion();
            break;
        case 2:
            return;
        case 3:
            return;
        case 4:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }

    // ---- View Questions ----
    void viewQuestions() {
        ifstream file("questions.txt");
        if (!file) {
            cout << " Unable to open questions file." << endl;
            return;
        }

        cout << " Question List:" << endl;
        cout << " ========================" << endl;
        char ch;
        while (file.get(ch)) {
            cout << ch;
        }
        file.close();
        cout << endl;

        const char *opts[] = {"Go To Admin Page", "Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 3);

        switch (choice) {
        case 1:
            system("cls");
            return;
        case 2:
            system("cls");
            return;
        case 3:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }

    // ---- Play Exam ----
    void playExam() {
        // Step 1: Verify student
        int studentID;
        cout << " Enter Student ID: ";
        cin >> studentID;

        if (!findStudentByID(studentID)) {
            cout << " Student ID not found. Please contact admin." << endl;
            cout << " Press any key to go back..." << endl;
            cin.ignore();
            cin.get();
            return;
        }

        system("cls");

        // Step 2: Read questions and quiz
        ifstream file("questions.txt");
        if (!file) {
            cout << " Unable to open questions file." << endl;
            return;
        }

        int correctCount = 0;
        int totalQuestions = 0;
        char line[200];

        while (file.getline(line, 200)) {
            if (strncmp(line, "Que: ", 5) == 0) {
                Question q;
                // Parse question text (skip "Que: " prefix)
                strcpy(q.text, line + 5);

                // Parse 4 options
                file.getline(line, 200); // A.
                if (strlen(line) > 3) strcpy(q.options[0], line + 3);
                file.getline(line, 200); // B.
                if (strlen(line) > 3) strcpy(q.options[1], line + 3);
                file.getline(line, 200); // C.
                if (strlen(line) > 3) strcpy(q.options[2], line + 3);
                file.getline(line, 200); // D.
                if (strlen(line) > 3) strcpy(q.options[3], line + 3);

                // Parse correct answer
                file.getline(line, 200); // "Correct Answer: X"
                q.correctAnswer = line[strlen("Correct Answer: ")];

                totalQuestions++;

                // Display question using struct method
                q.display(totalQuestions);

                // Get student's answer
                char answer;
                cout << " Enter your answer (A/B/C/D): ";
                cin >> answer;

                // Convert to uppercase for comparison
                if (answer >= 'a' && answer <= 'z')
                    answer -= 32;

                if (answer == q.correctAnswer)
                    correctCount++;
            }
        }
        file.close();

        // Step 3: Save result using Result struct with union
        saveResult(studentID, correctCount, totalQuestions);

        // Step 4: Display score
        cout << endl;
        cout << " ========================" << endl;
        cout << " Exam Completed!" << endl;
        cout << " Your Score: " << correctCount << " / " << totalQuestions << endl;

        if (totalQuestions > 0) {
            Result rPct;
            rPct.studentID = studentID;
            rPct.score.percentage = (float)correctCount / totalQuestions * 100;
            rPct.isPercentage = true;
            cout << " ";
            rPct.displayAsPercentage();
        }

        cout << " ========================" << endl;

        const char *opts[] = {"Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 2);

        switch (choice) {
        case 1:
            return;
        case 2:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }

    // ---- Save Result using Result struct + ScoreValue union ----
    void saveResult(int studentID, int score, int totalQuestions) {
        // Create a Result with raw score
        Result r;
        r.studentID = studentID;
        r.score.rawScore = score;
        r.isPercentage = false;

        // Write to file (preserves existing format)
        ofstream file("results.txt", ios::app);
        file << "Student ID: " << r.studentID
             << ", Score: " << r.score.rawScore << endl;
        file.close();
    }

    // ---- View Results ----
    void viewResults() {
        ifstream file("results.txt");
        if (!file) {
            cout << " Unable to open results file." << endl;
            return;
        }

        cout << " ========================" << endl;
        char ch;
        while (file.get(ch)) {
            cout << ch;
        }
        file.close();
        cout << endl;

        const char *opts[] = {"Go To Admin Page", "Go To Home Page", "Exit"};
        int choice = showMenu("", opts, 3);

        switch (choice) {
        case 1:
            system("cls");
            return;
        case 2:
            system("cls");
            return;
        case 3:
            exit(0);
        default:
            cout << " Error: Invalid Choice." << endl;
            break;
        }
    }
};

// ===================== MAIN =====================
int main() {
    ExamSystem exam;
    exam.run();
    return 0;
}