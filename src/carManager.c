#include "../include/carManager.h"
#include "../include/io_file.h"
#include <stdlib.h>

int cm_init(carList* cm) {
    cm->count = 0;
    cm->capacity = 10;

    cm->items = (Car*) malloc(cm->capacity * sizeof(Car));
    if (!cm->items) return 1;

    return file_loadCars(&cm->items, &cm->count, &cm->capacity) ? 0 : 1;
}

void cm_getRentedCars(const carList* c_list, Car* results, int* resCount) {
    *resCount = 0;

    for (int i = 0; i < c_list->count; i++) {
        if (c_list->items[i].isRented == 1 || c_list->items[i].isRented == 0) {
            results[(*resCount)++] = c_list->items[i];
        }
    }
}

/*================================= SHOWALLCARS =================================*/

void displayCars(carList* c_list) {
    Car results[MAX_CARS];
    int n;

    cm_getRentedCars(c_list, results, &n);

    if (n == 0) {
        printf("📌 Khong co xe nao con trong.\n");
        return;
    }

    printf("\n===== XE CON TRONG (%d xe) =====\n", n);
    printf("%-10s | %-15s | %-15s | %-4s | %-8s\n",
           "CarID", "Brand", "Model", "Year", "Rate");
    printf("--------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-10s | %-15s | %-15s | %4hd | %8.2f\n",
               results[i].carID,
               results[i].brand,
               results[i].model,
               results[i].year,
               results[i].dailyrentalrate);
    }
}

/*================================= ADD CAR =================================*/

int addCar(carList* c_list, Car c) {

    // ===== 1. Kiểm tra trùng carID =====
    // Duyệt toàn bộ danh sách hiện tại
    for (int i = 0; i < c_list->count; i++) {
        // So sánh chuỗi carID
        if (strcmp(c_list->items[i].carID, c.carID) == 0)
            return -1; // trùng ID → không thêm
    }

    // ===== 2. Kiểm tra mảng có đầy không =====
    if (c_list->count >= c_list->capacity) {

        // Tăng gấp đôi dung lượng
        int newCapacity = c_list->capacity * 2;

        // Cấp phát lại bộ nhớ (realloc)
        // Dùng biến tạm để tránh mất dữ liệu nếu lỗi
        Car *newItems = (Car*) realloc(c_list->items, newCapacity * sizeof(Car));

        // Kiểm tra cấp phát thất bại
        if (newItems == NULL)
            return 0;

        // Cập nhật lại con trỏ và capacity
        c_list->items = newItems;
        c_list->capacity = newCapacity;
    }

    // ===== 3. Thêm xe vào cuối mảng =====
    // Gán phần tử mới vào vị trí count
    c_list->items[c_list->count] = c;

    // Tăng số lượng phần tử sau khi thêm
    c_list->count++;

    // ===== 4. Trả về thành công =====
    return 1;
}

/*================================= UPDATE CAR =================================*/
int updateCar(
    carList *c_list,
    const char *id,
    const char *newBrand,
    const char *newModel,
    short newYear,
    float newRate,
    short newIsRented)
{
    // Tim xe theo ID
    for (int i = 0; i < c_list->count; i++)
    {
        if (strcmp(c_list->items[i].carID, id) == 0)
        {
            // Cap nhat cac truong
            strcpy(c_list->items[i].brand, newBrand);
            strcpy(c_list->items[i].model, newModel);
            c_list->items[i].year = newYear;
            c_list->items[i].dailyrentalrate = newRate;
            c_list->items[i].isRented = newIsRented;

            return 1;
        }
    }

    return 0;
}

/*================================= DELETE CAR =================================*/
int deleteCar(carList* c_list) {

    char id[10];

    // ===== 1. Nhập ID ===== //
    printf("Nhap CarID can xoa: ");
    scanf("%s", id);
    // ===== 2. Tìm vị trí xe =====
    int index = findCarIndexByID(c_list, id);

    // Không tìm thấy
    if (index == -1) {
        printf("Khong tim thay xe!\n");
        return 0;
    }
    // ===== 3. Kiểm tra trạng thái thuê =====
    if (c_list->items[index].isRented == 1) {
        printf("Xe dang duoc thue. Khong the xoa!\n");
        return 0;
    }
    // ===== 4. Dịch mảng sang trái =====
    for (int i = index; i < c_list->count - 1; i++) {
        c_list->items[i] = c_list->items[i + 1];
    }
    // ===== 5. Giảm số lượng =====
    c_list->count--;

    printf("Xoa xe thanh cong!\n");
    return 1;
}

/*================================= Dynamic Array =================================*/
void cm_free(carList* cm) {
    free(cm->items);   // giải phóng mảng động
    cm->items = NULL;  // tránh dangling pointer
    cm->count = 0;
    cm->capacity = 0;
}

/*================================= SEARCH =================================*/

/*================================= SEARCH CAR BASED PRICE=================================*/
void searchCarByPrice(carList *list, float price)
{
    int found = 0;

    printf("\n===== KET QUA TIM KIEM THEO GIA =====\n");

    for (int i = 0; i < list->count; i++)
    {
        if (list->items[i].dailyrentalrate == price)
        {
            printf("%-8s | %-10s | %-10s | %d | %.2f\n",
                   list->items[i].carID,
                   list->items[i].brand,
                   list->items[i].model,
                   list->items[i].year,
                   list->items[i].dailyrentalrate);

            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay xe voi gia %.2f\n", price);
}

/*================================= SEARCH PRICE BASED ID=================================*/
float findDailyRateByCarID(carList *c_list, const char *carID)
{
    for (int i = 0; i < c_list->count; i++)
    {
        if (strcmp(c_list->items[i].carID, carID) == 0)
        {
            return c_list->items[i].dailyrentalrate;
        }
    }

    return -1; // không tìm thấy
}

/*================================= SORT CAR BASED YEAR =================================*/
void swapCar(Car *a, Car *b) {
    Car temp = *a;
    *a = *b;
    *b = temp;
}

void sortCarsByYear(Car cars[], int n, int ascending) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if ((ascending && cars[j].year > cars[j + 1].year) ||
                (!ascending && cars[j].year < cars[j + 1].year)) {
                swapCar(&cars[j], &cars[j + 1]);
            }
        }
    }
}

/*================================= SEARCH CAR BASED ID =================================*/
int findCarIndexByID(carList *c_list, const char *carID)
{
    // ===== 1. Duyệt toàn bộ danh sách =====
    for (int i = 0; i < c_list->count; i++)
    {
        // ===== 2. So sánh carID =====
        if (strcmp(c_list->items[i].carID, carID) == 0)
        {
            return i; // tìm thấy → trả về vị trí
        }
    }

    // ===== 3. Không tìm thấy =====
    return -1;
}