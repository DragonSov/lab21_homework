#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 5
#define MAX_STR 32

typedef struct {
    char manufacturer[MAX_STR];
    char os[MAX_STR];
    char cpu[MAX_STR];
    char gpu[MAX_STR];
    int ramGB;
    unsigned int ssdGB;
    double screenDiagonal;
    float price;
    char energyClass;
} Monoblock;

void fill_array(Monoblock* arr, int size);
void print_array(Monoblock* arr, int size);
void printTableHeader();
void printOne(const Monoblock* m, int i);

int output_file(char* filename, Monoblock* arr, int n);
int input_file(char* filename, Monoblock* arr);

int getRandomNumber(int min, int max);
float getRandomPrice();
double getRandomDiagonal();
char getRandomEnergyClass();
const char* getRandomManufacturer();
const char* getRandomOS();
const char* getRandomCPU();
const char* getRandomGPU();

int main(void)
{
    setlocale(LC_ALL, "RUS");

    Monoblock arr[SIZE];
    Monoblock fromFile[SIZE];

    fill_array(arr, SIZE);

    printf("Исходный массив:\n");
    print_array(arr, SIZE);

    output_file("monoblocks.txt", arr, SIZE);

    int count = input_file("monoblocks.txt", fromFile);

    printf("\nДанные, прочитанные из файла:\n");
    print_array(fromFile, count);

    return 0;
}

int output_file(char* filename, Monoblock* arr, int n)
{
    FILE* f = fopen(filename, "wt");
    if (!f) return 0;

    fprintf(f, "%d\n", n);

    for (int i = 0; i < n; i++)
    {
        fprintf(
            f,
            "%s;%s;%s;%s;%d;%u;%.1f;%.2f;%c\n",
            arr[i].manufacturer,
            arr[i].os,
            arr[i].cpu,
            arr[i].gpu,
            arr[i].ramGB,
            arr[i].ssdGB,
            arr[i].screenDiagonal,
            arr[i].price,
            arr[i].energyClass
        );
    }

    fclose(f);
    return 1;
}

int input_file(char* filename, Monoblock* arr)
{
    FILE* f = fopen(filename, "rt");
    if (!f) return 0;

    int n = 0;
    fscanf(f, "%d\n", &n);

    for (int i = 0; i < n; i++)
    {
        fscanf(
            f,
            "%31[^;];%31[^;];%31[^;];%31[^;];%d;%u;%lf;%f;%c\n",
            arr[i].manufacturer,
            arr[i].os,
            arr[i].cpu,
            arr[i].gpu,
            &arr[i].ramGB,
            &arr[i].ssdGB,
            &arr[i].screenDiagonal,
            &arr[i].price,
            &arr[i].energyClass
        );
    }

    fclose(f);
    return n;
}

void fill_array(Monoblock* arr, int size)
{
    srand((unsigned)time(NULL));

    for (int i = 0; i < size; i++)
    {
        strcpy(arr[i].manufacturer, getRandomManufacturer());
        strcpy(arr[i].os, getRandomOS());
        strcpy(arr[i].cpu, getRandomCPU());
        strcpy(arr[i].gpu, getRandomGPU());

        arr[i].ramGB = getRandomNumber(8, 64);
        arr[i].ssdGB = (unsigned int)getRandomNumber(256, 2048);
        arr[i].screenDiagonal = getRandomDiagonal();
        arr[i].price = getRandomPrice();
        arr[i].energyClass = getRandomEnergyClass();
    }
}

void print_array(Monoblock* arr, int size)
{
    printTableHeader();
    for (int i = 0; i < size; i++)
        printOne(&arr[i], i);
    printf("=====================================================================================================================================================\n");
}

void printTableHeader()
{
    printf("\n");
    printf("=====================================================================================================================================================\n");
    printf("| %-4s | %-10s | %-25s | %-20s | %-20s | %-6s | %-6s | %-8s | %-10s | %-6s |\n",
        "№",
        "Производитель",
        "ОС",
        "Процессор",
        "Видеокарта",
        "RAM",
        "SSD",
        "Диаг.",
        "Цена",
        "Кл.");
    printf("=====================================================================================================================================================\n");
}

void printOne(const Monoblock* m, int i)
{
    printf("| %-4d | %-13s | %-25s | %-20s | %-20s | %-6d | %-6u | %-8.1f | %-10.2f | %-6c |\n",
        i + 1,
        m->manufacturer,
        m->os,
        m->cpu,
        m->gpu,
        m->ramGB,
        m->ssdGB,
        m->screenDiagonal,
        m->price,
        m->energyClass);
}

int getRandomNumber(int min, int max)
{
    return min + rand() % (max - min + 1);
}

float getRandomPrice()
{
    return (float)getRandomNumber(40000, 180000);
}

double getRandomDiagonal()
{
    int values[] = { 21, 23, 24, 27, 32 };
    return values[rand() % 5];
}

char getRandomEnergyClass()
{
    char classes[] = { 'A', 'B', 'C', 'D' };
    return classes[rand() % 4];
}

const char* getRandomManufacturer()
{
    const char* list[] = { "HP", "Dell", "Lenovo", "ASUS", "Acer" };
    return list[rand() % 5];
}

const char* getRandomOS()
{
    const char* list[] = { "Windows11", "Windows10", "Linux", "FreeDOS" };
    return list[rand() % 4];
}

const char* getRandomCPU()
{
    const char* list[] = { "Intel i5", "Intel i7", "Ryzen 5", "Ryzen 7" };
    return list[rand() % 4];
}

const char* getRandomGPU()
{
    const char* list[] = { "Intel UHD", "RTX 3050", "Radeon", "GTX 1660" };
    return list[rand() % 4];
}
