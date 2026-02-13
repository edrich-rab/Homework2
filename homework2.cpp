#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;

//https://github.com/edrich-rab/Homework2.git

struct student{
    int ID;
    string firstName;
    string lastName;
    float GPA;
};

student* create(){
    student* s = new student;

    cout << "Enter ID: ";
    cin >> s-> ID;

    cout << "Enter first name: ";
    cin >> s-> firstName;

     cout << "Enter last name: ";
    cin >> s-> lastName;

    cout << "Enter GPA: ";
    cin >> s-> GPA;

    return s;
}

void print(student** s, int numOfStudents){
    if(numOfStudents == 0){
        cout << "No students";
    }

    float totGPA = 0;

    for(int i = 0; i < numOfStudents; i++){
        cout << "ID: " << s[i]->ID << ", " 
        << "Name: " << s[i]->firstName << " " << s[i]->lastName
        << ", " << "GPA: " << s[i]->GPA << endl;

        totGPA += s[i]->GPA;
    }

    cout << "Number of students: " << numOfStudents << endl;
    cout << "Average GPA: " << totGPA / numOfStudents << endl;
}

void edit(student** s, int numOfStudents){
    int id;
    cout << "Enter student ID: "; 
    cin >> id;

    for(int i = 0; i < numOfStudents; i++){
        if(s[i]->ID == id){
            cout << "Enter new GPA: " << endl;
            cin >> s[i]->GPA;
            cout << "GPA updated.\n";
            return;  
        }
    }

    cout << "Invalid ID\n";
}

void save(student** s, int numOfStudents)
{
    // Sort students by GPA (largest to smallest)
    for(int i = 0; i < numOfStudents - 1; i++){
        for(int j = 0; j < numOfStudents - 1 - i; j++){
            if(s[j]->GPA < s[j+1]->GPA){
                student* temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }

    fstream file;
    file.open("students.txt", ios::out | ios::trunc);

    if(!file){
        cout << "Error opening file for writing.\n";
        return;
    }

    file << numOfStudents << endl;

    for(int i = 0; i < numOfStudents; i++){
        file << s[i]->ID << " "
             << s[i]->firstName << " "
             << s[i]->lastName << " "
             << s[i]->GPA << endl;
    }

    file.close();
}


void cleanup(student** classList, int count)
{
    for (int i = 0; i < count; i++)
    {
        delete classList[i];
    }
    delete[] classList;
}

void read(student**& classList, int& count){
    fstream file;
    file.open("students.txt", ios::in);

    if(!file){
        cout << "File not found.\n";
        return;
    }

    // If memory already exists, clean it first
    if(classList != nullptr){
        cleanup(classList, count);
    }

    // Read number of students
    file >> count;

    classList = new student*[count];

    for(int i = 0; i < count; i++){
        classList[i] = new student;

        file >> classList[i]->ID
             >> classList[i]->firstName
             >> classList[i]->lastName
             >> classList[i]->GPA;
    }

    file.close();

    cout << "Class record loaded successfully.\n";
}


int main(){
    student** classList = nullptr;
    int count = 0;
    char option;

    cout << "A.) Create new class record \n"
    << "B.) Load Class Record \n" 
    << "C.) Print Class Record \n"
    << "D.) Edit Student Record \n"
    << "M.) Display Menu \n"
    << "Q.) Exit \n";

     do
    {
        cout << "\nEnter choice: ";
        cin >> option;

        switch (option)
        {
            case 'A':
            {
                cout << "Enter number of students: ";
                cin >> count;

                classList = new student*[count];

                for (int i = 0; i < count; i++)
                {
                    cout << "\nStudent " << i + 1 << endl;
                    classList[i] = create();
                }
                break;
            }

            case 'B':
                save(classList, count);
                read(classList, count);
                //print(classList, count);
                break;

            case 'C':
                print(classList, count);
                break;

            case 'D':
                edit(classList, count);
                break;

            case 'M':
                cout << "A) Create New Class Record\n"
                     << "B) Load Class Record\n"
                     << "C) Print Class Record\n"
                     << "D) Edit Student Record\n"
                     << "M) Display Menu\n"
                     << "Q) Exit\n";
                break;

            case 'Q':
                save(classList, count);
                cleanup(classList, count);
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid option.\n";
        }

    } 
    while (option != 'Q');

        return 0;
    }
