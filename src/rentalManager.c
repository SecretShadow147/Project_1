
#include <string.h>

#include "../include/rentalManager.h"
#include "../include/io_file.h"
#include "../include/carManager.h"
#include "../include/inputFunction.h"
//=================== INIT LIST ====================== // 
int rm_init(rentalList *rm)
{
    rm->count = 0;
    rm->capacity = 10;

    rm->items = (Rental*) malloc(rm->capacity * sizeof(Rental));
    if (!rm->items) return 1;

    return file_loadRentals(&rm->items, &rm->count, &rm->capacity) ? 0 : 1;
}
//=================== GET DATA ====================== // 
void rm_getRentals(const rentalList *r_list, Rental *results, int *resCount)
{
    *resCount = 0;

    for (int i = 0; i < r_list->count; i++)
    {
        results[(*resCount)++] = r_list->items[i];
    }
}

//=================== SHOW DATA ====================== // 
void displayRentals(rentalList *r_list)
{
    Rental results[100];
    int n;

    rm_getRentals(r_list, results, &n);

    if (n == 0)
    {
        printf(" Khong co thong tin thue xe.\n");
        return;
    }

    printf("\n===== DANH SACH THUE XE (%d) =====\n", n);
    printf("%-10s | %-20s | %-10s | %-8s | %-10s\n",
           "RentalID", "CustomerName", "CarID", "Days", "TotalPrice");

    printf("-----------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        printf("%-10s | %-20s | %-10s | %8d | %10.2f\n",
               results[i].rentalID,
               results[i].customerName,
               results[i].carID,
               results[i].duration,
               results[i].totalPrice);
    }
}

//=================== ADD ====================== // 
int addRental(rentalList *r_list, carList *c_list, Rental r)
{
    if (r_list->count >= 100)
    {
        printf("Danh sach thue xe da day.\n");
        return 0;
    }

    float rate = findDailyRateByCarID(c_list, r.carID);

    if (rate == -1)
    {
        printf("Khong tim thay xe.\n");
        return 0;
    }

    if (r_list->count >= r_list->capacity)
    {
        int newCapacity = r_list->capacity * 2;

        Rental *newItems = realloc(r_list->items, newCapacity * sizeof(Rental));
        if (!newItems)
        {
            printf("❌ Loi cap phat bo nho!\n");
            return 0;
        }

        r_list->items = newItems;
        r_list->capacity = newCapacity;
    }
    r.totalPrice = calculateRentalTotal(rate, r.duration);

    r_list->items[r_list->count] = r;
    r_list->count++;

    return 1;
}

//=================== UPDATE ====================== // 
int updateRental(
    rentalList *r_list,
    carList *c_list,
    const char *rentalID,
    const char *newCustomerName,
    const char *newCarID,
    int newDuration)
{
    int idx = findRentalIndexByID(r_list, rentalID);

    if (idx == -1)
        return -1;

    Rental *items = &r_list->items[idx];

    // lấy giá thuê theo CarID
    float rate = findDailyRateByCarID(c_list, newCarID);

    if (rate == -1)
    {
        printf("Khong tim thay xe.\n");
        return -2;
    }

    // cập nhật thông tin
    strcpy(items->customerName, newCustomerName);
    strcpy(items->carID, newCarID);
    items->duration = newDuration;

    // tính lại totalPrice
    items->totalPrice = calculateRentalTotal(rate, newDuration);

    return 1;
}

//=================== DELETE ====================== // 
int deleteRental(rentalList *list)
{
    if (list->count == 0)
    {
        printf("Khong co phieu thue nao.\n");
        return 0;
    }

    char rentalID[10];

    // Hiển thị bảng trước khi xóa
    displayRentalTable(list, "DANH SACH PHIEU THUE CO THE XOA");

    printf("\nNhap RentalID can xoa: ");
    scanf("%s", rentalID);

    int idx = findRentalIndexByID(list, rentalID);

    if (idx == -1)
    {
        printf("❌ Khong tim thay RentalID!\n");
        return 0;
    }

    // Dịch phần tử
    for (int i = idx; i < list->count - 1; i++)
    {
        list->items[i] = list->items[i + 1];
    }

    list->count--;

    printf("✅ Xoa phieu thue thanh cong!\n");

    return 1;
}

//=================== SEARCH BY ID ====================== // 
int findRentalIndexByID(rentalList *r_list, const char *rentalID)
{
    for (int i = 0; i < r_list->count; i++)
    {
        if (strcmp(r_list->items[i].rentalID, rentalID) == 0)
        {
            return i;
        }
    }
    return -1;
}

//=================== CACULATE RENTAL TOTAL ====================== // 

float calculateRentalTotal(float dailyRate, int duration)
{
    return dailyRate * duration;
}

/**/
int isCarID_UsedByAnotherRental(const rentalList *r_list, const char *carID, int ignoreIndex)
{
    for (int i = 0; i < r_list->count; i++)
    {
        if (i != ignoreIndex && strcmp(r_list->items[i].carID, carID) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void swapRental(Rental *a, Rental *b) {
    Rental temp = *a;
    *a = *b;
    *b = temp;
}

void sortRentalsByPrice(Rental rentals[], int n, int ascending) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {

            // Điều kiện đổi chỗ
            if ((ascending && rentals[j].totalPrice > rentals[j + 1].totalPrice) ||
                (!ascending && rentals[j].totalPrice < rentals[j + 1].totalPrice)) {

                swapRental(&rentals[j], &rentals[j + 1]);
            }
        }
    }
}

void rm_free(rentalList* rm) {
    free(rm->items);   // giải phóng mảng động
    rm->items = NULL;  // tránh dangling pointer
    rm->count = 0;
    rm->capacity = 0;
}

