#include <iostream>
#include <vector>
#include <string>

using namespace std;



int nextStudentID = 1;
int nextTestID = 1;
int nextTestResultID = 1;


class Student {
public:
    int ID;
    string name;
    string email;

    Student(const string& name, const string& email){
        this->ID = nextStudentID;
        this->name = name;
        this->email = email;

        nextStudentID++;
    }

    void display() const {
        cout
                << "student id = " << ID
                << ", name = " << name
                << ", email = " << email
                << endl;
    }

    void displayShort() const {
        cout
                << "s_id = " << ID
                << ", s_name = " << name
                << ", s_email = " << email
                << endl;
    }
};


class Course {
public:
    int ID;
    string courseName;
    string testName;
    string date;

    Course(const string& courseName, const string& testName, const string& date){
        this->ID = nextTestID;
        this->courseName = courseName;
        this->testName = testName;
        this->date = date;

        nextTestID++;
    }

    void display() const{
        cout
                << "test id = " << ID
                << ", course name = " << courseName
                << ", test name = " << testName
                << ", date = " << date
                << endl;
    }

    void displayShort() const{
        cout
                << "t_id = " << ID
                << ", c_name = " << courseName
                << ", t_name = " << testName
                << ", t_date = " << date
                << endl;
    }

};


class TestResult{
public:
    int ID; //not needed
    int studentID;
    string courseName;
    int courseID;
    string testName;
    int grade;

    TestResult(int studentID, string courseName, int courseID, string testName, int grade){
        this->ID = nextTestResultID;
        this->studentID = studentID;
        this->courseName = courseName;
        this->courseID = courseID;
        this->testName = testName;
        this->grade = grade;

        nextTestResultID++;

    }

    void display() const {
        cout
                << "student id = " << studentID
                << ", course name = " << courseName
                << ", test id = " << courseID
                << ", test name = " << testName
                << ", grade = " << grade
                << endl;
    }
    void displayShort() const {
        cout
                << ", s_ID = " << studentID
                << ", c_name = " << courseName
                << ", t_ID = " << courseID
                << ", t_name = " << testName
                << ", grade = " << grade
                << endl;
    }
};


class SchoolSystem {
public:
    vector<Student> students;
    vector<Course> courses;
    vector<TestResult> testResults;

public:

    void showAllStudents() const{
        for (const auto& student : students) {
            student.display();
        }
    }

    void showAllTests() const{


        for (const auto& test : courses) {
            test.display();
        }
    }

    void showAllTestResults() const{

        for (const auto& testResult : testResults) {
            testResult.display();
        }




    }

    void showAllStudentsShort() const{
        for (const auto& student : students) {
            student.displayShort();
        }
    }

    void showAllTestsShort() const{
        for (const auto& test : courses) {
            test.displayShort();
        }
    }

    void showAllTestResultsShort() const{
        for (const auto& testResult : testResults) {
            testResult.displayShort();
        }
    }

    void addStudent() {

        string name, email;
        cout << "Enter student name: " << endl;
        getline(cin, name);
        cout << "Enter student email: " << endl;
        getline(cin, email);

        students.push_back(Student(name, email));
    }

    void editStudent() {
        int studentIndex;
        string name, email;
        showAllStudentsShort();

        cout << "Pick a student to edit: \n" << endl;

        cin >> studentIndex;
        cin.ignore();

        if(studentIndex >= students.size()+1){
            return;
        }
        else if(studentIndex >=1){
            cout << "Enter new student name: " << endl;
            getline(cin, name);
            cout << "Enter new student email: " << endl;
            getline(cin, email);


            studentIndex -= 1;

            students[studentIndex].name = name;
            students[studentIndex].email = email;
        }
        else {
            cout << "invalid integer" << endl;
        }
        /*
        for (auto student = students.begin(); student != students.end(); student++) {
            if (student->ID == studentIndex) {
                student->name = name;
                student->email = email;
                break;
            }
        }
        */
    }

    void removeStudent() {

        int studentIndex;
        showAllStudentsShort();

        cout << "Enter student index to remove: \n" << endl;
        cin >> studentIndex;
        cin.ignore();

        studentIndex -= 1;

        if(studentIndex >= students.size()){
            return;
        }
        else if(studentIndex >=0){

            while (recursiveStudentDelete((students.begin()+studentIndex)->ID));

            students.erase(students.begin()+studentIndex);
        }


        /*
        for (auto i = students.begin(); i != students.end(); i++) {
            if (i->ID == studentID) {
                students.erase(i);
            }
        }
        */
    }

    void addTest() {

        string courseName, testName, date;
        cout << "Enter course name: " << endl;
        getline(cin, courseName);
        cout << "Enter test name: " << endl;
        getline(cin, testName);
        cout << "Enter date: " << endl;
        getline(cin, date);


        courses.push_back(Course(courseName, testName, date));
    }

    void editTest() {

        int testIndex;
        string courseName, testName, date;
        showAllTestsShort();
        cout << "Enter test ID to edit: " << endl;
        cin >> testIndex;
        cin.ignore();


        if(testIndex == courses.size() + 1){
            return;
        }
        else if(testIndex >=1){

            cout << "Enter new course name: " << endl;
            getline(cin, courseName);
            cout << "Enter new test name: " << endl;
            getline(cin, testName);
            cout << "Enter new date: " << endl;
            getline(cin, date);


            testIndex -= 1;
            courses[testIndex].courseName = courseName;
            courses[testIndex].testName = testName;
            courses[testIndex].date = date;
        }
        else {
            cout << "invalid integer" << endl;
        }



        /*
        for (auto test = courses.begin(); test != courses.end(); test++) {
            if (test->ID == testID) {
                test->courseName = courseName;
                test->testName = testName;
                test->date = dateTime;
                break;
            }
        }
        */
    }

    void removeTest() {

        int testIndex;
        showAllTestsShort();

        cout << "Enter test ID to remove: " << endl;
        cin >> testIndex;
        cin.ignore();

        if(testIndex == courses.size() + 1){
            return;
        }
        else if(testIndex >=1){
            testIndex -= 1;
            courses.erase(courses.begin() + testIndex);

        }

    }

    void addTestResult() {

        int studentIndex, testIndex, grade;
        showAllStudentsShort();
        cout << "Enter student Index: " << endl;
        cin >> studentIndex;
        cin.ignore();

        showAllTestsShort();
        cout << "Enter test Index: " << endl;
        cin >> testIndex;
        cin.ignore();
        cout << "Enter grade: " << endl;
        cin >> grade;
        cin.ignore();


        int studentID = students[studentIndex-1].ID;
        string courseName = courses[testIndex - 1].courseName;
        int courseID = courses[testIndex - 1].ID;
        string testName = courses[testIndex - 1].testName;


        testResults.push_back(TestResult(studentID, courseName, courseID, testName, grade));
    }

    void editTestResult() {

        int studentIndex, testIndex, grade;

        showAllStudentsShort();
        cout << "Enter student to edit: " << endl;
        cin >> studentIndex;
        cin.ignore();

        studentIndex -= 1;

        if(studentIndex >= students.size()){
            return;
        }
        else if(studentIndex >=0){

            showAllTestsShort();
            cout << "Enter testResult to edit: " << endl;
            cin >> testIndex;
            cin.ignore();

            testIndex -= 1;

            if(testIndex >= courses.size()){
                return;
            }
            else if(testIndex >=0){
                cout << "Enter new grade: " << endl;
                cin >> grade;
                cin.ignore();

                // look for already set grade for the student in the course
                for (TestResult &testResult : testResults) {
                    if (testResult.studentID == students[studentIndex].ID && testResult.courseID == courses[testIndex].ID){
                        testResult.grade = grade;
                        cout << "found grade to change" << endl;
                        return;
                    }
                }

                cout << "did not find grade to change" << endl;

                //set grade if not
                int studentID = students[studentIndex].ID;
                string courseName = courses[testIndex].courseName;
                int courseID = courses[testIndex].ID;
                string testName = courses[testIndex].testName;

                testResults.push_back(TestResult(studentID, courseName, courseID, testName, grade));

            }


        }
    }


    void removeTestResult() {

        int studentIndex, testIndex, testResultIDToDelete;

        showAllStudentsShort();
        cout << "Enter student to edit: " << endl;
        cin >> studentIndex;
        cin.ignore();

        studentIndex -= 1;

        if(studentIndex >= students.size()){
            return;
        }
        else if(studentIndex >=0){

            showAllTestsShort();
            cout << "Enter testResult to edit: " << endl;
            cin >> testIndex;
            cin.ignore();

            testIndex -= 1;

            if(testIndex >= courses.size()){
                return;
            }
            else if(testIndex >=0){

                // look for already set grade for the student in the course
                for (TestResult &testResult : testResults) {
                    if (testResult.studentID == students[studentIndex].ID && testResult.courseID == courses[testIndex].ID){
                        testResultIDToDelete = testResult.ID;
                        cout << "found grade to delete" << endl;

                        for (int i = 0; i < testResults.size(); ++i) {
                            if (testResults[i].ID == testResultIDToDelete) {
                                testResults.erase(testResults.begin()+i);
                            }
                        }
                        return;
                    }
                }


            }


        }
    }

    /*
    void removeTestResult() {

        int studentIndex, testIndex, testResultIDToDelete;

        showAllStudentsShort();
        cout << "Enter student to remove result from: " << endl;
        cin >> studentIndex;
        cin.ignore();

        studentIndex -= 1;

        if(studentIndex >= students.size()){
            return;
        }
        else if(studentIndex >=0){

            showAllTestsShort();
            cout << "Enter testResult to remove: " << endl;
            cin >> testIndex;
            cin.ignore();

            testIndex -= 1;

            if(testIndex >= courses.size()){
                return;
            }
            else if(testIndex >=0){

                // look for already set grade for the student in the course
                for (TestResult &testResult : testResults) {
                    if (testResult.studentID == students[studentIndex].ID && testResult.courseID == courses[testIndex].ID){

                        cout
                        << testResult.studentID
                        << students[studentIndex].ID
                        << testResult.courseID
                        << courses[testIndex].ID
                        << endl;

                        testResultIDToDelete = testResult.ID;
                        cout << "found grade to delete" << endl;

                        for (int i = 0; i < testResults.size(); ++i) {
                            if (testResults[i].ID == testResultIDToDelete) {
                                testResults.erase(testResults.begin()+i);
                                return;
                            }
                        }
                    }
                }
                cout << "did not find grade to delete" << endl;
            }
        }
    }
    */

    bool recursiveStudentDelete(int studentID){
        for (int i = 0; i < testResults.size(); ++i) {
            if (testResults[i].studentID == studentID) {
                testResults.erase(testResults.begin()+i);
                return true;
            }
        }
        return false;
    }



    void showAllInfo() const {

        cout << "Student details::\n" << endl;
        showAllStudents();

        cout << "\nTests:\n" << endl;
        showAllTests();

        cout << "\nTest Results:\n" << endl;
        showAllTestResults();
    }
};

int main() {
    SchoolSystem schoolSystem;
    int choice;

    do {
        /*
        cout << R"(
Please choose:

1. Add student
2. Edit student
3. Remove student

4. Add test
5. Edit test
6. Remove test

7. Add test result
8. Edit test result
9. Remove test result

10. Show all info
11. Exit
)" << endl;;
         */

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                schoolSystem.addStudent();
                break;
            }
            case 2: {

                schoolSystem.editStudent();
                break;
            }
            case 3: {

                schoolSystem.removeStudent();
                break;
            }
            case 4: {

                schoolSystem.addTest();
                break;
            }
            case 5: {

                schoolSystem.editTest();
                break;
            }
            case 6: {

                schoolSystem.removeTest();
                break;
            }
            case 7: {

                schoolSystem.addTestResult();
                break;
            }
            case 8: {

                schoolSystem.editTestResult();
                break;
            }
            case 9: {

                schoolSystem.removeTestResult();
                break;
            }
            case 10:
                schoolSystem.showAllInfo();
                break;
            case 11:
                cout << "Exiting the program.\n" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again.\n" << endl;
                break;
        }
    } while (choice != 11);
    return 0;
}
