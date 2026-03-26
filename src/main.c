#include <stdio.h>

#include "../include/rentalManager.h"
#include "../include/carManager.h"
#include "../include/io_file.h"
#include "../include/inputFunction.h"
#include "../include/console.h"

// ===== MENU =====
static void showMenu()
{
    printf("\n========== CAR RENTAL MENU ==========\n");
    printf("1. Hien thi danh sach xe\n");
    printf("2. Them xe\n");
    printf("3. Sua xe\n");
    printf("4. Xoa xe\n");
    printf("5. Tim xe\n");
    printf("6. Sap xep xe theo nam\n"); // NEW
    printf("7. Menu quan ly khach hang thue xe\n"); // UPDATED
    printf("0. Thoat\n");
    printf("====================================\n");
}

int main()
{
    int count = 0;
    float price;

    carList cm;
    rentalList r_list;

    // init manager + load file
    if (cm_init(&cm) != 0)
    {
        printf("❌ Khoi tao CarManager that bai!\n");
        return 1;
    }

    if (rm_init(&r_list) != 0)
    {
        printf("❌ Khoi tao RentalManager that bai!\n");
        return 1;
    }

    int choice;
    do
    {
        showMenu();
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            clearScreen();
            displayCars(&cm);
            break;

        case 2:
            clearScreen();
            addCarInput(&cm);
            break;

        case 3:
            clearScreen();
            displayCars(&cm);

            char carID[10];
            printf("\nNhap ma xe can sua: ");
            scanf("%s", carID);
            updateCarInput(&cm, carID);
            break;

        case 4:
            clearScreen();
            deleteCar(&cm);
            break;

        case 5:
            clearScreen();
            printf("Nhap gia thue: ");
            scanf("%f", &price);
            searchCarByPrice(&cm, price);
            break;

        case 6:
        {
            clearScreen();
            int type;

            printf("===== SAP XEP XE THEO NAM =====\n");
            printf("1. Tang dan (cu -> moi)\n");
            printf("2. Giam dan (moi -> cu)\n");
            printf("Chon: ");
            scanf("%d", &type);

            if (type == 1)
                sortCarsByYear(cm.items, cm.count, 1);
            else if (type == 2)
                sortCarsByYear(cm.items, cm.count, 0);
            else
            {
                printf("❌ Lua chon khong hop le!\n");
                break;
            }

            printf("\nDanh sach sau khi sap xep:\n");
            displayCars(&cm);

            break;
        }

        case 7:
            clearScreen();
            managerCustomers(&r_list, &cm);
            break;

        case 0:
            clearScreen();
            file_saveCars(cm.items, cm.count);
            file_saveRentals(r_list.items, r_list.count);
            cm_free(&cm);
            rm_free(&r_list);
            printf("Thoat chuong trinh.\n");
            break;

        default:
            printf("❌ Lua chon khong hop le.\n");
        }

    } while (choice != 0);
    cm_free(&cm);
    return 0;
}