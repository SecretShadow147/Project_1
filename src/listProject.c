#include "../include/listProject.h"
#include "../include/rentalManager.h";
#include "../include/carManager.h"

void displayRentalTable(rentalList *list, const char *title)
{
    printf("\n===== %s (%d) =====\n", title, list->count);

    printf("%-8s | %-22s | %-8s | %-6s | %-10s\n",
           "RentalID", "CustomerName", "CarID", "Days", "TotalPrice");

    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < list->count; i++)
    {
        printf("%-8s | %-22s | %-8s | %-6d | %-10.2f\n",
               list->items[i].rentalID,
               list->items[i].customerName,
               list->items[i].carID,
               list->items[i].duration,
               list->items[i].totalPrice);
    }
}

