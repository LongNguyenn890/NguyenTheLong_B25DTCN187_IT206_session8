#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm đọc danh sách sinh viên từ file students.txt
int readFromFile(struct Student students[], int maxCount) {
    FILE *file = fopen("students.txt", "r");
    
    if (file == NULL) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }
    
    char line[200];
    int count = 0;
    int foundCSV = 0;
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        // Tìm phần CSV
        if (strstr(line, "--- Du lieu dang CSV ---") != NULL) {
            foundCSV = 1;
            // Bỏ qua dòng header "ID,Name,Age,GPA" nếu có
            if (fgets(line, sizeof(line), file) != NULL) {
                // Bỏ qua dòng header
            }
            continue;
        }
        
        // Nếu đã tìm thấy phần CSV, đọc dữ liệu
        if (foundCSV) {
            // Loại bỏ ký tự newline ở cuối dòng
            int len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            
            // Bỏ qua dòng trống
            if (strlen(line) == 0) {
                continue;
            }
            
            // Parse dòng CSV: ID,Name,Age,GPA
            int id;
            char name[50];
            int age;
            float gpa;
            
            if (sscanf(line, "%d,%49[^,],%d,%f", &id, name, &age, &gpa) == 4) {
                students[count].id = id;
                strcpy(students[count].name, name);
                students[count].age = age;
                students[count].gpa = gpa;
                count++;
            }
        }
    }
    
    fclose(file);
    return count;
}

// Hàm hiển thị menu
void displayMenu() {
    printf("\n========================================\n");
    printf("    QUAN LY SINH VIEN\n");
    printf("========================================\n");
    printf("1. Nhap sinh vien moi\n");
    printf("2. Hien thi danh sach sinh vien\n");
    printf("3. Luu danh sach vao file\n");
    printf("4. Doc danh sach tu file\n");
    printf("5. Tim kiem sinh vien theo ID\n");
    printf("6. Test tim kiem sinh vien\n");
    printf("7. Thoat\n");
    printf("========================================\n");
    printf("Chon chuc nang (1-7): ");
}

// Hàm nhập sinh viên mới
int inputStudents(struct Student students[], int maxCount) {
    int n;
    printf("\nNhap so luong sinh vien: ");
    scanf("%d", &n);
    
    if (n > maxCount) {
        printf("So luong vuot qua gioi han (%d sinh vien)! Chi nhap %d sinh vien.\n", maxCount, maxCount);
        n = maxCount;
    }
    
    printf("Nhap thong tin cho %d sinh vien:\n", n);
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        printf("Nhap ID: ");
        scanf("%d", &students[i].id);
        getchar(); // Xóa ký tự newline còn lại trong buffer
        
        printf("Nhap ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xóa ký tự newline ở cuối tên nếu có
        int len = strlen(students[i].name);
        if (len > 0 && students[i].name[len - 1] == '\n') {
            students[i].name[len - 1] = '\0';
        }
        
        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);
        
        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
    }
    
    printf("\nDa nhap thanh cong %d sinh vien!\n", n);
    return n;
}

// Hàm in danh sách sinh viên ra màn hình
void printStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("Danh sach sinh vien rong!\n");
        return;
    }
    
    // In tiêu đề bảng
    printf("\n");
    printf("+----+------------------+-----+-------+\n");
    printf("| ID |      Name        | Age |  GPA  |\n");
    printf("+----+------------------+-----+-------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-16s | %-3d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+----+------------------+-----+-------+\n");
    printf("\n");
}

/**
 * Tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong danh sách
 * @param searchId ID của sinh viên cần tìm
 * @return Chỉ số (index) của sinh viên trong mảng nếu tìm thấy, -1 nếu không tìm thấy
 * 
 * @note Hàm sẽ kiểm tra ID âm và trả về -1 nếu ID không hợp lệ
 * @note Hàm tìm kiếm tuyến tính qua toàn bộ danh sách
 * 
 * @example
 *   struct Student students[10];
 *   int index = searchStudentById(students, 5, 3);
 *   if (index != -1) {
 *       printf("Tim thay sinh vien: %s\n", students[index].name);
 *   }
 */
int searchStudentById(struct Student students[], int count, int searchId) {
    // Kiểm tra ID âm - không hợp lệ
    if (searchId < 0) {
        return -1;
    }
    
    // Tìm kiếm tuyến tính
    for (int i = 0; i < count; i++) {
        if (students[i].id == searchId) {
            return i; // Tìm thấy, trả về index
        }
    }
    
    return -1; // Không tìm thấy
}

// Hàm hiển thị thông tin một sinh viên
void displayStudent(struct Student student) {
    printf("\n=== THONG TIN SINH VIEN ===\n");
    printf("ID: %d\n", student.id);
    printf("Ten: %s\n", student.name);
    printf("Tuoi: %d\n", student.age);
    printf("GPA: %.2f\n", student.gpa);
    printf("===========================\n");
}

// Hàm test tìm kiếm sinh viên theo ID
void testSearchStudentById() {
    printf("\n=== TEST TIM KIEM SINH VIEN THEO ID ===\n");
    
    // Tạo dữ liệu test
    struct Student testStudents[5] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2},
        {5, "Pham Thi D", 22, 3.9},
        {10, "Hoang Van E", 20, 3.6}
    };
    int testCount = 5;
    
    printf("Danh sach sinh vien test:\n");
    printStudents(testStudents, testCount);
    
    // Test case 1: ID tồn tại
    printf("\n--- Test Case 1: ID ton tai (ID = 3) ---\n");
    int result1 = searchStudentById(testStudents, testCount, 3);
    if (result1 != -1) {
        printf("✓ PASS: Tim thay sinh vien tai vi tri %d\n", result1);
        displayStudent(testStudents[result1]);
    } else {
        printf("✗ FAIL: Khong tim thay sinh vien co ID = 3\n");
    }
    
    // Test case 2: ID không tồn tại
    printf("\n--- Test Case 2: ID khong ton tai (ID = 99) ---\n");
    int result2 = searchStudentById(testStudents, testCount, 99);
    if (result2 == -1) {
        printf("✓ PASS: Khong tim thay sinh vien (dung nhu mong doi)\n");
    } else {
        printf("✗ FAIL: Tim thay sinh vien khong ton tai tai vi tri %d\n", result2);
    }
    
    // Test case 3: ID âm
    printf("\n--- Test Case 3: ID am (ID = -5) ---\n");
    int result3 = searchStudentById(testStudents, testCount, -5);
    if (result3 == -1) {
        printf("✓ PASS: ID am khong hop le (dung nhu mong doi)\n");
    } else {
        printf("✗ FAIL: Tim thay sinh vien voi ID am tai vi tri %d\n", result3);
    }
    
    // Test case 4: ID = 0 (biên)
    printf("\n--- Test Case 4: ID = 0 (bien) ---\n");
    int result4 = searchStudentById(testStudents, testCount, 0);
    if (result4 == -1) {
        printf("✓ PASS: Khong tim thay sinh vien co ID = 0\n");
    } else {
        printf("✗ FAIL: Tim thay sinh vien voi ID = 0 tai vi tri %d\n", result4);
    }
    
    // Test case 5: ID tồn tại ở đầu danh sách
    printf("\n--- Test Case 5: ID ton tai o dau danh sach (ID = 1) ---\n");
    int result5 = searchStudentById(testStudents, testCount, 1);
    if (result5 == 0) {
        printf("✓ PASS: Tim thay sinh vien tai vi tri dau tien (0)\n");
        displayStudent(testStudents[result5]);
    } else {
        printf("✗ FAIL: Khong tim thay sinh vien co ID = 1\n");
    }
    
    // Test case 6: ID tồn tại ở cuối danh sách
    printf("\n--- Test Case 6: ID ton tai o cuoi danh sach (ID = 10) ---\n");
    int result6 = searchStudentById(testStudents, testCount, 10);
    if (result6 == 4) {
        printf("✓ PASS: Tim thay sinh vien tai vi tri cuoi cung (4)\n");
        displayStudent(testStudents[result6]);
    } else {
        printf("✗ FAIL: Khong tim thay sinh vien co ID = 10\n");
    }
    
    printf("\n=== KET THUC TEST ===\n");
}

// Hàm lưu toàn bộ danh sách sinh viên vào file students.txt
void savetofile(struct Student students[], int count) {
    FILE *file = fopen("students.txt", "w");
    
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi tiêu đề bảng
    fprintf(file, "+----+------------------+-----+-------+\n");
    fprintf(file, "| ID |      Name        | Age |  GPA  |\n");
    fprintf(file, "+----+------------------+-----+-------+\n");
    
    // Ghi thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        fprintf(file, "| %-2d | %-16s | %-3d | %5.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    // Ghi dòng kết thúc
    fprintf(file, "+----+------------------+-----+-------+\n");
    fprintf(file, "\n");
    
    // Ghi thêm định dạng CSV để dễ xử lý
    fprintf(file, "--- Du lieu dang CSV ---\n");
    fprintf(file, "ID,Name,Age,GPA\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d,%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    fclose(file);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

int main() {
    struct Student students[100];
    int count = 0;
    int choice;
    
    // Đọc dữ liệu từ file khi khởi động chương trình (nếu có)
    count = readFromFile(students, 100);
    if (count > 0) {
        printf("Da tai %d sinh vien tu file students.txt\n", count);
    }
    
    // Vòng lặp menu chính
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Xóa ký tự newline còn lại
        
        switch (choice) {
            case 1: {
                // Nhập sinh viên mới
                int n = inputStudents(students, 100);
                count = n; // Cập nhật số lượng
                break;
            }
            
            case 2: {
                // Hiển thị danh sách sinh viên
                if (count > 0) {
                    printf("\n=== DANH SACH SINH VIEN ===\n");
                    printStudents(students, count);
                } else {
                    printf("\nDanh sach sinh vien dang rong! Vui long nhap sinh vien truoc.\n");
                }
                break;
            }
            
            case 3: {
                // Lưu danh sách vào file
                if (count > 0) {
                    savetofile(students, count);
                } else {
                    printf("\nDanh sach sinh vien dang rong! Khong co gi de luu.\n");
                }
                break;
            }
            
            case 4: {
                // Đọc danh sách từ file
                printf("\n=== Doc danh sach tu file students.txt ===\n");
                count = readFromFile(students, 100);
                if (count > 0) {
                    printf("Da doc duoc %d sinh vien tu file:\n", count);
                    printStudents(students, count);
                } else {
                    printf("Khong co du lieu trong file hoac khong the doc file!\n");
                }
                break;
            }
            
            case 5: {
                // Tìm kiếm sinh viên theo ID
                if (count > 0) {
                    int searchId;
                    printf("\n=== TIM KIEM SINH VIEN THEO ID ===\n");
                    printf("Nhap ID can tim: ");
                    scanf("%d", &searchId);
                    getchar();
                    
                    int index = searchStudentById(students, count, searchId);
                    if (index != -1) {
                        printf("\nTim thay sinh vien!\n");
                        displayStudent(students[index]);
                    } else {
                        if (searchId < 0) {
                            printf("\nID khong hop le! ID phai la so duong.\n");
                        } else {
                            printf("\nKhong tim thay sinh vien co ID = %d\n", searchId);
                        }
                    }
                } else {
                    printf("\nDanh sach sinh vien dang rong! Vui long nhap hoac doc du lieu truoc.\n");
                }
                break;
            }
            
            case 6: {
                // Test tìm kiếm sinh viên
                testSearchStudentById();
                break;
            }
            
            case 7: {
                // Thoát chương trình
                printf("\nCam on ban da su dung chuong trinh! Hen gap lai!\n");
                return 0;
            }
            
            default: {
                printf("\nLua chon khong hop le! Vui long chon tu 1 den 7.\n");
                break;
            }
        }
        
        // Dừng màn hình trước khi hiển thị menu lại
        printf("\nNhan Enter de tiep tuc...");
        getchar();
    }
    
    return 0;
}


