#ifndef RENTALMANAGER_H
#define RENTALMANAGER_H

#include <stdio.h>

#include "carManager.h"
typedef struct {
    char rentalID[10];
    char customerName[50];
    char carID[10];
    int duration;
    float totalPrice;
} Rental;

typedef struct {
    Rental *items;
    int count;
    int capacity;
} rentalList;

int rm_init(rentalList *rm);
void rm_free(rentalList* rm);
// lấy danh sách rental
void rm_getRentals(const rentalList *r_list, Rental *results, int *resCount);

// hiển thị danh sách rental
void displayRentals(rentalList *r_list);
int addRental(rentalList *r_list, carList *c_list, Rental r);
int updateRental(     rentalList *list,
					  carList *c_list, 
                      const char *rentalID,
                      const char *newCustomerName,
                      const char *newCarID,
                      int newDuration);

int deleteRental(rentalList *list);

int findRentalIndexByID(rentalList *list, const char *rentalID);

float calculateRentalTotal(float dailyRate, int duration);

void sortRentalsByPrice(Rental rentals[], int n, int ascending);
#endif

