#ifndef CAR_H
#define CAR_H

#include <stdio.h>

#define MAX_CARS 100

typedef struct {
    char carID[10];           // CAR001
    char brand[20];           // Toyota, BMW...
    char model[20];           // Camry, X5...
    short year;               // 1900 - 2100
    float dailyrentalrate;    // >= 20
    short isRented;           // 0 = available, 1 = rented
} Car;

typedef struct {
    Car *items;   // mảng động
    int count;    // số phần tử hiện tại
    int capacity; // sức chứa tối đa hiện tại
} carList;

/* ====== Car Manager Logic ====== */
int cm_init(carList* cm);
void cm_free(carList* cm);
/* ====== Filter functions (like ProductManager) ====== */
void cm_getRentedCars(const carList* list, Car* results, int* resCount);

/* ====== Display ====== */
void displayCars(carList* list);

/* ====== Add Car ====== */
int addCar(carList *c_list, Car c);

/* ====== Update Car ====== */
int updateCar(carList *list, const char *id, const char *newBrand, const char *newModel, short newYear, float newRate, short newIsRented);

/* ====== Delete Car ====== */
int deleteCar(carList* list);  

/* ====== Search Car ====== */
float findDailyRateByCarID(carList *c_list, const char *carID);

void searchCarByPrice(carList *list, float price);

void sortCarsByYear(Car cars[], int n, int ascending);
#endif
