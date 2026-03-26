#ifndef IO_FILE_H
#define IO_FILE_H

#include "../include/carManager.h"
#include "../include/rentalManager.h"

#define CAR_FILE "data/cars.txt"
#define RENTAL_FILE "data/rentals.txt"
/* Load/Save kiểu giống ProductManager */

void clearScreen();

int file_saveCars(Car* cars, int count);
int file_loadCars(Car **cars, int *count, int *capacity);


/* Load/Save kiểu giống ProductManager */
int file_saveRentals(Rental* rentals, int count);
int file_loadRentals(Rental **rentals, int *count, int *capacity);
#endif