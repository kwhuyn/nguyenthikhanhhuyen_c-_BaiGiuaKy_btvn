#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Student {
public:
    int id;
    string name;
    float score;

    Student(int studentId, string studentName, float studentScore) {
        id = studentId;
        name = studentName;
        score = studentScore;
    }

    Student() : id(0), name(""), score(0.0) {}

    void printInfo() const {
        cout << "ID: " << id << " - Ten: " << name << " - Diem: " << score << endl;
    }
};

void clearInputBuffer() {
    cin.clear(); 
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
}

int main() {
    const int MAX_STUDENTS = 100;
    Student studentList[MAX_STUDENTS]; 
    int count = 0; 
    int nextId = 1001; 
    int choice;

    do {
        cout << "\n----- MENU -----" << endl;
        cout << "1. Them sinh vien" << endl;
        cout << "2. Hien thi danh sach" << endl;
        cout << "3. Cap nhat diem" << endl;
        cout << "4. Xoa sinh vien" << endl;
        cout << "5. Thoat" << endl;
        cout << "----------------" << endl;
        cout << "Nhap lua chon cua ban: ";
        
        if (!(cin >> choice)) {
            cout << "Lua chon khong hop le. Vui long nhap so tu 1 den 5." << endl;
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                if (count >= MAX_STUDENTS) {
                    cout << "Danh sach day, khong the them sinh vien moi." << endl;
                    break;
                }

                string name;
                float score;

                cout << "Nhap ten sinh vien: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                getline(cin, name);

                cout << "Nhap diem trung binh: ";
                while (!(cin >> score)) {
                    cout << "Diem khong hop le. Vui long nhap lai (vi du: 8.5): ";
                    clearInputBuffer();
                }

                studentList[count] = Student(nextId, name, score); 
                count++;
                nextId++;

                cout << "Da them sinh vien ID " << nextId - 1 << " thanh cong." << endl;
                break;
            }
            case 2: {
                if (count == 0) {
                    cout << "Danh sach sinh vien rong." << endl;
                } else {
                    cout << "\n--- DANH SACH SINH VIEN ---" << endl;
                    for (int i = 0; i < count; ++i) {
                        studentList[i].printInfo();
                    }
                    cout << "-----------------------------" << endl;
                }
                break;
            }
            case 3: {
                int searchId;
                cout << "Nhap ma sinh vien can cap nhat diem: ";
                if (!(cin >> searchId)) {
                    cout << "Ma sinh vien khong hop le." << endl;
                    clearInputBuffer();
                    break;
                }

                bool found = false;
                for (int i = 0; i < count; ++i) {
                    if (studentList[i].id == searchId) {
                        float newScore;
                        cout << "Tim thay sinh vien. Nhap diem moi: ";
                        while (!(cin >> newScore)) {
                            cout << "Diem khong hop le. Vui long nhap lai: ";
                            clearInputBuffer();
                        }
                        studentList[i].score = newScore;
                        cout << "Da cap nhat diem cho sinh vien ID " << searchId << "." << endl;
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Khong tim thay sinh vien co ma ID " << searchId << "." << endl;
                }
                break;
            }
            case 4: {
                int deleteId;
                cout << "Nhap ma sinh vien can xoa: ";
                 if (!(cin >> deleteId)) {
                    cout << "Ma sinh vien khong hop le." << endl;
                    clearInputBuffer();
                    break;
                }

                int foundIndex = -1;
                for (int i = 0; i < count; ++i) {
                    if (studentList[i].id == deleteId) {
                        foundIndex = i;
                        break;
                    }
                }

                if (foundIndex != -1) {
                    for (int i = foundIndex; i < count - 1; ++i) {
                        studentList[i] = studentList[i+1];
                    }
                    count--;
                    cout << "Da xoa sinh vien co ma ID " << deleteId << "." << endl;
                } else {
                    cout << "Khong tim thay sinh vien co ma ID " << deleteId << "." << endl;
                }
                break;
            }
            case 5: {
                cout << "Chuong trinh ket thuc. Tam biet!" << endl;
                break;
            }
            default: {
                cout << "Lua chon khong hop le. Vui long chon tu 1 den 5." << endl;
                break;
            }
        }
    } while (choice != 5);

    return 0;
}

