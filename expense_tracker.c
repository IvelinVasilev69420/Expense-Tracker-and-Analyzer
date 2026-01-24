/*
Expense Tracker and Analyzer е конзолно приложение, което позволява на потребителя да въвежда, съхранява и анализира лични разходи.
Всеки разход съдържа сума, категория и описание.
Програмата предлага меню за:
- Добавяне и преглед на разходи
- Запазване и зареждане на данни от файл
- Базов анализ като обща сума, среден разход и най-голям разход.
*/

#include <stdio.h>      // вход и изход (printf, scanf)
#include <string.h>    // работа с низове (strcmp, strcspn)

/*
    ==================================================
    КОНСТАНТИ (MACROS)
    ==================================================

    Този блок дефинира константи, които използваме в цялата програма.
    Така кода е по-четим, лесен за промяна и избягваме "магически числа".
*/
#define MAX_EXPENSES 1000        // максимален брой разходи (елементи в масива)
#define MAX_CATEGORY_LEN 30      // дължина на категория
#define MAX_DESC_LEN 100         // дължина на описание
#define DATA_FILE "expenses.csv" // име на файла

/*
    ==================================================
    STRUCT Expense
    ==================================================

    Този блок дефинира структурата Expense.

    Структурата описва как изглежда един разход.
    Вместо да държим отделни променливи за сума, категория и описание, ги обединяваме в struct, което прави кода по-близък до реалния модел на данните.
*/
typedef struct {
    float amount;                         // сума на разхода
    char category[MAX_CATEGORY_LEN];      // категория като текст
    char description[MAX_DESC_LEN];       // описание като текст
    bool deleted;                         // изтрит ли е този запис
} Expense;

/*
    =================================================
    ГЛОБАЛНИ ДАННИ
    ==================================================

    expenses са масив от всички разходи.
    expenseCount са колко разхода реално имаме.
    Те са глобални, за да могат всички функции да работят с едни и същи данни.
*/
Expense expenses[MAX_EXPENSES];  // масив с разходи
int expenseCount = 0;            // брой въведени разходи

/*
    ==================================================
    ДЕКЛАРАЦИИ НА ФУНКЦИИ
    ==================================================

    Тук казваме на компилатора какви функции ще има по-надолу в кода.
*/
void addExpense();          // добавяне на разход
void listExpenses();        // показване на разходи
void saveExpensesToFile();  // запис във файл
void loadExpensesFromFile();// зареждане от файл
void analyzeExpenses();     // анализ на разходи
void filterByCategory();    // филтриране по категория
void deleteExpense();       // изтриване на разход
void updateExpense();       // редакция на разход

/*
    =================================================
    MAIN FUNCTION
    ==================================================

    Това е началната точка на програмата.
    Тук зареждаме данните от файл, показваме меню и управляваме избора на потребителя.
*/
int main() {
    int choice;             // избор от менюто

    loadExpensesFromFile(); // зареждаме данни от файл

    while (true) {             // безкраен цикъл
        printf("\n=== Expense Tracker and Analyzer ===\n");
        printf("1. Add new expense\n");
        printf("2. List all expenses\n");
        printf("3. Analyze expenses\n");
        printf("4. Filter by category\n");
        printf("5. Save expenses\n");
        printf("6. Delete expense\n");
        printf("7. Update expense\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);   // четем избора

        switch (choice) {       // обработка на избора
            case 1:
                addExpense();   // добавяне
                break;
            case 2:
                listExpenses(); // показване
                break;
            case 3:
                analyzeExpenses();// анализ
                break;
            case 4:
                filterByCategory();// филтър
                break;
            case 5:
                saveExpensesToFile();// запис
                break;
            case 6:
                deleteExpense();// триене
                break;
            case 7:
                updateExpense();// коригиране
                break;
            case 0:
                saveExpensesToFile();// запис преди изход
                printf("Goodbye!\n");
                return 0;       // край на програмата
            default:
                printf("Invalid option!\n");
        }
    }
}

/*
    ==================================================
    addExpense()
    ==================================================

    Тази функция въвежда нов разход от потребителя и го добавя в масива expenses.
*/
void addExpense() {

    if (expenseCount >= MAX_EXPENSES) { // проверка за препълване
        printf("Expense limit reached!\n");
        return;                         // излизане от функцията
    }

    Expense e;                          // временен разход
    e.deleted = false;

    printf("Enter amount: ");
    scanf("%f", &e.amount);             // въвеждаме сума

    printf("Enter category: ");
    scanf("%s", e.category);            // въвеждаме категория

    printf("Enter description: ");
    scanf("%s", e.description);            // въвеждаме категория

    expenses[expenseCount] = e;         // запис в масива
    expenseCount++;                     // увеличаваме брояча

    printf("Expense added successfully.\n");
}

/*
    ==================================================
    listExpenses()
    ==================================================

    Тази функция показва всички въведени разходи.
*/
void listExpenses() {

    if (expenseCount == 0) {            // проверка за празен списък
        printf("No expenses recorded.\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) { // обхождане
        if (expenses[i].deleted) {
            continue;
        }
        printf("\nExpense #%d\n", i + 1);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Category: %s\n", expenses[i].category);
        printf("Description: %s\n", expenses[i].description);
    }
}

/*
    ==================================================
    saveExpensesToFile()
    ==================================================

    Тази функция записва всички разходи във файл, за да се запазят.
*/
void saveExpensesToFile() {

    FILE *file = fopen(DATA_FILE, "w"); // отваряме файл за писане

    if (file == NULL) {                 // проверка за грешка
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        if (expenses[i].deleted) {
            continue;
        }
        fprintf(file, "%.2f|%s|%s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].description);
        // записваме всичко
    }

    fclose(file);                       // затваряме файла
}

/*
    ==================================================
    loadExpensesFromFile()
    ==================================================

    Тази функция зарежда разходите от файл при стартиране на програмата.
*/
void loadExpensesFromFile() {

    FILE *file = fopen(DATA_FILE, "r"); // отваряме за четене

    if (file == NULL) {                 // ако няма файл
        return;                         // просто излизаме
    }

    // Докато текущият брояч expenseCount е по-малък от глобално определеният лимит
    // и докато всеки изчетен ред от файла може да бъде разделен на три полета от данни
    // (които се попълват в масива expenses, докато се четат)
    while (expenseCount < MAX_EXPENSES &&
           fscanf(file, "%f|%[^|]|%[^\n]",
                  &expenses[expenseCount].amount,
                  expenses[expenseCount].category,
                  expenses[expenseCount].description) == 3) {
        expenseCount++;                 // увеличаваме брояча
    }

    fclose(file);                       // затваряме файла
}

/*
    ==================================================
    analyzeExpenses()
    ==================================================

    Тази функция прави базов анализ на обща сума, средна стойност и най-голям разход.
*/
void analyzeExpenses() {

    if (expenseCount == 0) {            // няма какво да анализираме
        printf("No expenses to analyze.\n");
        return;
    }

    float total = 0;                    // обща сума
    float max = expenses[0].amount;     // най-голям разход
    float min = expenses[0].amount;     // най-малък разход

    for (int i = 0; i < expenseCount; i++) { // обхождане
        if (expenses[i].deleted) {
            continue;
        }
        total += expenses[i].amount;    // събиране

        if (expenses[i].amount > max) { // проверка за максимум
            max = expenses[i].amount;
        }

        if (expenses[i].amount < min) {
            min = expenses[i].amount;
        }
    }

    printf("\n--- Analysis ---\n");
    printf("Total expenses: %.2f\n", total);
    printf("Average expense: %.2f\n", total / expenseCount);
    printf("Largest expense: %.2f\n", max);
    printf("Smallest expense: %.2f\n", min);
}

/*
    ==================================================
    filterByCategory()
    ==================================================

    Тази функция показва само разходите от определена категория.
*/
void filterByCategory() {

    char searchCategory[MAX_CATEGORY_LEN]; // търсена категория
    bool atLeastOneMatchFound = false;                         // флаг за резултат

    printf("Enter category: ");
    scanf("%s", searchCategory);           // въвеждаме категория

    for (int i = 0; i < expenseCount; i++) {
        if (expenses[i].deleted) {
            continue;
        }
        if (strcmp(expenses[i].category, searchCategory) == 0) { // сравнение
            printf("\nAmount: %.2f\n", expenses[i].amount);
            printf("Description: %s\n", expenses[i].description);
            atLeastOneMatchFound = true;
        }
    }

    if (!atLeastOneMatchFound) {                          // ако няма резултат
        printf("No expenses found for this category.\n");
    }
}

void deleteExpense() {
    //Отпечатай expenses
    int choice;
    listExpenses();
    //User input on index for deletion
    printf("\nPlease enter the expense number (%d - %d):", 1, expenseCount);
    scanf("%d", &choice);
    //Check that input index is between 0 and expenseCount - print error if not
    if (choice < 1 || choice > expenseCount) {
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expenseCount);
        return;
    }
    //Mark array element at this index as deleted
    expenses[choice-1].deleted = true;
}

void updateExpense() {
    //Отпечатай expenses
    //User input for update
    //Check whether input is valid
    //User input for new expense
    int choice;
    listExpenses();
    printf("\nPlease enter the expense you wish to update (%d - %d):", 1, expenseCount);
    scanf("%d", &choice);
    if (choice <1 || choice > expenseCount) {
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expenseCount);
        return;
    }
    //Assign the new expense in expenses array to the user chosen index
    Expense e;                          // временен разход
    e.deleted = false;
    printf("Enter amount: ");
    scanf("%f", &e.amount);             // въвеждаме сума

    printf("Enter category: ");
    scanf("%s", e.category);            // въвеждаме категория

    printf("Enter description: ");
    getchar();                          // чисти '\n'
    fgets(e.description, MAX_DESC_LEN, stdin); // чете описание

    e.description[strcspn(e.description, "\n")] = '\0'; // маха нов ред

    expenses[choice-1] = e;         // запис в масива
}
