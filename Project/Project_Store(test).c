#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#define MAX_PRODUCTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status; // 1 = Con su dung, 0 = Da khoa
} Product;

typedef struct {
    char productId[10];
    int quantity;
    char type; // 'I' = Nhap kho, 'O' = Xuat kho
    time_t timestamp;
} Transaction;

Product products[MAX_PRODUCTS];
int productCount = 0;
Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

// ===================== HAM HO TRO =====================
void toLowerCase(const char *src, char *dest) {
    int i = 0;
    while (src[i]) {
        dest[i] = tolower(src[i]);
        i++;
    }
    dest[i] = '\0';
}

int findProductIndex(const char *id) {
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, id) == 0) {
            return i;
        }
    }
    return -1;
}

int safeInput(const char *prompt, int allowZero) {
    char line[100];
    int x;

    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            continue;
        }

        if (line[0] == '\n') {
            printf("Khong duoc de trong! Vui long nhap lai.\n");
            continue;
        }

        if (sscanf(line, "%d", &x) != 1) {
            printf("Gia tri khong hop le! Vui long nhap lai.\n");
            continue;
        }

        if (x < 0) {
            printf("Gia tri khong hop le! Vui long nhap lai.\n");
            continue;
        }

        if (!allowZero && x == 0) {
            printf("Gia tri khong hop le! Vui long nhap lai.\n");
            continue;
        }

        return x;
    }
}

void inputString(const char *prompt, char *dest, int maxLen, int allowEmpty) {
    char line[256];
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            continue;
        }
        line[strcspn(line, "\n")] = 0;

        if (!allowEmpty && strlen(line) == 0) {
            printf("Khong duoc de trong!\n");
            continue;
        }

        strncpy(dest, line, maxLen - 1);
        dest[maxLen - 1] = '\0';
        break;
    }
}

// ===================== CHUC NANG =====================
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Danh sach san pham da day!\n");
        printf("Them moi hang hoa that bai\n");
        return;
    }

    Product p;
    p.status = 1;
    char errors[300] = "";

    inputString("Nhap ma hang: ", p.productId, sizeof(p.productId), 0);

    if (findProductIndex(p.productId) != -1) {
        strcat(errors, "- Ma hang da ton tai trong he thong!\n");
    }

    inputString("Nhap ten hang hoa: ", p.name, sizeof(p.name), 0);
    inputString("Nhap don vi tinh: ", p.unit, sizeof(p.unit), 0);

    p.qty = safeInput("Nhap so luong ton kho: ", 1);

    // Khong can kiem tra p.qty < 0 vi safeInput() da dam bao >= 0

    if (strlen(errors) > 0) {
        printf("\n=== LOI KHI THEM MOI ===\n");
        printf("%s", errors);
        printf("Them moi hang hoa that bai\n");
        return;
    }

    products[productCount++] = p;
    printf("Them moi hang hoa thanh cong\n");
}

void updateProduct() {
    char id[10];
    inputString("Nhap ma hang can cap nhat: ", id, sizeof(id), 0);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
        return;
    }

    printf("Cap nhat thong tin cho san pham: %s\n", products[idx].name);

    char temp[50];
    inputString("Ten moi (Enter giu nguyen): ", temp, sizeof(temp), 1);
    if (strlen(temp) > 0) {
        strcpy(products[idx].name, temp);
    }

    inputString("Don vi moi (Enter giu nguyen): ", temp, sizeof(temp), 1);
    if (strlen(temp) > 0) {
        strcpy(products[idx].unit, temp);
    }

    // Sua logic cap nhat so luong
    char qtyLine[50];
    inputString("So luong moi (-1 de giu nguyen): ", qtyLine, sizeof(qtyLine), 1);
    if (strlen(qtyLine) > 0) {
        int qty;
        if (sscanf(qtyLine, "%d", &qty) == 1) {
            if (qty == -1) {
                // Giu nguyen, khong lam gi
            } else if (qty >= 0) {
                products[idx].qty = qty;
            } else {
                printf("\nSo luong ton kho phai >= 0 hoac -1 de giu nguyen!\n");
                return;
            }
        }
    }

    printf("Cap nhat hang hoa <%s> thanh cong\n", products[idx].productId);
}

void manageStatus() {
    char id[10];
    inputString("Nhap ma vat tu can doi trang thai: ", id, sizeof(id), 0);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
        return;
    }

    products[idx].status = 1 - products[idx].status;

    const char* status_text;
    if (products[idx].status == 1) {
        status_text = "Con su dung";
    } else {
        status_text = "Da khoa";
    }

    printf("Doi trang thai hang hoa <%s> thanh cong, trang thai moi: %s\n",
           products[idx].productId, status_text);
}

void searchProduct() {
    char keyword[50];
    inputString("Nhap ma vat tu hoac ten can tim kiem: ", keyword, sizeof(keyword), 0);

    char keywordLower[50];
    toLowerCase(keyword, keywordLower);

    int found = 0;
    printf("\n=== KET QUA TIM KIEM ===\n");

    for (int i = 0; i < productCount; i++) {
        int isMatch = 0;

        if (strcmp(products[i].productId, keyword) == 0) {
            isMatch = 1;
        } else {
            char nameLower[50];
            toLowerCase(products[i].name, nameLower);
            if (strstr(nameLower, keywordLower) != NULL) {
                isMatch = 1;
            }
        }

        if (isMatch) {
            found++;
            const char* status_text;
            if (products[i].status == 1) {
                status_text = "Con su dung";
            } else {
                status_text = "Da khoa";
            }

            printf("%d. ID: %-10s | Ten: %-20s | Don vi: %-8s | SL: %4d | Trang thai: %s\n",
                   found, products[i].productId, products[i].name,
                   products[i].unit, products[i].qty, status_text);
        }
    }

    if (found == 0) {
        printf("Khong tim thay thong tin nao phu hop voi tu khoa: \"%s\"\n", keyword);
    } else {
        printf("\nTim thay %d san pham.\n", found);
    }
}

// ===================== HIEN THI PHAN TRANG =====================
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
        if (end > productCount) {
            end = productCount;
        }

        printf("\n========================================== DANH SACH HANG HOA ==========================================\n");
        printf("%-5s | %-10s | %-25s | %-10s | %-10s | %-15s\n",
               "STT", "Ma hang", "Ten hang hoa", "Don vi", "So luong", "Trang thai");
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

        // SUA: In prompt truoc khi nhap
        char input[50];
        printf("Nhap page (0 de thoat, hien tai: %d): ", page);
        if (!fgets(input, sizeof(input), stdin)) {
            continue;
        }

        int newPage;
        if (sscanf(input, "%d", &newPage) != 1) {
            printf("Gia tri khong hop le!\n");
            sleep(1);
            continue;
        }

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

// ===================== SAP XEP =====================
void sortProducts() {
    if (productCount == 0) {
        printf("Danh sach hang hoa rong\n");
        return;
    }

    printf("\n=== SAP XEP DANH SACH ===\n");
    printf("1. Sap xep theo ten\n");
    printf("2. Sap xep theo so luong\n");

    int choice = safeInput("Lua chon cua ban: ", 0);

    if (choice == 1) {
        int i, j;
        for (i = 0; i < productCount - 1; i++) {
            for (j = 0; j < productCount - i - 1; j++) {
                char n1[50], n2[50];
                toLowerCase(products[j].name, n1);
                toLowerCase(products[j + 1].name, n2);
                if (strcmp(n1, n2) > 0) {
                    Product temp = products[j];
                    products[j] = products[j + 1];
                    products[j + 1] = temp;
                }
            }
        }
        printf("Da sap xep danh sach tang theo ten\n");
    } else if (choice == 2) {
        int i, j;
        for (i = 0; i < productCount - 1; i++) {
            for (j = 0; j < productCount - i - 1; j++) {
                if (products[j].qty > products[j + 1].qty) {
                    Product temp = products[j];
                    products[j] = products[j + 1];
                    products[j + 1] = temp;
                }
            }
        }
        printf("Da sap xep danh sach tang theo so luong\n");
    } else {
        printf("Lua chon khong hop le!\n");
        return;
    }

    sleep(1);
    displayProductsPaginated();
}

// ===================== NHAP / XUAT KHO =====================
void transactionInOut() {
    char id[10];
    inputString("Nhap ma vat tu can nhap/xuat: ", id, sizeof(id), 0);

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

    int type = safeInput("Lua chon: ", 0);
    if (type != 1 && type != 2) {
        printf("Lua chon khong hop le!\n");
        return;
    }

    int qty = safeInput("Nhap so luong: ", 0);
    if (type == 2 && qty > products[idx].qty) {
        printf("So luong xuat hang hoa <%s> vuot qua so luong hien co!\n", id);
        printf("Giao dich that bai, thong tin hang hoa khong thay doi\n");
        return;
    }

    if (transactionCount < MAX_TRANSACTIONS) {
        strcpy(transactions[transactionCount].productId, id);
        transactions[transactionCount].quantity = qty;
        if (type == 1) {
            transactions[transactionCount].type = 'I';
        } else {
            transactions[transactionCount].type = 'O';
        }
        transactions[transactionCount].timestamp = time(NULL);
        transactionCount++;
    }

    if (type == 1) {
        products[idx].qty += qty;
        printf("Nhap hang hoa <%s> thanh cong\n", id);
    } else {
        products[idx].qty -= qty;
        printf("Xuat hang hoa <%s> thanh cong\n", id);
    }
}

// ===================== LICH SU GIAO DICH =====================
void transactionHistory() {
    char id[10];
    inputString("Nhap ma hang hoa (productId): ", id, sizeof(id), 0);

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
                   found + 1, timeStr, type_text, transactions[i].quantity);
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
}

void secondMenu() {
    printf("\n============= QUAN LY GIAO DICH ==============\n");
    printf("|| 1. Nhap / Xuat kho                        ||\n");
    printf("|| 2. Lich su giao dich                      ||\n");
    printf("|| 0. Quay lai                               ||\n");
    printf("-----------------------------------------------\n");
}

// ===================== MAIN =====================
int main() {
    int choice;

    do {  // vong lap chinh main su dung do..while
        mainMenu();
        choice = safeInput("Nhap lua chon: ", 1);

        switch (choice) {
        case 0:
            printf("\nCam on ban da su dung chuong trinh!\n");
            sleep(1);
            printf("Chuc mot ngay tot lanh!\n");
            break;  // thoat vong lap do..while

        case 1: {
            int sub;
            do {
                firstMenu();
                sub = safeInput("Chon: ", 1);

                switch (sub) {
                case 0:
                    printf("Da quay lai menu chinh.\n");
                    break;
                case 1:
                    addProduct();
                    break;
                case 2:
                    updateProduct();
                    break;
                case 3:
                    manageStatus();
                    break;
                case 4:
                    searchProduct();
                    break;
                case 5:
                    displayProductsPaginated();
                    break;
                case 6:
                    sortProducts();
                    break;
                default:
                    printf("Lua chon khong hop le!\n");
                }

                if (sub >= 1 && sub <= 6) {
                    sleep(1);
                }

            } while (sub != 0);
            break;
        }

        case 2: {
            int sub;
            do {
                secondMenu();
                sub = safeInput("Chon: ", 1);

                switch (sub) {
                case 0:
                    printf("Da quay lai menu chinh.\n");
                    break;
                case 1:
                    transactionInOut();
                    break;
                case 2:
                    transactionHistory();
                    break;
                default:
                    printf("Lua chon khong hop le!\n");
                }

                if (sub >= 1 && sub <= 2) {
                    sleep(1);
                }

            } while (sub != 0);
            break;
        }

        default:
            printf("Lua chon khong hop le!\n");
            sleep(1);
        }

    } while (choice != 0); // dieu kien thoat

    return 0;
}
