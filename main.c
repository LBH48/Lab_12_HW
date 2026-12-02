#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
typedef struct {
    char name[80];
    int year, month, day;
    int shelf_days;
    double price;
    char series[32];
} Product;

static int month_days(int year, int month)
{
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        return 29;
    return days[month - 1];
}

static int valid_date(int year, int month, int day)
{
    return year >= 1 && year <= 9999 && month >= 1 && month <= 12 &&
           day >= 1 && day <= month_days(year, month);
}

static int read_product(Product *p)
{
    puts("Название (одно слово), дата ГГГГ-ММ-ДД, срок в сутках, цена, серия:");
    return scanf("%79s%d-%d-%d%d%lf%31s", p->name, &p->year, &p->month,
                 &p->day, &p->shelf_days, &p->price, p->series) == 7 &&
           valid_date(p->year, p->month, p->day) && p->shelf_days >= 0 && p->price >= 0;
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Product items[3];
    for (int i = 0; i < 3; i++)
        if (!read_product(&items[i])) return 1;
    FILE *file = fopen("products.txt", "w");
    if (file == NULL) {
        puts("Ошибка открытия products.txt");
        return 1;
    }
    for (int i = 0; i < 3; i++) {
        Product p = items[i];
        if (fprintf(file, "%s %04d-%02d-%02d %d %.2f %s\n", p.name,
                    p.year, p.month, p.day, p.shelf_days, p.price, p.series) < 0) {
            fclose(file);
            puts("Ошибка записи.");
            return 1;
        }
    }
    if (fclose(file) != 0) return 1;
    puts("В products.txt записано 3 продукта.");
    return 0;
}
