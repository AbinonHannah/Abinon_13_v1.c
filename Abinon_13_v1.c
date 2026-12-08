#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define NAME_LEN  50
#define BRAND_LEN 50

void readLine(const char prompt[], char buffer[], int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';  
}

int readInt(const char prompt[]) {
    char line[40];
    int value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1 && value >= 0)
            return value;
        printf("  Invalid input. Enter a whole number (0 or more).\n");
    }
}

void toLowerStr(const char src[], char dest[]) {
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = (char)tolower((unsigned char)src[i]);
    dest[i] = '\0';
}

void addMedicine(char names[][NAME_LEN], char brands[][BRAND_LEN],
                 int quantities[], int *count) {
    char tmp[NAME_LEN];
    char lowTmp[NAME_LEN], lowCur[NAME_LEN];
    int i;

    if (*count >= MAX_ITEMS) {
        printf("  Stock list is full.\n");
        return;
    }

    readLine("  Medicine name : ", tmp, NAME_LEN);
    if (strlen(tmp) == 0) {
        printf("  Name cannot be empty.\n");
        return;
    }

    toLowerStr(tmp, lowTmp);
    for (i = 0; i < *count; i++) {
        toLowerStr(names[i], lowCur);
        if (strcmp(lowTmp, lowCur) == 0) {
            printf("  '%s' already exists in the list.\n", names[i]);
            return;
        }
    }

    strcpy(names[*count], tmp);
    readLine("  Brand         : ", brands[*count], BRAND_LEN);
    quantities[*count] = readInt("  Quantity      : ");
    (*count)++;
    printf("  Medicine added.\n");
}

void displayAll(char names[][NAME_LEN], char brands[][BRAND_LEN],
                int quantities[], int count) {
    int i;
    if (count == 0) {
        printf("  No medicines in stock.\n");
        return;
    }
    printf("\n  %-4s %-25s %-20s %8s\n", "No.", "Medicine Name", "Brand", "Quantity");
    printf("  ------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("  %-4d %-25s %-20s %8d\n", i + 1, names[i], brands[i], quantities[i]);
}

void searchByPartialName(char names[][NAME_LEN], char brands[][BRAND_LEN],
                         int quantities[], int count) {
    char keyword[NAME_LEN], lowKey[NAME_LEN], lowName[NAME_LEN];
    int i, found = 0;

    readLine("  Enter part of the medicine name: ", keyword, NAME_LEN);
    if (strlen(keyword) == 0) {
        printf("  Search keyword cannot be empty.\n");
        return;
    }
    toLowerStr(keyword, lowKey);

    printf("\n  %-4s %-25s %-20s %8s\n", "No.", "Medicine Name", "Brand", "Quantity");
    printf("  ------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        toLowerStr(names[i], lowName);
        if (strstr(lowName, lowKey) != NULL) {
            printf("  %-4d %-25s %-20s %8d\n", i + 1, names[i], brands[i], quantities[i]);
            found++;
        }
    }
    if (found == 0)
        printf("  No medicine matches \"%s\".\n", keyword);
    else
        printf("  %d match(es) found.\n", found);
}

void updateQuantity(char names[][NAME_LEN], int quantities[], int count) {
    int n;
    if (count == 0) { printf("  No medicines in stock.\n"); return; }
    n = readInt("  Enter item number to update: ");
    if (n < 1 || n > count) { printf("  Invalid item number.\n"); return; }
    quantities[n - 1] = readInt("  New quantity: ");
    printf("  Quantity of %s updated.\n", names[n - 1]);
}

void deleteMedicine(char names[][NAME_LEN], char brands[][BRAND_LEN],
                    int quantities[], int *count) {
    int n, i;
    if (*count == 0) { printf("  No medicines in stock.\n"); return; }
    n = readInt("  Enter item number to delete: ");
    if (n < 1 || n > *count) { printf("  Invalid item number.\n"); return; }

    printf("  Deleted %s.\n", names[n - 1]);
    for (i = n - 1; i < *count - 1; i++) {      
        
        strcpy(names[i],  names[i + 1]);
        strcpy(brands[i], brands[i + 1]);
        quantities[i] = quantities[i + 1];
    }
    (*count)--;
}

int main(void) {
    char names[MAX_ITEMS][NAME_LEN];
    char brands[MAX_ITEMS][BRAND_LEN];
    int  quantities[MAX_ITEMS];
    int  count = 0;
    int  choice;

    do {
        printf("\n===== PHARMACY STOCK LIST (Phase 1: Arrays) =====\n");
        printf("  1. Add medicine\n");
        printf("  2. Display all medicines\n");
        printf("  3. Search by partial medicine name\n");
        printf("  4. Update quantity\n");
        printf("  5. Delete medicine\n");
        printf("  0. Exit\n");
        choice = readInt("Choose: ");

        switch (choice) {
            case 1: addMedicine(names, brands, quantities, &count);          break;
            case 2: displayAll(names, brands, quantities, count);            break;
            case 3: searchByPartialName(names, brands, quantities, count);   break;
            case 4: updateQuantity(names, quantities, count);                break;
            case 5: deleteMedicine(names, brands, quantities, &count);       break;
            case 0: printf("Goodbye!\n");                                    break;
            default: printf("  Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}