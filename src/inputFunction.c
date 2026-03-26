
#include <string.h>

#include "../include/inputFunction.h"
#include "../include/carManager.h"
#include "../include/rentalManager.h"
#include "../include/listProject.h"
// ================= Auto Generate Car ID ================= //
static void generateNextCarID(const carList *list, char *outID, size_t outSize)
{
    int maxNumber = 0;

    for (int i = 0; i < list->count; i++)
    {
        int number = 0;
        char tail;

        if (sscanf(list->items[i].carID, "CAR%d%c", &number, &tail) == 1)
        {
            if (number > maxNumber)
            {
                maxNumber = number;
            }
        }
    }

    snprintf(outID, outSize, "CAR%03d", maxNumber + 1);
}
// ================= Auto Generate Rental ID ================= //
static void generateNextRentalID(const rentalList *list, char *outID, size_t outSize)
{
    int maxNumber = 0;

    for (int i = 0; i < list->count; i++)
    {
        int number = 0;
        char tail;

        if (sscanf(list->items[i].rentalID, "R%d%c", &number, &tail) == 1)
        {
            if (number > maxNumber)
            {
                maxNumber = number;
            }
        }
    }

    snprintf(outID, outSize, "R%03d", maxNumber + 1);
}
// ================= Car ================= //
void addCarInput(carList *list)
{

    Car c;

    generateNextCarID(list, c.carID, sizeof(c.carID));
    printf("Car ID: %s\n", c.carID);

    printf("Enter Brand: ");
    scanf("%s", c.brand);

    printf("Enter Model: ");
    scanf("%s", c.model);

    printf("Enter Year: ");
    scanf("%hd", &c.year);

    printf("Enter Daily Rental Rate: ");
    scanf("%f", &c.dailyrentalrate);

    printf("Enter Status (0 = available, 1 = rented): ");
    scanf("%hd", &c.isRented);

    int result = addCar(list, c);

    if (result == 1)
        printf("Add successfully!\n");
    else if (result == 0)
        printf("List is full!\n");
    else
        printf("Duplicate Car ID!\n");
}

void updateCarInput(carList *list, const char *id)
{
    // Tim xe theo ID de hien thi thong tin cu
    int carIndex = -1;
    for (int i = 0; i < list->count; i++)
    {
        if (strcmp(list->items[i].carID, id) == 0)
        {
            carIndex = i;
            break;
        }
    }

    // Neu khong tim thay
    if (carIndex == -1)
    {
        printf("Khong tim thay xe co ID: %s\n", id);
        return;
    }

    // Hien thi thong tin cu
    Car *car = &list->items[carIndex];
    printf("\n===== THONG TIN HIEN TAI =====\n");
    printf("Brand: %s\n", car->brand);
    printf("Model: %s\n", car->model);
    printf("Year: %hd\n", car->year);
    printf("Daily Rental Rate: %.2f\n", car->dailyrentalrate);
    printf("Status: %hd (0=available, 1=rented)\n", car->isRented);
    printf("==============================\n\n");

    char brand[20], model[20];
    short year, rented;
    float rate;

    printf("Nhap brand moi [%s]: ", car->brand);
    scanf("%s", brand);

    printf("Nhap model moi [%s]: ", car->model);
    scanf("%s", model);

    printf("Nhap nam moi [%hd]: ", car->year);
    scanf("%hd", &year);

    printf("Nhap gia moi [%.2f]: ", car->dailyrentalrate);
    scanf("%f", &rate);

    printf("Trang thai (0 = available, 1 = rented) [%hd]: ", car->isRented);
    scanf("%hd", &rented);

    if (updateCar(list, id, brand, model, year, rate, rented))
        printf("Cap nhat thanh cong!\n");
    else
        printf("Cap nhat that bai!\n");
}

// ================= Rental ================= //
void addRentalInput(rentalList *r_list, carList *c_list)
{
    Rental newItem;

    generateNextRentalID(r_list, newItem.rentalID, sizeof(newItem.rentalID));
    printf("Rental ID: %s\n", newItem.rentalID);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", newItem.customerName);

    printf("Enter Car ID: ");
    scanf("%s", newItem.carID);

    printf("Enter Rental Duration (days): ");
    scanf("%d", &newItem.duration);

    int result = addRental(r_list, c_list, newItem);

    if (result == 1)
        printf("Add rental successfully!\n");
    else if (result == 0)
        printf("Rental list is full!\n");
    else if (result == -1)
        printf("Duplicate Rental ID!\n");
    else
        printf("Car not found or already rented!\n");
}

void updateRentalInput(rentalList *r_list, carList *c_list)
{
    if (r_list->count == 0)
    {
        printf("Khong co phieu thue nao.\n");
        return;
    }

    displayRentalTable(r_list, "DANH SACH PHIEU THUE");

    char rentalID[10];
    char customerName[50];
    char carID[10];
    int duration;

    printf("Nhap RentalID can sua: ");
    scanf("%s", rentalID);

    printf("Nhap ten khach hang moi: ");
    scanf(" %[^\n]", customerName);

    printf("Nhap CarID moi: ");
    scanf("%s", carID);

    printf("Nhap so ngay thue moi: ");
    scanf("%d", &duration);

    int result = updateRental(r_list, c_list, rentalID, customerName, carID, duration);

    if (result == 1)
        printf("Cap nhat thanh cong.\n");
    else if (result == -1)
        printf("Khong tim thay RentalID.\n");
    else
        printf("Cap nhat thanh cong nhung luu file that bai.\n");
}