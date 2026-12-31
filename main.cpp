//SMART EXAM AND MANAGEMENT SYSTEM PREPARED BY SECTION GROOUP 3 STUDENTS
// Administrator username = admin, password =1234
//for more information you can see documentation in github account
 
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;
// ==========================================
//              SYSTEM SETTINGS
// ==========================================
const int MAX_STUDENTS = 100;
const int MAX_TEACHERS = 50;
const int MAX_COURSES = 30;
const int MAX_EXAMS = 100;
const int MAX_QUESTIONS = 500;
const int MAX_RESULTS = 500;
const int BUFFER = 1000;
// ==========================================
//                 STRUCTURES
// ==========================================
struct Student {
    char id[15], name[50], department[40];
    char section[10], password[30];
    int year;
};
struct Teacher {
    char id[15], name[50], subject[40];
    char password[30], section[10], department[40];
};
struct Course {
    char code[15], name[50];
    int credit;
};
struct Exam {
    char id[15], title[50], courseCode[15];
    char teacherId[15];
};
struct Question {
    char examId[15];
    char question[200];
    char A[100], B[100], C[100], D[100];
    char answer;
    int type;               // 1 = MCQ, 2 = True/False
};
struct Result {
    char studentId[15], examId[15];
    int score, total;
};
// ==========================================
//                GLOBAL ARRAYS
// ==========================================
Student students[MAX_STUDENTS];
Teacher teachers[MAX_TEACHERS];
Course courses[MAX_COURSES];
Exam exams[MAX_EXAMS];
Question questions[MAX_QUESTIONS];
Result results[MAX_RESULTS];
int studentCount = 0, teacherCount = 0;
int courseCount = 0, examCount = 0;
int questionCount = 0, resultCount = 0;
// ==========================================
//             FUNCTION PROTOTYPES
// ==========================================
void clearScreen();
void pauseScreen();
void header(const char title[]);
void readLine(char line[]);
int toNumber(const char text[]);
int readNumber(const char message[], int low, int high);
bool continueOrExit();
bool readField(const char message[], char value[], int size);
bool readNumberField(const char message[], int low, int high, int &result);
char readChoice(const char message[], const char allowed[]);
bool confirm(const char message[]);
void cancelled();
int findStudent(const char id[]);
int findTeacher(const char id[]);
int findCourse(const char code[]);
int findExam(const char id[]);
int findOwnExam(const char id[], int t);
void saveFile(const char filename[], const char *data, int size, int count);
int loadFile(const char filename[], char *data, int size, int maximum);
void saveAll();
void loadAll();
void removeStudentResults(const char id[]);
void removeExamResults(const char id[]);
bool adminLogin();
int teacherLogin();
int studentLogin();
void adminMenu();
void teacherMenu(int t);
void studentMenu(int s);
void studentManagement();
void teacherManagement();
void courseManagement();
void registerStudents();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void registerTeacher();
void displayTeachers();
void searchTeacher();
void updateTeacher();
void deleteTeacher();
void addCourse();
void listCourses();
void displayCourses();
void updateCourse();
void deleteCourse();
void createExam(int t);
void displayExams(int t);
void deleteExam(int t);
void addQuestion(int t);
void printQuestion(int i, int number);
void displayQuestions(int t);
void deleteQuestion(int t);
void takeExam(int s);
void viewMyResults(int s);
void viewTeacherResults(int t);
void systemReport();
// ==========================================
//                  MAIN
// ==========================================
int main() {
    loadAll();
    int choice;
    do {
        header("WELCOME");
        cout << "1. Administrator Login\n";
        cout << "2. Teacher Login\n";
        cout << "3. Student Login\n";
        cout << "4. Exit System\n\n";
        choice = readNumber("Select your role: ", 1, 4);
        switch (choice) {
            case 1:
                if (adminLogin())
                    adminMenu();
                break;
            case 2: {
                int t = teacherLogin();
                if (t != -1)
                    teacherMenu(t);
                break;
            }
            case 3: {
                int s = studentLogin();
                if (s != -1)
                    studentMenu(s);
                break;
            }
            case 4:
                saveAll();
                header("EXIT");
                cout << "Thank you for using Smart Exam Management System!\n";
                cout << "Goodbye!\n";
                break;
        }
    } while (choice != 4);

    return 0;
}
// ==========================================
//             GENERAL FUNCTIONS
// ==========================================
void clearScreen() {
    system("cls");          // Windows
}
void readLine(char line[]) {
    cin.getline(line, BUFFER);
    if (cin.fail()) {
        cout << "\nInput error. Program closed.\n";
        exit(1);
    }
}
void pauseScreen() {
    char line[BUFFER];
    cout << "\nPress Enter to continue...";
    readLine(line);
}
void header(const char title[]) {
    clearScreen();
    cout << "==========================================\n";
    cout << "       SMART EXAM MANAGEMENT SYSTEM\n";
    cout << "==========================================\n";
    cout << "             " << title << "\n";
    cout << "==========================================\n\n";
}
// Returns -1 if the text is not a whole number
int toNumber(const char text[]) {
    int length = strlen(text);
    if (length == 0 || length > 6)
        return -1;
    for (int i = 0; i < length; i++)
        if (text[i] < '0' || text[i] > '9')
            return -1;
    return atoi(text);
}
// Used for menus
int readNumber(const char message[], int low, int high) {
    char line[BUFFER];
    while (true) {
        cout << message;
        readLine(line);
        int value = toNumber(line);
        if (value >= low && value <= high)
            return value;
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}
bool continueOrExit() {
    cout << "\nThis field is empty.\n";
    cout << "1. Continue\n";
    cout << "0. Exit\n";
    return readNumber("Choose: ", 0, 1) == 1;
}
// Returns false if the user chooses Exit
bool readField(const char message[], char value[], int size) {
    char line[BUFFER];
    while (true) {
        cout << message;
        readLine(line);
        int length = strlen(line);
        if (length == 0) {
            if (!continueOrExit())
                return false;
        } else if (length >= size) {
            cout << "Input is too long. Maximum is "
                 << size - 1 << " characters.\n";
        } else {
            strcpy(value, line);
            return true;
        }
    }
}
bool readNumberField(const char message[], int low, int high, int &result) {
    char text[10];
    while (true) {
        if (!readField(message, text, 10))
            return false;
        int value = toNumber(text);
        if (value >= low && value <= high) {
            result = value;
            return true;
        }
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}
// Reads exactly one of the allowed letters
char readChoice(const char message[], const char allowed[]) {
    char line[BUFFER];
    while (true) {
        cout << message;
        readLine(line);
        if (strlen(line) == 1) {
            char c = line[0];
            if (c >= 'a' && c <= 'z')
                c = c - 'a' + 'A';

            if (strchr(allowed, c) != NULL)
                return c;
        }
        cout << "Invalid choice. Try again.\n";
    }
}
bool confirm(const char message[]) {
    cout << message << " (Y/N)\n";
    return readChoice("> ", "YN") == 'Y';
}
void cancelled() {
    cout << "\nOperation cancelled.\n";
    pauseScreen();
}
// ==========================================
//              SEARCH FUNCTIONS
// ==========================================
int findStudent(const char id[]) {
    for (int i = 0; i < studentCount; i++)
        if (strcmp(students[i].id, id) == 0)
            return i;
    return -1;
}
int findTeacher(const char id[]) {
    for (int i = 0; i < teacherCount; i++)
        if (strcmp(teachers[i].id, id) == 0)
            return i;
    return -1;
}
int findCourse(const char code[]) {
    for (int i = 0; i < courseCount; i++)
        if (strcmp(courses[i].code, code) == 0)
            return i;
    return -1;
}
int findExam(const char id[]) {
    for (int i = 0; i < examCount; i++)
        if (strcmp(exams[i].id, id) == 0)
            return i;
    return -1;
}
// Finds an exam only if it belongs to teacher t
int findOwnExam(const char id[], int t) {
    int e = findExam(id);
    if (e != -1 && strcmp(exams[e].teacherId, teachers[t].id) == 0)
        return e;
    return -1;
}
// ==========================================
// FILE HANDLING
// ==========================================
void saveFile(const char filename[], const char *data, int size, int count) {
    ofstream file;
    file.open(filename, ios::out | ios::binary);
    if (file.fail()) {
        cout << "Unable to save " << filename << "\n";
        return;
    }
    file.write((char*)&count, sizeof(count));
    for (int i = 0; i < count; i++)
        file.write(data + i * size, size);
    file.close();
}
// Returns the number of records that were read
int loadFile(const char filename[], char *data, int size, int maximum) {
    ifstream file;
    file.open(filename, ios::in | ios::binary);
    if (file.fail())
        return 0;           // no file yet
    int count = 0;
    file.read((char*)&count, sizeof(count));
    bool damaged = file.fail() || count < 0 || count > maximum;
    for (int i = 0; !damaged && i < count; i++) {
        file.read(data + i * size, size);
        damaged = file.fail();
    }
    if (damaged) {
        cout << "The file " << filename << " is damaged.\n";
        cout << "Program closed so that the file is not overwritten.\n";
        exit(1);
    }
    file.close();
    return count;
}
void saveAll() {
    saveFile("students.dat", (char*)students, sizeof(Student), studentCount);
    saveFile("teachers.dat", (char*)teachers, sizeof(Teacher), teacherCount);
    saveFile("courses.dat", (char*)courses, sizeof(Course), courseCount);
    saveFile("exams.dat", (char*)exams, sizeof(Exam), examCount);
    saveFile("questions.dat", (char*)questions, sizeof(Question), questionCount);
    saveFile("results.dat", (char*)results, sizeof(Result), resultCount);
}
void loadAll() {
    studentCount = loadFile("students.dat", (char*)students,
                            sizeof(Student), MAX_STUDENTS);
    teacherCount = loadFile("teachers.dat", (char*)teachers,
                            sizeof(Teacher), MAX_TEACHERS);
    courseCount = loadFile("courses.dat", (char*)courses,
                           sizeof(Course), MAX_COURSES);
    examCount = loadFile("exams.dat", (char*)exams,
                         sizeof(Exam), MAX_EXAMS);
    questionCount = loadFile("questions.dat", (char*)questions,
                             sizeof(Question), MAX_QUESTIONS);
    resultCount = loadFile("results.dat", (char*)results,
                           sizeof(Result), MAX_RESULTS);
}
void removeStudentResults(const char id[]) {
    int k = 0;
    for (int i = 0; i < resultCount; i++)
        if (strcmp(results[i].studentId, id) != 0)
            results[k++] = results[i];
    resultCount = k;
}
void removeExamResults(const char id[]) {
    int k = 0;
    for (int i = 0; i < resultCount; i++)
        if (strcmp(results[i].examId, id) != 0)
            results[k++] = results[i];
    resultCount = k;
}
// ==========================================
//              AUTHENTICATION
// ==========================================
bool adminLogin() {
    char username[30], password[30];
    header("ADMINISTRATOR LOGIN");
    if (!readField("Username: ", username, 30) ||
        !readField("Password: ", password, 30))
        return false;
    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        cout << "\nWelcome Administrator!\n";
        pauseScreen();
        return true;
    }
    cout << "\nIncorrect username or password!\n";
    pauseScreen();
    return false;
}
int teacherLogin() {
    char id[15], password[30];
    for (int attempt = 1; attempt <= 3; attempt++) {
        header("TEACHER LOGIN");
        cout << "Attempt " << attempt << " of 3\n\n";
        if (!readField("Teacher ID: ", id, 15) ||
            !readField("Password: ", password, 30))
            return -1;
        int index = findTeacher(id);
        if (index != -1 && strcmp(teachers[index].password, password) == 0) {
            cout << "\nWelcome, " << teachers[index].name << "!\n";
            pauseScreen();
            return index;
        }
        cout << "\nIncorrect ID or password!\n";
        pauseScreen();
    }
    cout << "Maximum attempts reached.\n";
    pauseScreen();
    return -1;
}
int studentLogin() {
    char id[15], password[30];
    for (int attempt = 1; attempt <= 3; attempt++) {
        header("STUDENT LOGIN");
        cout << "Attempt " << attempt << " of 3\n\n";
        if (!readField("Student ID: ", id, 15) ||
            !readField("Password: ", password, 30))
            return -1;
        int index = findStudent(id);
        if (index != -1 && strcmp(students[index].password, password) == 0) {
            cout << "\nWelcome, " << students[index].name << "!\n";
            pauseScreen();
            return index;
        }
        cout << "\nIncorrect ID or password!\n";
        pauseScreen();
    }
    cout << "Maximum attempts reached.\n";
    pauseScreen();
    return -1;
}
// ==========================================
//          STUDENT MANAGEMENT
// ==========================================
void registerStudents() {
    header("REGISTER STUDENTS");
    int available = MAX_STUDENTS - studentCount;
    cout << "Maximum Student capacity : " << MAX_STUDENTS << "\n";
    cout << "Already registered Students: " << studentCount << "\n";
    cout << "Available slots: " << available << "\n\n";
    if (available == 0) {
        cout << "Student storage is full!\n";
        pauseScreen();
        return;
    }
    int number;

    if (!readNumberField("How many students do you want to register? ",
                         1, available, number))
        return;
    int successful = 0;
    for (int i = 0; i < number; i++) {
        header("STUDENT REGISTRATION");
        cout << "Student " << i + 1 << " of " << number << "\n\n";
        Student temp = {};
        if (!readField("Student ID: ", temp.id, 15))
            break;
        if (findStudent(temp.id) != -1) {
            cout << "\nThis Student ID already exists.\n";
            cout << "Registration Failed!\n";
            pauseScreen();
            continue;
        }
        if (!readField("Full Name: ", temp.name, 50) ||
            !readField("Department: ", temp.department, 40) ||
            !readNumberField("Year: ", 1, 8, temp.year) ||
            !readField("Section: ", temp.section, 10) ||
            !readField("Create Password: ", temp.password, 30))
            break;
        if (!confirm("Confirm student registration?")) {
            cout << "Registration cancelled.\n";
            pauseScreen();
            continue;
        }
        students[studentCount++] = temp;
        successful++;
        saveAll();
        cout << "\nStudent registered successfully!\n";
        if (i < number - 1 && !confirm("Register the next student?"))
            break;
    }
    header("REGISTRATION SUMMARY");
    cout << "Successfully registered: " << successful << "\n";
    cout << "Total students: " << studentCount << "\n";
    cout << "Available slots: " << MAX_STUDENTS - studentCount << "\n";
    pauseScreen();
}
void displayStudents() {
    header("ALL REGISTERED STUDENTS");
    if (studentCount == 0)
        cout << "No students registered yet.\n";
    for (int i = 0; i < studentCount; i++) {
        cout << "\nStudent " << i + 1 << "\n";
        cout << "ID: " << students[i].id << "\n";
        cout << "Name: " << students[i].name << "\n";
        cout << "Department: " << students[i].department << "\n";
        cout << "Year: " << students[i].year << "\n";
        cout << "Section: " << students[i].section << "\n";
        cout << "----------------------------------\n";
    }
    pauseScreen();
}
void searchStudent() {
    header("SEARCH STUDENT");
    char id[15];
    if (!readField("Enter Student ID: ", id, 15))
        return;
    int index = findStudent(id);
    if (index == -1) {
        cout << "\nStudent not found.\n";
    } else {
        cout << "\nStudent found!\n";
        cout << "ID: " << students[index].id << "\n";
        cout << "Name: " << students[index].name << "\n";
        cout << "Department: " << students[index].department << "\n";
        cout << "Year: " << students[index].year << "\n";
        cout << "Section: " << students[index].section << "\n";
        cout<<"Password:"<<students[index].password<<"\n";
    }
    pauseScreen();
}
void updateStudent() {
    header("UPDATE STUDENT");
    char id[15];
    if (!readField("Enter Student ID: ", id, 15))
        return;
    int index = findStudent(id);
    if (index == -1) {
        cout << "Student not found.\n";
        pauseScreen();
        return;
    }
    cout << "\nCurrent student: " << students[index].name << "\n";
    if (!confirm("Do you want to update this student?"))
        return;
    Student temp = students[index];
    if (!readField("New Full Name: ", temp.name, 50) ||
        !readField("New Department: ", temp.department, 40) ||
        !readNumberField("New Year: ", 1, 8, temp.year) ||
        !readField("New Section: ", temp.section, 10)) {
        cancelled();
        return;
    }
    if (confirm("Change the password too?") &&
        !readField("New Password: ", temp.password, 30)) {
        cancelled();
        return;
    }
    students[index] = temp;
    saveAll();
    cout << "\nStudent updated successfully!\n";
    pauseScreen();
}
void deleteStudent() {
    header("DELETE STUDENT");
    char id[15];
    if (!readField("Enter Student ID: ", id, 15))
        return;
    int index = findStudent(id);
    if (index == -1) {
        cout << "Student not found.\n";
        pauseScreen();
        return;
    }
    cout << "Student name: " << students[index].name << "\n";
    if (confirm("Delete this student and his/her results?")) {
        for (int i = index; i < studentCount - 1; i++)
            students[i] = students[i + 1];
        studentCount--;
        removeStudentResults(id);
        saveAll();
        cout << "Student deleted successfully.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
    pauseScreen();
}
void studentManagement() {
    int choice;
    do {
        header("STUDENT MANAGEMENT");
        cout << "1. Register Students\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Back\n\n";
        choice = readNumber("Choose option: ", 0, 5);
        switch (choice) {
            case 1: registerStudents(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
        }
    } while (choice != 0);
}
// ==========================================
//           TEACHER MANAGEMENT
// ==========================================
void registerTeacher() {
    header("REGISTER TEACHER");
    if (teacherCount >= MAX_TEACHERS) {
        cout << "Teacher storage is full!\n";
        pauseScreen();
        return;
    }
    Teacher temp = {};
    if (!readField("Teacher ID: ", temp.id, 15))
        return;
    if (findTeacher(temp.id) != -1) {
        cout << "Teacher ID already exists!\n";
        pauseScreen();
        return;
    }
    if (!readField("Full Name: ", temp.name, 50) ||
        !readField("Department: ", temp.department, 40) ||
        !readField("Subject: ", temp.subject, 40) ||
        !readField("Create Password: ", temp.password, 30) ||
        !readField("Section: ", temp.section, 10)) {
        cancelled();
        return;
    }
    if (confirm("Confirm teacher registration?")) {
        teachers[teacherCount++] = temp;
        saveAll();
        cout << "\nTeacher registered successfully!\n";
    } else {
        cout << "Registration cancelled.\n";
    }
    pauseScreen();
}
void displayTeachers() {
    header("ALL TEACHERS");
    if (teacherCount == 0)
        cout << "No teachers registered.\n";
    for (int i = 0; i < teacherCount; i++) {
        cout << "\nID: " << teachers[i].id << "\n";
        cout << "Name: " << teachers[i].name << "\n";
        cout << "Department: " << teachers[i].department << "\n";
        cout << "Subject: " << teachers[i].subject << "\n";
        cout << "Section: " << teachers[i].section << "\n";
        cout << "-----------------------------\n";
    }
    pauseScreen();
}
void searchTeacher() {
    header("SEARCH TEACHER");
    char id[15];
    if (!readField("Teacher ID: ", id, 15))
        return;
    int index = findTeacher(id);
    if (index == -1) {
        cout << "Teacher not found.\n";
    } else {
        cout << "Name: " << teachers[index].name << "\n";
        cout << "Department: " << teachers[index].department << "\n";
        cout << "Subject: " << teachers[index].subject << "\n";
        cout << "Section: " << teachers[index].section << "\n";
        cout <<"password: "<<teachers[index].password<<"\n";
    }
    pauseScreen();
}
void updateTeacher() {
    header("UPDATE TEACHER");
    char id[15];
    if (!readField("Teacher ID: ", id, 15))
        return;
    int index = findTeacher(id);
    if (index == -1) {
        cout << "Teacher not found.\n";
        pauseScreen();
        return;
    }
    if (!confirm("Update this teacher?"))
        return;
    Teacher temp = teachers[index];
    if (!readField("New Name: ", temp.name, 50) ||
        !readField("New Department: ", temp.department, 40) ||
        !readField("New Subject: ", temp.subject, 40) ||
        !readField("New Section: ", temp.section, 10)) {
        cancelled();
        return;
    }
    if (confirm("Change the password too?") &&
        !readField("New Password: ", temp.password, 30)) {
        cancelled();
        return;
    }
    teachers[index] = temp;
    saveAll();
    cout << "Teacher updated successfully.\n";
    pauseScreen();
}
void deleteTeacher() {
    header("DELETE TEACHER");
    char id[15];
    if (!readField("Teacher ID: ", id, 15))
        return;
    int index = findTeacher(id);
    if (index == -1) {
        cout << "Teacher not found.\n";
        pauseScreen();
        return;
    }
    for (int i = 0; i < examCount; i++) {
        if (strcmp(exams[i].teacherId, id) == 0) {
            cout << "This teacher still has exams. Delete them first.\n";
            pauseScreen();
            return;
        }
    }
    if (confirm("Are you sure you want to delete this teacher?")) {
        for (int i = index; i < teacherCount - 1; i++)
            teachers[i] = teachers[i + 1];
        teacherCount--;
        saveAll();
        cout << "Teacher deleted.\n";
    }
    pauseScreen();
}
void teacherManagement() {
    int choice;
    do {
        header("TEACHER MANAGEMENT");
        cout << "1. Register Teacher\n";
        cout << "2. Display Teachers\n";
        cout << "3. Search Teacher\n";
        cout << "4. Update Teacher\n";
        cout << "5. Delete Teacher\n";
        cout << "0. Back\n\n";
        choice = readNumber("Choose option: ", 0, 5);
        switch (choice) {
            case 1: registerTeacher(); break;
            case 2: displayTeachers(); break;
            case 3: searchTeacher(); break;
            case 4: updateTeacher(); break;
            case 5: deleteTeacher(); break;
        }
    } while (choice != 0);
}
// ==========================================
//             COURSE MANAGEMENT
// ==========================================
void addCourse() {
    header("ADD COURSE");
    if (courseCount >= MAX_COURSES) {
        cout << "Course storage is full.\n";
        pauseScreen();
        return;
    }
    Course temp = {};
    if (!readField("Course Code: ", temp.code, 15))
        return;
    if (findCourse(temp.code) != -1) {
        cout << "Course code already exists.\n";
        pauseScreen();
        return;
    }
    if (!readField("Course Name: ", temp.name, 50) ||
        !readNumberField("Credit Hours: ", 1, 10, temp.credit)) {
        cancelled();
        return;
    }
    if (confirm("Save this course?")) {
        courses[courseCount++] = temp;
        saveAll();
        cout << "Course added successfully.\n";
    }
    pauseScreen();
}
void listCourses() {
    if (courseCount == 0)
        cout << "No courses available.\n";
    for (int i = 0; i < courseCount; i++) {
        cout << "\nCode: " << courses[i].code << "\n";
        cout << "Name: " << courses[i].name << "\n";
        cout << "Credit Hours: " << courses[i].credit << "\n";
    }
}
void displayCourses() {
    header("COURSE LIST");
    listCourses();
    pauseScreen();
}
void updateCourse() {
    header("UPDATE COURSE");
    char code[15];
    if (!readField("Course Code: ", code, 15))
        return;
    int index = findCourse(code);
    if (index == -1) {
        cout << "Course not found.\n";
        pauseScreen();
        return;
    }
    Course temp = courses[index];
    if (!readField("New Course Name: ", temp.name, 50) ||
        !readNumberField("New Credit Hours: ", 1, 10, temp.credit)) {
        cancelled();
        return;
    }
    if (confirm("Save the changes?")) {
        courses[index] = temp;
        saveAll();
        cout << "Course updated.\n";
    }
    pauseScreen();
}
void deleteCourse() {
    header("DELETE COURSE");
    char code[15];
    if (!readField("Course Code: ", code, 15))
        return;
    int index = findCourse(code);
    if (index == -1) {
        cout << "Course not found.\n";
        pauseScreen();
        return;
    }
    for (int i = 0; i < examCount; i++) {
        if (strcmp(exams[i].courseCode, code) == 0) {
            cout << "Some exams use this course. Delete them first.\n";
            pauseScreen();
            return;
        }
    }
    if (confirm("Delete this course?")) {
        for (int i = index; i < courseCount - 1; i++)
            courses[i] = courses[i + 1];
        courseCount--;
        saveAll();
        cout << "Course deleted.\n";
    }
    pauseScreen();
}
void courseManagement() {
    int choice;
    do {
        header("COURSE MANAGEMENT");
        cout << "1. Add Course\n";
        cout << "2. Display Courses\n";
        cout << "3. Update Course\n";
        cout << "4. Delete Course\n";
        cout << "0. Back\n\n";
        choice = readNumber("Choose option: ", 0, 4);
        switch (choice) {
            case 1: addCourse(); break;
            case 2: displayCourses(); break;
            case 3: updateCourse(); break;
            case 4: deleteCourse(); break;
        }
    } while (choice != 0);
}
// ==========================================
//             EXAM MANAGEMENT
// ==========================================
void createExam(int t) {
    header("CREATE EXAM");
    if (examCount >= MAX_EXAMS) {
        cout << "Exam storage is full.\n";
        pauseScreen();
        return;
    }
    if (courseCount == 0) {
        cout << "Please ask the administrator to register a course first.\n";
        pauseScreen();
        return;
    }
    Exam temp = {};
    if (!readField("Exam ID: ", temp.id, 15))
        return;
    if (findExam(temp.id) != -1) {
        cout << "Exam ID already exists.\n";
        pauseScreen();
        return;
    }
    if (!readField("Exam Title: ", temp.title, 50)) {
        cancelled();
        return;
    }
    listCourses();
    if (!readField("\nEnter Course Code: ", temp.courseCode, 15)) {
        cancelled();
        return;
    }
    if (findCourse(temp.courseCode) == -1) {
        cout << "Course not found.\n";
        pauseScreen();
        return;
    }
    strcpy(temp.teacherId, teachers[t].id);
    if (confirm("Create this exam?")) {
        exams[examCount++] = temp;
        saveAll();
        cout << "Exam created successfully.\n";
    }
    pauseScreen();
}
void displayExams(int t) {
    header("MY EXAMS");
    bool found = false;
    for (int i = 0; i < examCount; i++) {
        if (strcmp(exams[i].teacherId, teachers[t].id) == 0) {
            cout << "\nExam ID: " << exams[i].id << "\n";
            cout << "Title: " << exams[i].title << "\n";
            cout << "Course: " << exams[i].courseCode << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "You have not created any exams yet.\n";
    pauseScreen();
}
void deleteExam(int t) {
    header("DELETE EXAM");
    char id[15];
    if (!readField("Exam ID: ", id, 15))
        return;
    int index = findOwnExam(id, t);
    if (index == -1) {
        cout << "Exam not found or you do not own this exam.\n";
        pauseScreen();
        return;
    }
    if (confirm("Delete this exam, its questions and results?")) {
        for (int i = index; i < examCount - 1; i++)
            exams[i] = exams[i + 1];
        examCount--;
        int k = 0;
        for (int i = 0; i < questionCount; i++)
            if (strcmp(questions[i].examId, id) != 0)
                questions[k++] = questions[i];
        questionCount = k;
        removeExamResults(id);
        saveAll();
        cout << "Exam deleted.\n";
    }
    pauseScreen();
}
// ==========================================
//             QUESTION MANAGEMENT
// ==========================================
void addQuestion(int t) {
    header("ADD QUESTION");
    if (questionCount >= MAX_QUESTIONS) {
        cout << "Question storage is full.\n";
        pauseScreen();
        return;
    }
    char id[15];
    if (!readField("Enter Exam ID: ", id, 15))
        return;
    if (findOwnExam(id, t) == -1) {
        cout << "Exam not found or you do not own this exam.\n";
        pauseScreen();
        return;
    }
    Question temp = {};
    strcpy(temp.examId, id);
    cout << "\n1. Multiple Choice\n";
    cout << "2. True/False\n";
    if (!readNumberField("Question type: ", 1, 2, temp.type) ||
        !readField("Enter question: ", temp.question, 200)) {
        cancelled();
        return;
    }
    if (temp.type == 1) {
        if (!readField("Option A: ", temp.A, 100) ||
            !readField("Option B: ", temp.B, 100) ||
            !readField("Option C: ", temp.C, 100) ||
            !readField("Option D: ", temp.D, 100)) {
            cancelled();
            return;
        }
        temp.answer = readChoice("Correct answer (A/B/C/D): ", "ABCD");
    } else {
        strcpy(temp.A, "True");
        strcpy(temp.B, "False");
        temp.answer = readChoice("Correct answer (T/F): ", "TF");
    }
    if (confirm("Save this question?")) {
        questions[questionCount++] = temp;
        saveAll();
        cout << "Question added successfully.\n";
    }
    pauseScreen();
}
void printQuestion(int i, int number) {
    cout << "\nQuestion " << number << ": " << questions[i].question << "\n";
    if (questions[i].type == 1) {
        cout << "A. " << questions[i].A << "\n";
        cout << "B. " << questions[i].B << "\n";
        cout << "C. " << questions[i].C << "\n";
        cout << "D. " << questions[i].D << "\n";
    } else {
        cout << "T. True\nF. False\n";
    }
}
void displayQuestions(int t) {
    header("MY EXAM QUESTIONS");
    char id[15];
    if (!readField("Enter Exam ID: ", id, 15))
        return;
    if (findOwnExam(id, t) == -1) {
        cout << "Exam not found or access denied.\n";
        pauseScreen();
        return;
    }
    int number = 0;
    for (int i = 0; i < questionCount; i++)
        if (strcmp(questions[i].examId, id) == 0)
            printQuestion(i, ++number);
    if (number == 0)
        cout << "No questions added to this exam.\n";
    pauseScreen();
}
void deleteQuestion(int t) {
    header("DELETE QUESTION");
    char id[15];
    if (!readField("Exam ID: ", id, 15))
        return;
    if (findOwnExam(id, t) == -1) {
        cout << "Exam not found or access denied.\n";
        pauseScreen();
        return;
    }
    int position[MAX_QUESTIONS];    // where each question is stored
    int number = 0;
    for (int i = 0; i < questionCount; i++) {
        if (strcmp(questions[i].examId, id) == 0) {
            position[number++] = i;
            cout << number << ". " << questions[i].question << "\n";
        }
    }
    if (number == 0) {
        cout << "No questions available.\n";
        pauseScreen();
        return;
    }
    int selected;
    if (!readNumberField("Question number to delete: ", 1, number, selected))
        return;
    if (confirm("Delete this question?")) {
        for (int i = position[selected - 1]; i < questionCount - 1; i++)
            questions[i] = questions[i + 1];
        questionCount--;
        saveAll();
        cout << "Question deleted.\n";
    }
    pauseScreen();
}
// ==========================================
//              TAKE EXAM
// ==========================================
void takeExam(int s) {
    header("AVAILABLE EXAMS");
    if (examCount == 0) {
        cout << "No exams available.\n";
        pauseScreen();
        return;
    }
    for (int i = 0; i < examCount; i++) {
        cout << "\nExam ID: " << exams[i].id;
        cout << "\nTitle: " << exams[i].title;
        cout << "\nCourse: " << exams[i].courseCode << "\n";
    }
    char id[15];
    if (!readField("\nEnter Exam ID to take: ", id, 15))
        return;
    int e = findExam(id);
    if (e == -1) {
        cout << "Exam not found.\n";
        pauseScreen();
        return;
    }
    for (int i = 0; i < resultCount; i++) {
        if (strcmp(results[i].studentId, students[s].id) == 0 &&
            strcmp(results[i].examId, id) == 0) {
            cout << "You have already taken this exam.\n";
            pauseScreen();
            return;
        }
    }
    int total = 0;
    for (int i = 0; i < questionCount; i++)
        if (strcmp(questions[i].examId, id) == 0)
            total++;
    if (total == 0) {
        cout << "This exam has no questions yet.\n";
        pauseScreen();
        return;
    }
    if (resultCount >= MAX_RESULTS) {
        cout << "Result storage is full.\n";
        pauseScreen();
        return;
    }
    cout << "\nWarning: once started, you cannot take it again.\n";

    if (!confirm("Are you ready to start this exam?")) {
        cout << "Exam cancelled.\n";
        pauseScreen();
        return;
    }
    // Save the attempt first, so closing the program does not allow a retake
    int r = resultCount++;
    strcpy(results[r].studentId, students[s].id);
    strcpy(results[r].examId, id);
    results[r].score = 0;
    results[r].total = total;
    saveAll();
    header("EXAM IN PROGRESS");
    cout << "Exam: " << exams[e].title << "\n";
    cout << "Total questions: " << total << "\n";
    int number = 0;
    for (int i = 0; i < questionCount; i++) {
        if (strcmp(questions[i].examId, id) != 0)
            continue;
        printQuestion(i, ++number);
        char answer;
        if (questions[i].type == 1)
            answer = readChoice("Your answer (A/B/C/D): ", "ABCD");
        else
            answer = readChoice("Your answer (T/F): ", "TF");
        if (answer == questions[i].answer) {
            results[r].score++;
            saveAll();
        }
    }
    header("EXAM COMPLETED");
    cout << "Student: " << students[s].name << "\n";
    cout << "Exam: " << exams[e].title << "\n";
    cout << "Correct answers: " << results[r].score << "\n";
    cout << "Total questions: " << total << "\n";
    cout << "Percentage: " << (results[r].score * 100.0 / total) << "%\n";
    cout << "\nYour result has been saved.\n";
    pauseScreen();
}
// ==========================================
//                RESULTS
// ==========================================
void viewMyResults(int s) {
    header("MY EXAM RESULTS");
    bool found = false;
    for (int i = 0; i < resultCount; i++) {
        if (strcmp(results[i].studentId, students[s].id) == 0) {
            cout << "\nExam ID: " << results[i].examId << "\n";
            cout << "Score: " << results[i].score
                 << "/" << results[i].total << "\n";
            if (results[i].total > 0)
                cout << "Percentage: "
                     << results[i].score * 100.0 / results[i].total << "%\n";
            found = true;
        }
    }
    if (!found)
        cout << "You have no exam results yet.\n";
    pauseScreen();
}
void viewTeacherResults(int t) {
    header("MY STUDENTS' RESULTS");
    bool found = false;
    for (int i = 0; i < resultCount; i++) {
        int e = findOwnExam(results[i].examId, t);
        if (e == -1)
            continue;
        cout << "\nExam: " << exams[e].title << "\n";
        cout << "Student ID: " << results[i].studentId << "\n";
        int s = findStudent(results[i].studentId);
        if (s != -1)
            cout << "Name: " << students[s].name << "\n";
        cout << "Score: " << results[i].score
             << "/" << results[i].total << "\n";
        found = true;
    }
    if (!found)
        cout << "No results available for your exams.\n";
    pauseScreen();
}
// ==========================================
//                  MENUS
// ==========================================
void systemReport() {
    header("SYSTEM REPORT");
    cout << "Total Students : " << studentCount << "\n";
    cout << "Total Teachers : " << teacherCount << "\n";
    cout << "Total Courses  : " << courseCount << "\n";
    cout << "Total Exams    : " << examCount << "\n";
    cout << "Total Questions: " << questionCount << "\n";
    cout << "Total Results  : " << resultCount << "\n";
    pauseScreen();
}
void adminMenu() {
    int choice;
    do {
        header("ADMINISTRATOR MENU");
        cout << "1. Student Management\n";
        cout << "2. Teacher Management\n";
        cout << "3. Course Management\n";
        cout << "4. Display System Report\n";
        cout << "0. Logout\n\n";
        choice = readNumber("Choose option: ", 0, 4);
        switch (choice) {
            case 1: studentManagement(); break;
            case 2: teacherManagement(); break;
            case 3: courseManagement(); break;
            case 4: systemReport(); break;
        }
    } while (choice != 0);
}
void teacherMenu(int t) {
    int choice;
    do {
        header("TEACHER MENU");
        cout << "Teacher: " << teachers[t].name << "\n\n";
        cout << "1. Create Examination\n";
        cout << "2. Display My Exams\n";
        cout << "3. Delete My Exam\n";
        cout << "4. Add Question\n";
        cout << "5. Display Exam Questions\n";
        cout << "6. Delete Question\n";
        cout << "7. View My Students' Results\n";
        cout << "0. Logout\n\n";
        choice = readNumber("Choose option: ", 0, 7);
        switch (choice) {
            case 1: createExam(t); break;
            case 2: displayExams(t); break;
            case 3: deleteExam(t); break;
            case 4: addQuestion(t); break;
            case 5: displayQuestions(t); break;
            case 6: deleteQuestion(t); break;
            case 7: viewTeacherResults(t); break;
        }
    } while (choice != 0);
}
void studentMenu(int s) {
    int choice;
    do {
        header("STUDENT MENU");
        cout << "Student: " << students[s].name << "\n\n";
        cout << "1. Take Examination\n";
        cout << "2. View My Results\n";
        cout << "0. Logout\n\n";
        choice = readNumber("Choose option: ", 0, 2);
        switch (choice) {
            case 1: takeExam(s); break;
            case 2: viewMyResults(s); break;
        }
    } while (choice != 0);
}
