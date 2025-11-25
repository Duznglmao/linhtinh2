#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_PRODUCTS 100

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status; 
} Product;

typedef struct {
    char productId[10];
    int quantity;
    char type; 
} Transaction;

Product products[MAX_PRODUCTS];
int productCount = 0;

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

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Danh sach san pham da day!\n");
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

    if (strlen(errors) > 0) {
        printf("\n=== LOI KHI THEM MOI ===\n");
        printf("%s", errors);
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

    char qtyLine[50];
    inputString("So luong moi (-1 de giu nguyen): ", qtyLine, sizeof(qtyLine), 1);
    if (strlen(qtyLine) > 0) {
        int qty;
        if (sscanf(qtyLine, "%d", &qty) == 1) {
            if (qty >= 0) {
                products[idx].qty = qty;
            } else if (qty != -1) {
                printf("So luong ton kho phai >= 0 hoac -1 de giu nguyen!\n");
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

int main() {
    int choice;
    do {
        mainMenu();
        choice = safeInput("Nhap lua chon: ", 1);

        switch (choice) {
        case 0:
            printf("\nCam on ban da su dung chuong trinh!\n");
            break;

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
                default:
                    printf("Lua chon khong hop le!\n");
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
                    printf("Chuc nang Nhap / Xuat kho chua duoc implement\n");
                    break;
                case 2:
                    printf("Chuc nang Lich su giao dich chua duoc implement\n");
                    break;
                default:
                    printf("Lua chon khong hop le!\n");
                }

            } while (sub != 0);
            break;
        }

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

