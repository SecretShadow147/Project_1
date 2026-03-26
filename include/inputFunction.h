#include "carManager.h"
#include "rentalManager.h"
void addCarInput(carList *list);
void updateCarInput(carList *list, const char *id);

void addRentalInput(rentalList *r_list, carList *c_list);
void updateRentalInput(rentalList *r_list, carList *c_list);