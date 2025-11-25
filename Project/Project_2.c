#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
} Product;

#define MAX_PRODUCTS 100
#define MAX_TRANSACTIONS 1000

Product products[MAX_PRODUCTS];
int productCount = 0;

// ===================== CẤU TRÚC GIAO DỊCH =====================
typedef struct {
    char productId[10];
    int quantity;
    char type;          // 'I' = Nhập kho, 'O' = Xuất kho
    time_t timestamp;
} Transaction;

Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

// ===================== CÁC HÀM HỖ TRỢ =====================
void toLowerCase(char *src, char *dest) {
    int i = 0;
    while (src[i]) {
        dest[i] = tolower(src[i]);
        i++;
    }
    dest[i] = '\0';
}

int findProductIndex(char *id) {
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, id) == 0) {
            return i;
        }
    }
    return -1;
}

// ===================== CASE 1: THÊM MỚI =====================
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Danh sach san pham da day!\n");
        printf("Them moi hang hoa that bai\n");
        return;
    }

    Product p;
    p.status = 1;  // Mặc định trạng thái = 1
    char errors[300] = "";

    printf("Nhap ma hang: ");
    fgets(p.productId, sizeof(p.productId), stdin);
    p.productId[strcspn(p.productId, "\n")] = 0;
    if (strlen(p.productId) == 0) strcat(errors, "-Ma hang khong duoc de trong!\n");

    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, p.productId) == 0) {
            strcat(errors, "- Ma hang da ton tai trong he thong!\n");
            break;
        }
    }

    printf("Nhap ten hang hoa: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;
    if (strlen(p.name) == 0) strcat(errors, "- Ten hang hoa khong duoc de trong!\n");

    printf("Nhap don vi tinh: ");
    fgets(p.unit, sizeof(p.unit), stdin);
    p.unit[strcspn(p.unit, "\n")] = 0;
    if (strlen(p.unit) == 0) strcat(errors, "- Don vi tinh khong duoc de trong!\n");

    printf("Nhap so luong ton kho: ");
    if (scanf("%d", &p.qty) != 1 || p.qty < 0) {
        strcat(errors, "- So luong ton kho phai la so nguyen khong am!\n");
        p.qty = 0;
    }
    while (getchar() != '\n');

    if (strlen(errors) > 0) {
        printf("\n=== LOI KHI THEM MOI ===\n");
        printf("%s", errors);
        printf("Them moi hang hoa that bai\n");
        return;
    }

    products[productCount++] = p;
    printf("Them moi hang hoa thanh cong\n");
}

// ===================== CASE 2: CẬP NHẬT =====================
void updateProduct() {
    char id[10];
    printf("Nhap ma hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
        return;
    }

    printf("Cap nhat thong tin cho san pham: %s\n", products[idx].name);
    char temp[100];
    char newName[50] = "";
    char newUnit[10] = "";
    int newQty = -1;

    printf("Ten moi (Enter giu nguyen): ");
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) strcpy(newName, temp);

    printf("Don vi moi (Enter giu nguyen): ");
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) strcpy(newUnit, temp);

    printf("So luong moi (-1 giu nguyen): ");
    if (scanf("%d", &newQty) != 1) newQty = -1;
    while (getchar() != '\n');

    if (newQty != -1 && newQty < 0) {
        printf("\nSo luong ton kho phai >= 0!\n");
        return;
    }

    if (strlen(newName) > 0) strcpy(products[idx].name, newName);
    if (strlen(newUnit) > 0) strcpy(products[idx].unit, newUnit);
    if (newQty >= 0) products[idx].qty = newQty;

    printf("Cap nhat hang hoa <%s> thanh cong\n", products[idx].productId);
}

// ===================== CASE 3: ĐỔI TRẠNG THÁI =====================
void manageStatus() {
    char id[10];
    printf("Nhap ma vat tu can doi trang thai: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
        return;
    }

    products[idx].status = 1 - products[idx].status;
    const char* tt;
    if (products[idx].status == 1) {
        tt = "Con su dung";
    } else {
        tt = "Da khoa";
    }
    printf("Doi trang thai hang hoa <%s> thanh cong, trang thai moi: %s\n", products[idx].productId, tt);
}

// ===================== CASE 4: TÌM KIẾM =====================
void searchProduct() {
    char keyword[50];
    printf("\nNhap ma vat tu hoac ten can tim kiem: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strlen(keyword) == 0) {
        printf("Ban chua nhap tu khoa tim kiem!\n");
        return;
    }

    char keywordLower[50];
    toLowerCase(keyword, keywordLower);

    int found = 0;
    printf("\n=== KET QUA TIM KIEM ===\n");

    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, keyword) == 0) {
            const char* status_text;
            if (products[i].status == 1) {
                status_text = "Con su dung";
            } else {
                status_text = "Da khoa";
            }
            printf("%d. ID: %-10s | Ten: %-20s | Don vi: %-8s | SL: %4d | Trang thai: %s\n",
                   ++found, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, status_text);
            continue;
        }

        char nameLower[50];
        toLowerCase(products[i].name, nameLower);
        if (strstr(nameLower, keywordLower) != NULL) {
            const char* status_text;
            if (products[i].status == 1) {
                status_text = "Con su dung";
            } else {
                status_text = "Da khoa";
            }
            printf("%d. ID: %-10s | Ten: %-20s | Don vi: %-8s | SL: %4d | Trang thai: %s\n",
                   ++found, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, status_text);
        }
    }

    if (found == 0) {
        printf("Khong tim thay thong tin nao phu hop voi tu khoa: \"%s\"\n", keyword);
    } else {
        printf("\nTim thay %d san pham.\n", found);
    }
}

// ===================== CASE 5: HIỂN THỊ PHÂN TRANG (ĐÃ SỬA) =====================
void displayProductsPaginated() {
    if (productCount == 0) {
        printf("Danh sach hang hoa rong\n");
        return;
    }

    const int itemPerPage = 10;
    int page = 1;

    while (1) {
        int start = (page - 1) * itemPerPage;
        int end = start + itemPerPage;
        if (end > productCount) end = productCount;

        printf("\n========================================== DANH SACH HANG HOA ==========================================\n");
        printf("%-5s | %-10s | %-25s | %-10s | %-10s | %-15s\n", "STT", "Ma hang", "Ten hang hoa", "Don vi", "So luong", "Trang thai");
        printf("-------------------------------------------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            const char* status_text;
            if (products[i].status == 1) {
                status_text = "Con su dung";
            } else {
                status_text = "Da khoa";
            }
            printf("%-5d | %-10s | %-25s | %-10s | %-10d | %-15s\n",
                   i + 1, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, status_text);
        }

        printf("-------------------------------------------------------------------------------------------------------\n");
        int totalPages = (productCount + itemPerPage - 1) / itemPerPage;
        printf("Trang %d | Tong so trang: %d | Tong vat tu: %d\n\n", page, totalPages, productCount);

        printf("Nhap page (0 de thoat, hien tai: %d): ", page);
        int newPage;
        if (scanf("%d", &newPage) != 1) {
            while (getchar() != '\n');
            printf("Ban nhap sai! Vui long nhap lai.\n");
            sleep(1);
            continue;
        }
        while (getchar() != '\n');

        // Thêm option thoát
        if (newPage == 0) {
            printf("Da thoat che do xem trang.\n");
            break;
        }

        if (newPage < 1) {
            printf("So trang phai >= 1!\n");
            sleep(1);
            continue;
        }

        if (newPage > totalPages) {
            printf("Chi co toi da %d trang!\n", totalPages);
            sleep(1);
            newPage = totalPages;
        }
        page = newPage;
    }
}

// ===================== CASE 6: SẮP XẾP =====================
void sortProducts() {
    if (productCount == 0) {
        printf("Danh sach hang hoa rong\n");
        return;
    }

    printf("\n=== SAP XEP DANH SACH ===\n");
    printf("1. Sap xep theo ten\n");
    printf("2. Sap xep theo so luong\n");
    printf("Lua chon cua ban: ");

    int choice;
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        while (getchar() != '\n');
        printf("Lua chon khong hop le!\n");
        sleep(1);
        return;
    }
    while (getchar() != '\n');

    if (choice == 1) {
        for (int i = 0; i < productCount - 1; i++) {
            for (int j = 0; j < productCount - i - 1; j++) {
                char n1[50], n2[50];
                toLowerCase(products[j].name, n1);
                toLowerCase(products[j + 1].name, n2);
                if (strcmp(n1, n2) > 0) {
                    Product t = products[j];
                    products[j] = products[j + 1];
                    products[j + 1] = t;
                }
            }
        }
        printf("Da sap xep danh sach tang theo ten\n");
    } else {
        for (int i = 0; i < productCount - 1; i++) {
            for (int j = 0; j < productCount - i - 1; j++) {
                if (products[j].qty > products[j + 1].qty) {
                    Product t = products[j];
                    products[j] = products[j + 1];
                    products[j + 1] = t;
                }
            }
        }
        printf("Da sap xep danh sach tang theo so luong\n");
    }

    sleep(1);
    displayProductsPaginated();
}

// ===================== CASE 7: NHẬP / XUẤT KHO (ĐÃ SỬA) =====================
void transactionInOut() {
    char id[10];
    printf("Nhap ma vat tu can nhap/xuat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("Vat tu <%s> khong ton tai trong danh sach\n", id);
        return;
    }

    if (products[idx].status == 0) {
        printf("Vat tu <%s> dang bi khoa, khong the thuc hien giao dich\n", id);
        return;
    }

    printf("Chon loai giao dich:\n");
    printf("1. Nhap kho\n");
    printf("2. Xuat kho\n");
    printf("Lua chon: ");
    int type;
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2)) {
        while (getchar() != '\n');
        printf("Lua chon khong hop le!\n");
        return;
    }
    while (getchar() != '\n');

    int qty;
    printf("Nhap so luong: ");
    if (scanf("%d", &qty) != 1 || qty <= 0) {
        while (getchar() != '\n');
        printf("So luong phai la so nguyen duong!\n");
        return;
    }
    while (getchar() != '\n');

    if (type == 2 && qty > products[idx].qty) {
        printf("So luong xuat hang hoa <%s> vuot qua so luong hien co!\n", id);
        printf("Giao dich that bai, thong tin hang hoa khong thay doi\n");
        return;
    }

    // Ghi giao dịch
    strcpy(transactions[transactionCount].productId, id);
    transactions[transactionCount].quantity = qty;
    if (type == 1) {
        transactions[transactionCount].type = 'I';
    } else {
        transactions[transactionCount].type = 'O';
    }
    transactions[transactionCount].timestamp = time(NULL);
    transactionCount++;

    // Cập nhật tồn kho
    if (type == 1) {
        products[idx].qty += qty;
        printf("Nhap hang hoa <%s> thanh cong\n", id);
    } else {
        products[idx].qty -= qty;
        printf("Xuat hang hoa <%s> thanh cong\n", id);
    }
}

// ===================== CASE 8: LỊCH SỬ GIAO DỊCH =====================
void transactionHistory() {
    char id[10];
    printf("Nhap ma hang hoa (productId): ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int found = 0;
    printf("\n=== LICH SU GIAO DICH CUA HANG HOA <%s> ===\n", id);
    printf("%-4s | %-12s | %-8s | %-20s\n", "STT", "Thoi gian", "Loai", "So luong");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].productId, id) == 0) {
            char timeStr[30];
            const char* type_text;
            if (transactions[i].type == 'I') {
                type_text = "Nhap kho";
            } else {
                type_text = "Xuat kho";
            }
            strftime(timeStr, sizeof(timeStr), "%d/%m/%Y %H:%M", localtime(&transactions[i].timestamp));
            printf("%-4d | %-12s | %-8s | %d\n",
                   found + 1,
                   timeStr,
                   type_text,
                   transactions[i].quantity);
            found++;
        }
    }

    if (found == 0) {
        printf("Vat tu <%s> chua co giao dich nhap/xuat\n", id);
    } else {
        printf("\nTong cong: %d giao dich\n", found);
    }
}

// ===================== MENU =====================
void mainMenu() {
    printf("\n============== QUAN LY CUA HANG ===============\n");
    printf("||           1. Quan ly san pham             ||\n");
    printf("||           2. Quan ly giao dich            ||\n");
    printf("||           0. Thoat chuong trinh           ||\n");
    printf("-----------------------------------------------\n");
    printf("Nhap lua chon: ");
}

void firstMenu() {
    printf("\n============== QUAN LY SAN PHAM ===============\n");
    printf("|| 1. Them san pham moi                      ||\n");
    printf("|| 2. Cap nhat san pham                      ||\n");
    printf("|| 3. Doi trang thai (Khoa/Mo khoa)          ||\n");
    printf("|| 4. Tim kiem san pham                      ||\n");
    printf("|| 5. Hien thi danh sach (phan trang)        ||\n");
    printf("|| 6. Sap xep danh sach                      ||\n");
    printf("|| 0. Quay lai                               ||\n");
    printf("-----------------------------------------------\n");
    printf("Chon: ");
}

void secondMenu() {
    printf("\n============= QUAN LY GIAO DICH ==============\n");
    printf("|| 1. Nhap / Xuat kho                        ||\n");
    printf("|| 2. Lich su giao dich                      ||\n");
    printf("|| 0. Quay lai                               ||\n");
    printf("-----------------------------------------------\n");
    printf("Chon: ");
}

int safeInput() {
    int x;
    while (scanf("%d", &x) != 1) {
        printf("Nhap sai! Vui long nhap lai: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return x;
}

int main() {
    int choice;

    do {
        mainMenu();
        choice = safeInput();

        if (choice == 1) {
            int sub;
            do {
                firstMenu();
                sub = safeInput();
                switch (sub) {
                    case 1: addProduct(); break;
                    case 2: updateProduct(); break;
                    case 3: manageStatus(); break;
                    case 4: searchProduct(); break;
                    case 5: displayProductsPaginated(); break;
                    case 6: sortProducts(); break;
                    case 0: printf("Da quay lai menu chinh.\n"); break;
                    default: printf("Lua chon khong hop le!\n");
                }
                if (sub >= 1 && sub <= 6) sleep(1);
            } while (sub != 0);
        }
        else if (choice == 2) {
            int sub;
            do {
                secondMenu();
                sub = safeInput();
                switch (sub) {
                    case 1: transactionInOut(); break;
                    case 2: transactionHistory(); break;
                    case 0: printf("Da quay lai menu chinh.\n"); break;
                    default: printf("Lua chon khong hop le!\n");
                }
                if (sub != 0) sleep(1);
            } while (sub != 0);
        }
        else if (choice == 0) {
            printf("\nCam on ban da su dung chuong trinh!\n");
            printf("Chuc mot ngay tot lanh!\n");
        }
        else {
            printf("Lua chon khong hop le!\n"); sleep(1);
        }
    } while (choice != 0);

    return 0;
}