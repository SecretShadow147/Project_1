#include <stdio.h>
#include <string.h>

#include "../include/console.h"
#include "../include/io_file.h"
#include "../include/rentalManager.h"
#include "../include/inputFunction.h"
#include "../include/carManager.h"

static void showCustomerMenu(void) {
	printf("\n====== MENU QUAN LY KHACH HANG THUE XE ======\n");
	printf("1. Hien thi danh sach khach hang\n");
	printf("2. Them thong tin thue\n");
	printf("3. Cap nhat thong tin khach hang\n");
	printf("4. Xoa thong tin thue\n");
	printf("5. Tra cuu lich su thue theo ten\n");
	printf("6. Sap xep theo gia thue\n"); // UPDATED
	printf("0. Quay lai menu chinh\n");
	printf("=============================================\n");
}

void managerCustomers(rentalList *r_list, carList *c_list) {
	int choice = -1;

	do {
		showCustomerMenu();
		printf("Nhap lua chon: ");

		if (scanf("%d", &choice) != 1) {
			int c;
			while ((c = getchar()) != '\n' && c != EOF);
			printf("Lua chon khong hop le. Vui long nhap so.\n");
			continue;
		}

		switch (choice) {
			case 1:
				clearScreen();
				displayRentals(r_list);
				break;

			case 2:
				clearScreen();
				addRentalInput(r_list, c_list);
				break;

			case 3:
				clearScreen();
				updateRentalInput(r_list, c_list);
				break;

			case 4:
				clearScreen();
				deleteRental(r_list);
				break;

			// case 5:
			// 	clearScreen();
			// 	char name[50];
			// 	printf("Nhap ten khach hang: ");
			// 	scanf(" %[^\n]", name); // đọc cả chuỗi có dấu cách
			// 	searchRentalByCustomerName(r_list, name);
			// 	break;

			case 6:
			{
				clearScreen();
				int type;

				printf("===== SAP XEP THEO GIA THUE =====\n");
				printf("1. Tang dan (thap -> cao)\n");
				printf("2. Giam dan (cao -> thap)\n");
				printf("Chon: ");
				scanf("%d", &type);

				if (type == 1)
					sortRentalsByPrice(r_list->items, r_list->count, 1);
				else if (type == 2)
					sortRentalsByPrice(r_list->items, r_list->count, 0);
				else {
					printf("Lua chon khong hop le!\n");
					break;
				}

				printf("\nDanh sach sau khi sap xep:\n");
				displayRentals(r_list);

				break;
			}

			case 0:
				clearScreen();
				break;

			default:
				printf("Lua chon khong hop le. Vui long thu lai.\n");
				break;
		}
	} while (choice != 0);
}