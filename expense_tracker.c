/*
Expense Tracker and Analyzer е конзолно приложение, което позволява на потребителя да въвежда, съхранява, трие, променя и анализира лични разходи.
Всеки разход съдържа сума, категория и описание.
*/

#include <stdio.h>      // вход и изход (printf, scanf)
#include <string.h>     // работа с низове (strcmp, strcspn)
#include <stdbool.h>    // работа с bool

/*
    Този блок дефинира константи, които използваме в цялата програма.
    Така кода е по-четим, лесен за промяна и избягваме "магически числа".
*/
#define MAX_EXPENSES 1000           // максимален брой разходи (елементи в масива)
#define MAX_CATEGORY_LEN 30         // максимална дължина на категория
#define MAX_DESC_LEN 100            // максимална дължина на описание
#define DATA_FILE "expenses.csv"    // име на файла

/*
    Този блок дефинира структурата Expense.
    Тя описва как изглежда един разход.
    Вместо да държим отделни променливи за сума, категория и описание, ги обединяваме в struct, което прави кода по-близък до моделът на данните.
*/
typedef struct {
    float amount;                         // сума на разхода
    char category[MAX_CATEGORY_LEN];      // категория
    char description[MAX_DESC_LEN];       // описание
    bool deleted;                         // проверка дали даден разход е изтрит
} Expense;

/*
    expenses е масив от максималния брой разходи.
    expenseCount е колко разхода реално имаме.
    Те са глобални, за да могат всички функции да работят с едни и същи данни.
*/
Expense expenses[MAX_EXPENSES];  // масив с всички възможни разходи
int expenseCount = 0;            // брой въведени разходи

/*
    Тук казваме на компилатора какви функции ще има по-надолу в кода.
*/
void addExpense();           // добавяне на разход
void updateExpense();        // редакция на разход
void deleteExpense();        // изтриване на разход
void listExpenses();         // показване на разходи
void filterByCategory();     // филтриране по категория
void analyzeExpenses();      // анализ на разходи
void saveExpensesToFile();   // запис във файл
void loadExpensesFromFile(); // зареждане от файл

/*
    Това е началната точка на програмата.
    Тук зареждаме данните от файла (ако има такива), показваме меню и управляваме избора на потребителя.
*/
int main() {
    int choice;                               // избор от менюто

    loadExpensesFromFile();                   // зареждаме данни от файл (ако има такива)

    while (true) {                            // безкраен цикъл
        printf("\n=== Expense Tracker and Analyzer ===\n");
        printf("1. Add new expense\n");
        printf("2. Update expense\n");
        printf("3. Delete expense\n");
        printf("4. List expenses\n");
        printf("5. Filter expenses by category\n");
        printf("6. Analyze expenses\n");
        printf("7. Save expenses\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);                 // четем избора

        switch (choice) {                     // обработваме избора
            case 1:
                addExpense();                 // добавяне на разход
                break;
            case 2:
                updateExpense();              // промяна на разход
                break;
            case 3:
                deleteExpense();              // изтриване на разход
                break;
            case 4:
                listExpenses();               // изписване на всички разходи
                break;
            case 5:
                filterByCategory();           // филтриране на разходи по категория
                break;
            case 6:
                analyzeExpenses();            // анализиране на всички разходи
                break;
            case 7:
                saveExpensesToFile();         // запазване на разходи във файл
                break;
            case 0:
                saveExpensesToFile();         // запис на разходи във файл преди изход
                printf("Goodbye!\n");
                return 0;                     // край на програмата
            default:
                printf("Invalid option!\n");  // Ако потребителят въведе невалидна опция излиза грешка и му дава пак да избере
        }
    }
}

/*
    Тази функция въвежда нов разход от потребителя и го добавя в масива expenses.
*/
void addExpense() {

    if (expenseCount >= MAX_EXPENSES) { // проверка за препълване на разходи
        printf("Expense limit reached!\n");
        return;                         // излизане от функцията към менюто
    }

    Expense e;                          // декларираме временен разход
    e.deleted = false;                  // декларираме, че разходът не е маркиран за изтриване

    printf("Enter amount: ");
    scanf("%f", &e.amount);             // въвеждаме сума

    printf("Enter category: ");
    scanf("%s", e.category);            // въвеждаме категория

    printf("Enter description: ");
    scanf("%s", e.description);         // въвеждаме описанието

    expenses[expenseCount] = e;         // запис в масива
    expenseCount++;                     // увеличаваме брояча на разходи

    printf("Expense added successfully.\n");
}

/*
    Тази функция променя съществуващ разход
*/
void updateExpense() {
    int choice;                                         // декларираме променлива за избора на потребителя
    listExpenses();                                     // отпечатване на разходите

    printf("\nPlease enter the expense you wish to update (%d - %d):", 1, expenseCount);
    scanf("%d", &choice);                               // избора на потребителя от отпечатаните разходи
    if (choice <1 || choice > expenseCount) {           // проверка дали изборът е валиден
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expenseCount);
        return;
    }

    //Присвояваме новия разход в масива expenses на избрания от потребителя индекс
    Expense e;                                          // декларираме временен разход
    e.deleted = false;                                  // декларираме, че разходът не е маркиран за изтриване

    printf("Enter amount: ");
    scanf("%f", &e.amount);                             // въвеждаме сума

    printf("Enter category: ");
    scanf("%s", e.category);                            // въвеждаме категория

    printf("Enter description: ");
    scanf("%s", e.description);                         // въвеждаме описание

    expenses[choice-1] = e;                             // запис в масива
}

/*
    Тази функция трие избран разход
*/
void deleteExpense() {
    int choice;                                // декларираме променлива за избора на потребителя
    listExpenses();                            // отпечатване на разходите

    printf("\nPlease enter the expense number (%d - %d):", 1, expenseCount);
    scanf("%d", &choice);                      // избора на потребителя от отпечатаните разходи

    if (choice < 1 || choice > expenseCount) { // проверка дали изборът е валиден
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expenseCount);
        return;
    }

    expenses[choice-1].deleted = true;         // маркираме разходът за изтриване
}

/*
    Тази функция показва всички въведени разходи.
*/
void listExpenses() {

    if (expenseCount == 0) {                  // проверка дали списъкът е празен
        printf("No expenses recorded.\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {  // обхождане
        if (expenses[i].deleted) {            // проверка за разход маркиран за изтриване
            continue;
        }
        printf("\nExpense #%d\n", i + 1);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Category: %s\n", expenses[i].category);
        printf("Description: %s\n", expenses[i].description);
    }
}

/*
    Тази функция показва само разходите от определена категория.
*/
void filterByCategory() {

    char searchCategory[MAX_CATEGORY_LEN];                       // декларираме променлива за търсената категория
    bool atLeastOneMatchFound = false;                           // флаг за резултат

    printf("Enter category: ");
    scanf("%s", searchCategory);                                 // въвеждаме категорията

    for (int i = 0; i < expenseCount; i++) {
        if (expenses[i].deleted) {                               // проверка дали разход е маркиран за изтриване
            continue;
        }
        if (strcmp(expenses[i].category, searchCategory) == 0) { // сравняваме въведената категория със съществуващи категории
            printf("\nAmount: %.2f\n", expenses[i].amount);
            printf("Description: %s\n", expenses[i].description);
            atLeastOneMatchFound = true;
        }
    }

    if (!atLeastOneMatchFound) {                                 // ако няма резултат
        printf("No expenses found for this category.\n");
    }
}

/*
    Тази функция анализира разходите
*/
void analyzeExpenses() {

    if (expenseCount == 0) {                                 // проверка ако няма какво да анализираме
        printf("No expenses to analyze.\n");
        return;
    }

    float total = 0;                                         // декларираме променлива за общата сума
    float max = expenses[0].amount;                          // декларираме променлива за най-големия разход
    float min = expenses[0].amount;                          // декларираме променлива за най-малкия разход

    for (int i = 0; i < expenseCount; i++) {                 // обхождане
        if (expenses[i].deleted) {                           // проверка дали разход е маркиран за изтриване
            continue;
        }
        total += expenses[i].amount;                         // събиране на всички разходи

        if (expenses[i].amount > max) {                      // проверка за най - големия разход
            max = expenses[i].amount;
        }

        if (expenses[i].amount < min) {                      // проверка за най - малкия разход
            min = expenses[i].amount;
        }
    }

    printf("\n--- Analysis ---\n");
    printf("Total expenses: %.2f\n", total);
    printf("Average expense: %.2f\n", total / expenseCount); // изчисление на средна стойност на разходите
    printf("Largest expense: %.2f\n", max);
    printf("Smallest expense: %.2f\n", min);
}

/*
    Тази функция записва всички разходи във файл, за да се запазят.
*/
void saveExpensesToFile() {

    FILE *file = fopen(DATA_FILE, "w");   // отваряме файл за писане

    if (file == NULL) {                   // проверка за грешка
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        if (expenses[i].deleted) {        // проверка дали разход е маркиран за изтриване
            continue;
        }
        fprintf(file, "%.2f|%s|%s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].description); // записваме всичко
    }

    fclose(file);                         // затваряме файла
}

/*
    Тази функция зарежда разходите от файл при стартиране на програмата.
*/
void loadExpensesFromFile() {

    FILE *file = fopen(DATA_FILE, "r"); // отваряме файла за четене

    if (file == NULL) {                 // ако няма файл
        return;                         // просто излизаме
    }

    /* Докато текущият брояч expenseCount е по-малък от глобално определеният лимит
       и докато всеки изчетен ред от файла може да бъде разделен на три полета от данни
      (които се попълват в масива expenses, докато се четат)
    */
    while (expenseCount < MAX_EXPENSES &&
           fscanf(file, "%f|%[^|]|%[^\n]",
                  &expenses[expenseCount].amount,
                  expenses[expenseCount].category,
                  expenses[expenseCount].description) == 3) {
        expenseCount++;                 // увеличаваме брояча
    }

    fclose(file);                       // затваряме файла
}