#include <stdio.h>
#include <string.h>

/*
    Константи (макроси)
    ------------------
    Използваме #define вместо "магически числа" в кода,
    за да:
    - подобрим четимостта
    - улесним бъдещи промени
*/
#define MAX_EXPENSES 1000        // Максимален брой разходи
#define MAX_CATEGORY_LEN 30      // Максимална дължина на категория
#define MAX_DESC_LEN 100         // Максимална дължина на описание
#define DATA_FILE "expenses.txt" // Име на файла за запис/четене

/*
    Структура Expense
    -----------------
    Структурата обединява няколко различни типа данни
    в една логическа единица.

    В случая: един разход се състои от:
    - сума (float)
    - категория (низ)
    - описание (низ)

    Това е класически пример за използване на struct,
    изучаван в C.
*/
typedef struct {
    float amount;                         // Сума на разхода
    char category[MAX_CATEGORY_LEN];      // Категория (Food, Rent и т.н.)
    char description[MAX_DESC_LEN];       // Кратко описание
} Expense;

/*
    Глобални променливи
    ------------------
    expenses      -> масив от разходи
    expenseCount  -> реален брой въведени разходи

    Глобални са, за да бъдат достъпни
    от всички функции без нужда от
    подаване като аргументи.
*/
Expense expenses[MAX_EXPENSES];
int expenseCount = 0;

/*
    Декларации на функции
    --------------------
    Това позволява main() да бъде разположена
    преди реалните дефиниции на функциите.
*/
void addExpense();
void listExpenses();
void saveExpensesToFile();
void loadExpensesFromFile();
void analyzeExpenses();
void filterByCategory();

/*
    main()
    ------
    Главната функция на програмата.

    Съдържа:
    - безкраен цикъл (while)
    - меню
    - switch-case за избор на действие
*/
int main() {
    int choice;

    /*
        При стартиране на програмата
        автоматично зареждаме разходите
        от файл (ако такъв съществува).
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
            switch-case е по-подходящ
            от поредица от if-else при
            менюта с фиксирани опции.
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
                    При изход запазваме данните,
                    за да не се загубят.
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
    addExpense()
    ------------
    Добавя нов разход към масива expenses.
*/
void addExpense() {
    /*
        Проверка дали не сме достигнали
        максималния капацитет на масива.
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
        fgets() се използва вместо scanf,
        защото позволява въвеждане на интервали.
    */
    printf("Enter description: ");
    getchar(); // Изчистваме '\n' от входния буфер
    fgets(e.description, MAX_DESC_LEN, stdin);

    /*
        Премахваме новия ред, който fgets добавя
    */
    e.description[strcspn(e.description, "\n")] = '\0';

    /*
        Добавяме новия разход в масива
        и увеличаваме брояча.
    */
    expenses[expenseCount] = e;
    expenseCount++;

    printf("Expense added successfully.\n");
}

/*
    listExpenses()
    --------------
    Показва всички записани разходи.
*/
void listExpenses() {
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
    saveExpensesToFile()
    -------------------
    Записва всички разходи във файл.

    Използваме текстов файл,
    защото е лесен за четене и дебъгване.
*/
void saveExpensesToFile() {
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        fprintf(file, "%.2f %s %s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].description);
    }

    fclose(file);
    printf("Expenses saved successfully.\n");
}

/*
    loadExpensesFromFile()
    ---------------------
    Зарежда разходите от файл при стартиране.
*/
void loadExpensesFromFile() {
    FILE *file = fopen(DATA_FILE, "r");

    /*
        Ако файлът не съществува,
        това не е грешка при първо стартиране.
    */
    if (file == NULL) {
        return;
    }

    /*
        fscanf чете данни до края на файла.
    */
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
    analyzeExpenses()
    -----------------
    Извършва базов анализ:
    - обща сума
    - средна стойност
    - най-голям разход
*/
void analyzeExpenses() {
    if (expenseCount == 0) {
        printf("No expenses to analyze.\n");
        return;
    }

    float total = 0;
    float maxExpense = expenses[0].amount;

    for (int i = 0; i < expenseCount; i++) {
        total += expenses[i].amount;

        if (expenses[i].amount > maxExpense) {
            maxExpense = expenses[i].amount;
        }
    }

    printf("\n--- Expense Analysis ---\n");
    printf("Total expenses: %.2f\n", total);
    printf("Average expense: %.2f\n", total / expenseCount);
    printf("Highest expense: %.2f\n", maxExpense);
}

/*
    filterByCategory()
    ------------------
    Показва само разходите от дадена категория.
*/
void filterByCategory() {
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
