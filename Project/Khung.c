#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;        
    int status;     
} Product;

typedef struct {
    char transId[20];
    char productId[10];
    char type[5];   
    char date[15];
} Transaction;

void Showmenu() {
    printf("\n===============MENU===============\n");
    printf("1. Them ma hang moi\n");
    printf("2. Cap nhat thong tin\n");
    printf("3. Quan ly trang thai (Khoa/Xoa)\n");
    printf("4. Tra cuu (Tim kiem)\n");
    printf("5. Danh sach (Phan trang)\n");
    printf("6. Sap xep danh sach\n");
    printf("7. Giao dich xuat/nhap hang hoa\n");
    printf("8. Lich su xuat nhap\n");
    printf("0. Thoat chuong trinh\n");
    printf("-----------------------------------\n");
    printf("Nhap lua chon cua ban: ");
}

int main () {
    int choice = 0;
    do {
        Showmenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                break;
            }
            case 2: {
                break;
            }
            case 3: {
                break;
            }
            case 4: {
                break;
            }
            case 5: {
                break;
            }
            case 6: {
                break;
            }
            case 7: {
                break;
            }
            case 8: {
                break;
            }
            case 0: {
                printf("Cam on da su dung!\n");
                exit(0);
            }
            default: 
            printf("Lua chon khong hop le, vui long chon lai\n");
        }
    } while (choice != 0);

    return 0;
}