#include <stdio.h>
#include <string.h>

#define BINARY_FILE "D:/Projects_on_qt/Binary/First binfile" // Путь к бинарному файлу
#define BINARY_FILE2 "D:/Projects_on_qt/Binary/Second binfile" // Путь к вспомогательному бинарному файлу
#define DOP_FILE "D:/Projects_on_qt/Binary/Dop binfile" // Путь к дополнительному бинарному файлу
#define MAX 100 // Максимальное количество символов в строке
#define MAX_ELEMENTS 100 // Максимальное количество элементов в массиве структур

typedef struct
{
    char name_of_country[MAX];
    char name_of_car[MAX];
    int cost_of_car;
}cars; // Создание стуктуры для хранения данных о машинах

void clean_buffer(void); //Очистка буфера ввода
void enter_line(char* line, char* promt); //Ввод строки с клавиатуры
void creat_binary_file(void); // Создание бинарного файла и запись в него данных о машинах
cars enter_data(void); // Ввод данных о машине
void print_data(char* name_file); // Вывод данных о машине на экран из файла
void sort_file(char* name_file); // Сортировка данных в файле по имени машины
double average_cost(char* name_file); // Вычисление средней стоимости машины
void print_data_under_average(char* name_file); // Вывод данных о машинах, стоимость которых ниже средней
void vivod_po_strane(char* name_file); // Вывод данных о машианх по названию страны
void porydok(char *name_file); // Сортирует файл по стоимости машин

int main(void)
{
    int menu = 0;
    do
    {
        puts("0. Exit");
        puts("1. Enter data in binary file");
        puts("2. Print data from binary file");
        puts("3. Sort data in binary file by name of car");
        puts("4. Print data from binary file by country name");
        printf("Enter your choice: ");
        scanf("%d", &menu);
        clean_buffer();

        switch (menu)
        {
            case 0:
                break;
            case 1:
                creat_binary_file();
                break;
            case 2:
                print_data(BINARY_FILE);
                break;
            case 3:
                sort_file(BINARY_FILE);
                break;
             case 4:
                 vivod_po_strane(BINARY_FILE);
                 break;
            default:
                break;

        }
    } while (menu);

    return 0;
}

void clean_buffer(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

cars enter_data(void)
{
    cars new_car = {0};

    enter_line(new_car.name_of_car, "Enter name of car: ");
    enter_line(new_car.name_of_country, "Enter name of country of car: ");
    printf("Enter cost of car: ");
    scanf("%d", &new_car.cost_of_car);
    clean_buffer();
    return new_car;
}

void enter_line(char* line, char* promt)
{
    printf("%s", promt);
    fgets(line, MAX, stdin);
    line[strlen(line) - 1] = '\0';
}

void creat_binary_file(void)
{
    FILE* f = fopen(BINARY_FILE, "wb");
    char y = 'y';
    cars car;

    if(!f)
    printf("Error opening binary file.\n");
    else
    {
        do
        {
            car = enter_data();
            fwrite(&car, sizeof(cars), 1, f);
            printf ("Do you want to enter another car? (y/n): ");
            scanf("%c", &y);
            clean_buffer();

        }while(y == 'y');
        fclose(f);
    }

}

void print_data(char* name_file)
{
    FILE* f = fopen(name_file, "rb");
    int size = 0;

    if(!f)
        printf("Error opening binary file for reading.\n");
    else
    {
        printf("%-20s | %-20s | %s\n", "Name of car", "Name of country", "Cost of car $");
        printf("-----------------------------------------------------------\n");

        cars car = {0};
        while (fread(&car, sizeof(cars), 1, f) == 1)
        {
            printf("%-20s | %-20s | %d\n", car.name_of_car, car.name_of_country, car.cost_of_car);
        }
        fclose(f);
    }

}

void sort_file(char* name_file)
{
    FILE* f = fopen(name_file, "rb+");
    if(!f)
    printf("Error opening binary file for sorting.\n");
    else
    {
        fseek(f, 0, SEEK_END);
        long size_file = ftell(f);
        int size = size_file / sizeof(cars);

        cars a = {0}, b = {0};

        for(int i = 0; i < size - 1; i++) //Сортировка пузырьком
        {
            fseek(f, 0, SEEK_SET);
            while(fread(&a, sizeof(cars), 1, f) && fread(&b, sizeof(cars), 1, f))
            {
                if (strcmp(a.name_of_car, b.name_of_car) > 0)
                {
                    fseek(f, -2 * (long)sizeof(cars), SEEK_CUR); //Перенос курсора на 2 элемента назад
                    fwrite(&b, sizeof(cars), 1, f); //Замена первого элемента на второй
                    fwrite(&a, sizeof(cars), 1, f); //Замена второго элемента на первый

                }
                fseek(f, -1 * (long)sizeof(cars), SEEK_CUR); //Отскок курсора на 1 элемент назад
            }
        }
        fclose(f);
    }
    print_data_under_average(BINARY_FILE);
}

void vivod_po_strane(char* name_file)
{
    FILE* f = fopen(name_file, "rb+");
    FILE* p = fopen(BINARY_FILE2, "wb+");

    if(!f)
    printf("Error opening binary file for reading by country.\n");
    else if(!p)
        printf("Error opening second binary file for country!\n");
    else
    {
        cars car = {0};
        char country[MAX];
        enter_line(country, "Enter name of country to filter cars: ");

        while(fread(&car, sizeof(cars), 1, f) == 1)
        {
            if(strcmp(car.name_of_country, country) == 0)
                fwrite(&car, sizeof(cars), 1, p); // Запись в файл, где будут авто нужной страны

        }
        fclose(f);
        fclose(p);
        porydok(BINARY_FILE2);
        print_data(BINARY_FILE2);
    }
}

double average_cost(char* name_file)
{
    double average = 0.0;
    int total_cost = 0;
    int count = 0;

    FILE* f = fopen(name_file, "rb+");
    if(!f)
    printf("Error opening binary file for reading by country.\n");
    else
    {
        cars car = {0};

        while (fread(&car, sizeof(cars), 1, f) == 1)
        {
            total_cost += car.cost_of_car; //Если строки есть то собираем данные о стоимости и их количество
            count++;
        }

        if (count > 0)
        {
            average = (double)total_cost / count;
            printf("Average cost of cars: %.2f\n", average);
        }
        else
        {
            printf("No cars found in the file.\n");
        }
        fclose(f);
    }
    return average;
}

void print_data_under_average(char* name_file)
{
    double average = average_cost(name_file);
    FILE* f = fopen(name_file, "rb+");
    if(!f)
    printf("Error opening binary file for reading by country.\n");
    else
    {
        cars car = {0};
        printf("Cars with cost below average (%.2f):\n", average);
        printf("%-20s | %-20s | %s\n", "Name of car", "Name of country", "Cost of car $");
        printf("-----------------------------------------------------------\n");

        while (fread(&car, sizeof(cars), 1, f) == 1)
        {
            if ((double)car.cost_of_car < average)
            {
                printf("%-20s | %-20s | %d\n", car.name_of_car, car.name_of_country, car.cost_of_car);
            }
        }
        fclose(f);
    }
}

void porydok(char* name_file)
{
    FILE* f = fopen(name_file, "rb+"); // открываем файл для чтения и записи(перезаписи)
    if (!f)
        printf("Error opening file with need countres!");
    else
    {
        cars a = {0}, b = {0};
        fseek(f, 0, SEEK_END);
        long line = ftell(f);
        int lenght = line / sizeof(cars); // Определяю количество элементов в файле

        for(int i = 0; i < lenght - 1; i++) // Сортировка пузырьком по стоимости машины
        {
            fseek(f, 0, SEEK_SET); 

            while(fread(&a, sizeof(cars), 1, f) && fread(&b, sizeof(cars), 1, f)) // Пока файл читается, читаем по 2 элемента 
            {
                if(a.cost_of_car < b.cost_of_car)
                {
                    fseek(f, -2*(long)sizeof(cars), SEEK_CUR); // То же что и выше, только сортируем по стоимости машины
                    fwrite(&b, sizeof(cars), 1, f);
                    fwrite(&a, sizeof(cars), 1, f);
                }
                fseek(f, (-1) * (long)sizeof(cars), SEEK_CUR);
            }
        }
    }
}
