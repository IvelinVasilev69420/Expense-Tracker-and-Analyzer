#include <stdio.h>
#include <string.h>

/*
Защо използвах #define?
За да не използвам "магически числа" в кода. Така ако искам промяна, я правя на едно място.
*/
#define MAX_EXPENSES 1000
#define MAX_CATEGORY_LEN 30
#define MAX_DESC_LEN 100
#define DATA_FILE "expenses.txt"

/*
Защо използвах struct?
Един разход има няколко свързани неща – сума, категория и описание. Struct ни позволява да ги държим заедно като една логическа единица.
*/
typedef struct {
    float amount;
    char category[MAX_CATEGORY_LEN];
    char description[MAX_DESC_LEN];
} Expense;

/*
Защо тези променливи са глобални?
За да могат всички функции да имат достъп до разходите, без да ги подавам като аргументи.
*/
Expense expenses[MAX_EXPENSES];
int expenseCount = 0;

/* Декларации на функции */
void addExpense();
void listExpenses();
void saveExpensesToFile();
void loadExpensesFromFile();
void analyzeExpenses();
void filterByCategory();

/*
Каква е ролята на main()?
Това е началната точка на програмата. Тук има меню и се управлява логиката.
*/
int main() {
    int choice;

    /*
Защо зареждам файла в началото?
За да не се губят данните при рестарт на програмата.
    */
    loadExpensesFromFile();

    while (1) {
        printf("\n=== Expense Tracker and Analyzer ===\n");
        printf("1. Add new expense\n");
        printf("2. List all expenses\n");
        printf("3. Analyze expenses\n");
        printf("4. Filter by category\n");
        printf("5. Save expenses\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        /*
Защо използвам switch?
Защото менюто има фиксирани опции и switch прави кода по-четим.
        */
        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                listExpenses();
                break;
            case 3:
                analyzeExpenses();
                break;
            case 4:
                filterByCategory();
                break;
            case 5:
                saveExpensesToFile();
                break;
            case 0:
                /*
Защо записвам при изход?
За да не се загубят данните.
                */
                saveExpensesToFile();
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option!\n");
        }
    }
}

/*
    Функция за добавяне на разход
*/
void addExpense() {

    /*
Защо проверявам expenseCount?
За да не излезем извън границите на масива и да избегнем грешки.
    */
    if (expenseCount >= MAX_EXPENSES) {
        printf("Expense limit reached!\n");
        return;
    }

    Expense e;

    printf("Enter amount: ");
    scanf("%f", &e.amount);

    printf("Enter category: ");
    scanf("%s", e.category);

    /*
Защо използвам fgets?
Защото позволява въвеждане на текст с интервали.
    */
    printf("Enter description: ");
    getchar(); // чисти входния буфер
    fgets(e.description, MAX_DESC_LEN, stdin);

    /*
Какво прави този ред?
Премахва '\n', който fgets добавя.
    */
    e.description[strcspn(e.description, "\n")] = '\0';

    expenses[expenseCount] = e;
    expenseCount++;

    printf("Expense added successfully.\n");
}

/*
    Показване на всички разходи
*/
void listExpenses() {

    /*
Защо проверявам дали има разходи?
За да не обхождаме празен масив.
    */
    if (expenseCount == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        printf("\nExpense #%d\n", i + 1);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Category: %s\n", expenses[i].category);
        printf("Description: %s\n", expenses[i].description);
    }
}

/*
    Запис във файл
*/
void saveExpensesToFile() {

    /*
Защо използвам файл?
За да има постоянство на данните – да не се губят при затваряне на програмата.
    */
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        fprintf(file, "%.2f %s %s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].description);
    }

    fclose(file);
}

/*
    Зареждане от файл
*/
void loadExpensesFromFile() {

    /*
Какво става ако файлът не съществува?
Това е нормално при първо пускане. Просто не се зарежда нищо.
    */
    FILE *file = fopen(DATA_FILE, "r");

    if (file == NULL) {
        return;
    }

    while (expenseCount < MAX_EXPENSES &&
           fscanf(file, "%f %s %[^\n]",
                  &expenses[expenseCount].amount,
                  expenses[expenseCount].category,
                  expenses[expenseCount].description) == 3) {
        expenseCount++;
    }

    fclose(file);
}

/*
    Анализ на разходите
*/
void analyzeExpenses() {

    /*
    Минаваме през всички разходи само веднъж.
    */
    if (expenseCount == 0) {
        printf("No expenses to analyze.\n");
        return;
    }

    float total = 0;
    float max = expenses[0].amount;

    for (int i = 0; i < expenseCount; i++) {
        total += expenses[i].amount;

        if (expenses[i].amount > max) {
            max = expenses[i].amount;
        }
    }

    printf("\n--- Analysis ---\n");
    printf("Total expenses: %.2f\n", total);
    printf("Average expense: %.2f\n", total / expenseCount);
    printf("Highest expense: %.2f\n", max);
}

/*
    Филтриране по категория
*/
void filterByCategory() {

    /*
Защо използвам strcmp? 
Защото в C не можем да сравняваме низове с ==.
    */
    char searchCategory[MAX_CATEGORY_LEN];
    int found = 0;

    printf("Enter category: ");
    scanf("%s", searchCategory);

    for (int i = 0; i < expenseCount; i++) {
        if (strcmp(expenses[i].category, searchCategory) == 0) {
            printf("\nAmount: %.2f\n", expenses[i].amount);
            printf("Description: %s\n", expenses[i].description);
            found = 1;
        }
    }

    if (!found) {
        printf("No expenses found for this category.\n");
    }
}
