/*
    Expense Tracker and Analyzer е конзолно приложение, което позволява на потребителя да въвежда, съхранява, трие, променя и анализира лични разходи.
    Всеки разход съдържа сума, категория и описание.
*/

#include <stdio.h>      // вход и изход
#include <string.h>     // работа с низове
#include <stdbool.h>    // работа с bool

/*
    Този блок дефинира константи, които използваме в цялата програма. Те са "видими" във всички функции на програмата.
    Така кода е по-четим, лесен за промяна и избягваме "магически числа".
*/
#define MAX_EXPENSES 1000           // максимален брой разходи (елементи в масива)
#define MAX_CATEGORY_LEN 30         // максимална дължина на категория
#define MAX_DESC_LEN 100            // максимална дължина на описание
#define DATA_FILE "expenses.csv"    // име на файла

/*
    Този блок дефинира структурата Expense.
    Тя описва как изглежда един разход.
    Вместо да държим отделни променливи за сума, категория и описание, ги обединяваме в структура и това е моделът на данните.
*/
typedef struct {
    float amount;                         // сума на разхода
    char category[MAX_CATEGORY_LEN];      // категория, без интервали
    char description[MAX_DESC_LEN];       // описание, без интервали
    bool deleted;                         // проверка дали даден разход е изтрит
} Expense;

/*
    Създаваме масив от MAX_EXPENSES елемента, в който ще държим записите за разходите.
    Това е статичен масив и всички елементи се създават в момента на инициализация на масива, но са празни.
 */
Expense expenses[MAX_EXPENSES];

/* 
  Брояч индикиращ броя активни записи на разходите. 
  Тъй като масивът е статичен от MAX_EXPENSES елемента, ние имаме нужда да пазим някъде колко реални записа има в този масив.
 */
int expense_count = 0;

/*
    Тук казваме на компилатора какви функции ще има по-надолу в кода.
*/
void create_expense();           // добавяне на разход
void update_expense();        // редакция на разход
void delete_expense();        // изтриване на разход
void list_expenses();         // показване на разходи
void show_deleted_expenses();   // показване на изтрити разходи
void filter_by_category();     // филтриране по категория
void search_by_description(); // търсене по описание
void analyze_expenses();      // анализ на разходи
void save_expenses_to_file();   // запис във файл
void load_expenses_from_file(); // зареждане от файл

/*
    Това е началната точка на програмата.
    Тук зареждаме данните от файла (ако има такива), показваме меню и обработваме избора на потребителя.
*/
int main() {
    int choice;                               // в тази променлива пазим избора на потребителя от менюто

    load_expenses_from_file();                   // зареждаме данни от файл (ако има такива) за да попълним масива с данни

    /* 
    Организираме безкраен цикъл, който ще бъде прекратен само с избор на Изход от менюто. 
    Целта е да може след всяко действие на потребителя програмата да се върне в главното меню
     */
    while (true) {
        printf("\n=== Expense Tracker and Analyzer ===\n");
        printf("1. Add new expense\n");
        printf("2. Update expense\n");
        printf("3. Delete expense\n");
        printf("4. List expenses\n");
        printf("5. Show deleted expenses\n");
        printf("6. Filter expenses by category\n");
        printf("7. Search by description\n");
        printf("8. Analyze expenses\n");
        printf("9. Save expenses\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);                 // четем избора от конзолата

        switch (choice) {                     // обработваме избора
            case 1:
                create_expense();                 // добавяне на разход
                break;
            case 2:
                update_expense();              // промяна на разход
                break;
            case 3:
                delete_expense();              // изтриване на разход
                break;
            case 4:
                list_expenses();               // изписване на всички разходи
                break;
            case 5:
                show_deleted_expenses();       // изписване на изтритите разходи
                break;
            case 6:
                filter_by_category();           // филтриране на разходи по категория
                break;
            case 7:
                search_by_description();       // търсене на разходи по въведено описание
                break;
            case 8:
                analyze_expenses();            // анализиране на всички разходи
                break;
            case 9:
                save_expenses_to_file();         // запазване на разходи във файл
                break;
            case 0:
                save_expenses_to_file();         // запис на разходи във файл преди изход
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
void create_expense() {

    if (expense_count >= MAX_EXPENSES) { // проверка за препълване на разходи
        printf("ERROR: Expense limit reached!\n");
        return;                         // излизане от функцията към менюто
    }

    Expense e;                          // декларираме временен разход
    e.deleted = false;                  // декларираме, че разходът не е маркиран за изтриване

    // Четем данните за разхода от конзолата директно в структурата
    printf("Enter amount: ");
    scanf("%f", &e.amount);

    printf("Enter category (Do not use spaces): ");
    // Използваме scanf вместо fgets, защото е по-лесно
    scanf("%s", e.category);

    printf("Enter description (Do not use spaces): ");
    // Използваме scanf вместо fgets, защото е по-лесно
    scanf("%s", e.description);

    expenses[expense_count] = e;         // запис в масива
    expense_count++;                     // увеличаваме брояча на разходи

    printf("Expense added successfully.\n");
}

/*
    Тази функция променя съществуващ разход
*/
void update_expense() {
    int choice;                                         // декларираме променлива за избора на потребителя
    list_expenses();                                     // отпечатване на разходите за да може потребителя да избере разход

    printf("\nPlease enter the expense you wish to update (%d - %d):", 1, expense_count);
    scanf("%d", &choice);                               // избора на потребителя от отпечатаните разходи
    if (choice <1 || choice > expense_count) {           // проверка дали изборът е валиден
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expense_count);
        return;
    }

    Expense e;                                          // декларираме временен разход
    e.deleted = false;                                  // декларираме, че разходът не е маркиран за изтриване

    // Четем данните за разхода от конзолата директно в структурата
    printf("Enter amount: ");
    scanf("%f", &e.amount);

    printf("Enter category: ");
    scanf("%s", e.category);

    printf("Enter description: ");
    scanf("%s", e.description);

    //Присвояваме новия разход в масива expenses на избрания от потребителя индекс (коригиран към масивният индекс с -1).
    //При тази операция се получава memory leak от старата структура, която е била на този index, но го игнорираме тъй като приложението е short lived.
    expenses[choice-1] = e;
}

/*
  Тъй като не работим с динамични масиви и няма лесен начин за изтриване на елемент от статичен масив, избираме стратегия
  да маркираме "изтритите" структури с булев флаг deleted и да ги прескачаме при всички действия, все едно не съществуват.
*/
void delete_expense() {
    int choice;                                // декларираме променлива за избора на потребителя
    list_expenses();                            // отпечатване на разходите

    printf("\nPlease enter the expense number (%d - %d):", 1, expense_count);
    scanf("%d", &choice);                      // избора на потребителя от отпечатаните разходи

    if (choice < 1 || choice > expense_count) { // проверка дали изборът е валиден
        printf("\nERROR: Invalid number! Expected between %d - %d\n", 1, expense_count);
        return;
    }

    expenses[choice-1].deleted = true;         // маркираме разходът за изтриване
    printf("Expense #%d deleted", choice);
}

/*
    Тази функция показва всички въведени разходи.
*/
void list_expenses() {

    if (expense_count == 0) {                  // проверка дали списъкът е празен
        printf("No expenses recorded.\n");
        return;
    }

    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].deleted) {            // прескачаме всички "изтрити" записи (маркирани като изтрити)
            continue;
        }
        printf("\nExpense #%d\n", i + 1);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Category: %s\n", expenses[i].category);
        printf("Description: %s\n", expenses[i].description);
    }
}

/*
    Тази функция показва всички изтрити разходи.
*/
void show_deleted_expenses() {
    int deleted_expenses_cnt = 0;   // Брояч за намерените изтрити записи
    // Проверяваме дали текущият запис е маркиран като изтрит
    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].deleted) {
            printf("\nExpense #%d\n", i + 1);
            printf("Amount: %.2f\n", expenses[i].amount);
            printf("Category: %s\n", expenses[i].category);
            printf("Description: %s\n", expenses[i].description);
            deleted_expenses_cnt++; // Увеличаваме брояча при намерен изтрит запис
        }
    }
    // Ако след края на цикъла броячът е 0, значи няма изтрити записи
    if (deleted_expenses_cnt == 0) {
        printf("No expenses deleted!\n");
    }
    else {
        printf("%d expenses marked as deleted\n", deleted_expenses_cnt);
    }
}

/*
    Тази функция показва само разходите от определена категория.
*/
void filter_by_category() {

    char search_category[MAX_CATEGORY_LEN];                       // декларираме променлива за търсената категория
    int category_matches_cnt = 0;                           // декларираме брояч за намерени разходи с дадената категория

    printf("Enter category (Do not use spaces): ");
    // Използваме scanf вместо fgets, защото е по - лесно
    scanf("%s", search_category);                                 // въвеждаме категорията

    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].deleted) {                               // прескачаме всички "изтрити" записи (маркирани като изтрити)
            continue;
        }
        // сравняваме въведената категория с категорията на всички разходи и ако са еднакви като стрингове, отпечатваме разхода
        if (strcmp(expenses[i].category, search_category) == 0) {
            printf("\nAmount: %.2f\n", expenses[i].amount);
            printf("Description: %s\n", expenses[i].description);
            category_matches_cnt++;
        }
    }
        printf("%d  expenses found for this category.\n", category_matches_cnt);
}

/*
    Тази функция показва само разходи с описание, съдържащо написаното от потребителя.
*/
void search_by_description() {
    char search_str[MAX_DESC_LEN];  // Променлива за съхранение на търсената дума/фраза
    int description_matches_cnt = 0;    // Брояч за намерените съвпадения

    printf("Enter search word (Do not use spaces): ");
    // Четем описанието за търсене.
    scanf("%s", search_str);

    for (int i = 0; i < expense_count; i++) {
        // Прескачаме разходите, които са маркирани като изтрити
        if (expenses[i].deleted) {
            continue;
        }
        /* 
           Използваме strstr, за да проверим дали search_str се съдържа някъде в описанието.
           Ако функцията върне стойност, различна от NULL, значи се съдържа.
        */
        if (strstr(expenses[i].description, search_str) != NULL) {
            printf("\nExpense #%d\n", i + 1);
            printf("Amount: %.2f\n", expenses[i].amount);
            printf("Category: %s\n", expenses[i].category);
            printf("Description: %s\n", expenses[i].description);
            description_matches_cnt++;
        }
    }
    // Информираме потребителя колко записа са намерени общо
    printf("%d  expenses found.\n", description_matches_cnt);
}

/*
    Тази функция анализира разходите
*/
void analyze_expenses() {

    if (expense_count == 0) {
        printf("No expenses to analyze.\n");
        return;
    }

    // Деклараме променливи използвани в анализа
    // Променлива за общата сума
    float total_expense = 0;
    // Променлива за най-големия разход
    float max_expense = expenses[0].amount;
    // Променлива за най-малкия разход
    float min_expense = expenses[0].amount;

    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].deleted) {                           // прескачаме всички "изтрити" записи (маркирани като изтрити)
            continue;
        }
        total_expense += expenses[i].amount;                         // събиране на всички разходи

        // ако текущият разход е по-голям от досега максимално откритият
        if (expenses[i].amount > max_expense) {
            // това значи, че текущият е максималният
            max_expense = expenses[i].amount;
        }

        // ако текущият разход е по-малък от досега минимално откритият
        if (expenses[i].amount < min_expense) {
            // това значи, че текущият е минималният
            min_expense = expenses[i].amount;
        }
    }

    printf("\n--- Analysis ---\n");
    printf("Total expenses: %.2f\n", total_expense);
    printf("Average expense: %.2f\n", total_expense / expense_count); // изчисление на средна стойност на разходите
    printf("Largest expense: %.2f\n", max_expense);
    printf("Smallest expense: %.2f\n", min_expense);
}

/*
    Тази функция записва всички разходи във файл, за да се запазят между отделните стартирания на програмата.
    Разходите се записват в следният формат:
    Всеки ред от файла представлява един разход
    Полетата на разхода във файла са разделени със знака pipe |
*/
void save_expenses_to_file() {

    FILE *file = fopen(DATA_FILE, "w");   // отваряме файл за писане

    if (file == NULL) {                   // проверка за грешка
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].deleted) {        // прескачаме всички "изтрити" записи (маркирани като изтрити)
            continue;
        }
        fprintf(file, "%.2f|%s|%s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].description); // записваме текущият елемент от масива във файла
    }

    fclose(file);                         // затваряме файла
}

/*
    Тази функция зарежда разходите от файл при стартиране на програмата.
*/
void load_expenses_from_file() {

    FILE *file = fopen(DATA_FILE, "r"); // опит за отваряме файла за четене

    if (file == NULL) {                 // ако не сме успяли да го отворим
        return;                         // просто излизаме
    }

    /* Докато текущият брояч expenseCount е по-малък от глобално определеният лимит
       и докато всеки изчетен ред от файла може да бъде разделен на три полета от данни
      (които се попълват в масива expenses, докато се четат)
    */
    while (expense_count < MAX_EXPENSES &&
           fscanf(file, "%f|%[^|]|%[^\n]",
                  &expenses[expense_count].amount,
                  expenses[expense_count].category,
                  expenses[expense_count].description) == 3) {
        expense_count++;                 // увеличаваме брояча
    }

    fclose(file);                       // затваряме файла
}