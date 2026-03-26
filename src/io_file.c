// ===================================INCLUDE=============================================//
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../include/carManager.h"
#include "../include/rentalManager.h"
#include "../include/io_file.h"
// ===================================DEFINE=============================================//

#define CAR_FILE "data/cars.txt"
#define RENTAL_FILE "data/rentals.txt"

// ===================================CODE=============================================//
// ============================SAVE/LOAD CAR MANAGER=========================//
void clearScreen()
{
    system("cls");
}


int file_saveCars(Car* cars, int count) {
    FILE* file = fopen(CAR_FILE, "w");
    if (!file) return 0;

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s,%hd,%.2f,%hd\n",
                cars[i].carID,
                cars[i].brand,
                cars[i].model,
                cars[i].year,
                cars[i].dailyrentalrate,
                cars[i].isRented);
    }

    fclose(file);
    return 1;
}
int file_loadCars(Car **cars, int *count, int *capacity) {
    FILE* file = fopen(CAR_FILE, "r");

    // Nếu chưa có file → không lỗi
    if (!file) return 1;

    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), file)) {

        // Bỏ ký tự xuống dòng
        line[strcspn(line, "\n")] = '\0';

        // Tách dữ liệu
        char* carID = strtok(line, ",");
        char* brand = strtok(NULL, ",");
        char* model = strtok(NULL, ",");
        char* year_str = strtok(NULL, ",");
        char* rate_str = strtok(NULL, ",");
        char* rented_str = strtok(NULL, ",");

        // Kiểm tra dữ liệu hợp lệ
        if (!(carID && brand && model && year_str && rate_str && rented_str))
            continue;

        // ===== 1. Resize nếu đầy =====
        if (*count >= *capacity) {
            *capacity *= 2;

            Car *temp = (Car*) realloc(*cars, (*capacity) * sizeof(Car));
            if (!temp) {
                fclose(file);
                return 0; // lỗi cấp phát
            }
            *cars = temp;
        }

        // ===== 2. Copy dữ liệu =====
        strncpy((*cars)[*count].carID, carID, sizeof((*cars)[*count].carID));
        (*cars)[*count].carID[sizeof((*cars)[*count].carID) - 1] = '\0';

        strncpy((*cars)[*count].brand, brand, sizeof((*cars)[*count].brand));
        (*cars)[*count].brand[sizeof((*cars)[*count].brand) - 1] = '\0';

        strncpy((*cars)[*count].model, model, sizeof((*cars)[*count].model));
        (*cars)[*count].model[sizeof((*cars)[*count].model) - 1] = '\0';

        // ===== 3. Validate dữ liệu =====
        int year = atoi(year_str);
        float rate = atof(rate_str);
        int rented = atoi(rented_str);

        if (year < 1900 || year > 2100 || rate < 0 || (rented != 0 && rented != 1))
            continue;

        (*cars)[*count].year = (short)year;
        (*cars)[*count].dailyrentalrate = rate;
        (*cars)[*count].isRented = (short)rented;

        // ===== 4. Tăng count =====
        (*count)++;
    }

    fclose(file);
    return 1;
}

// -------------------------------------------SAVE/LOAD RENTAL MANAGER---------------------------------------------------------------

int file_saveRentals(Rental* rentals, int count) {
    FILE* file = fopen(RENTAL_FILE, "w");
    if (!file) return 0;

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s,%d\n",
                rentals[i].rentalID,
                rentals[i].customerName,
                rentals[i].carID,
                rentals[i].duration,
                rentals[i].totalPrice);
    }

    fclose(file);
    return 1;
}


int file_loadRentals(Rental **rentals, int *count, int *capacity)
{
    FILE* file = fopen(RENTAL_FILE, "r");
    if (!file) return 1;

    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = '\0';

        char* rentalID = strtok(line, ",");
        char* customerName = strtok(NULL, ",");
        char* carID = strtok(NULL, ",");
        char* duration_str = strtok(NULL, ",");
        char* total_str = strtok(NULL, ",");

        if (!(rentalID && customerName && carID && duration_str && total_str))
            continue;

        //Resize nếu đầy
        if (*count >= *capacity) {
            *capacity *= 2;

            Rental *temp = realloc(*rentals, (*capacity) * sizeof(Rental));
            if (!temp) {
                fclose(file);
                return 0;
            }
            *rentals = temp;
        }

        // copy dữ liệu
        strncpy((*rentals)[*count].rentalID, rentalID,
                sizeof((*rentals)[*count].rentalID));
        (*rentals)[*count].rentalID[sizeof((*rentals)[*count].rentalID)-1] = '\0';

        strncpy((*rentals)[*count].customerName, customerName,
                sizeof((*rentals)[*count].customerName));
        (*rentals)[*count].customerName[sizeof((*rentals)[*count].customerName)-1] = '\0';

        strncpy((*rentals)[*count].carID, carID,
                sizeof((*rentals)[*count].carID));
        (*rentals)[*count].carID[sizeof((*rentals)[*count].carID)-1] = '\0';

        (*rentals)[*count].duration = atoi(duration_str);
        (*rentals)[*count].totalPrice = atof(total_str);

        (*count)++;
    }

    fclose(file);
    return 1;
}



