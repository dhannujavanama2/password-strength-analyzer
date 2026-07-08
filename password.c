#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if password was already used
int isPasswordUsed(char password[]) {
    FILE *file = fopen("passwords.txt", "r");
    char stored[100];

    if (file == NULL)
        return 0;

    while (fscanf(file, "%s", stored) != EOF) {
        if (strcmp(password, stored) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

// Function to save password
void savePassword(char password[]) {
    FILE *file = fopen("passwords.txt", "a");
    if (file != NULL) {
        fprintf(file, "%s\n", password);
        fclose(file);
    }
}

int main() {
    char password[100];
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    printf("Enter password: ");
    scanf("%s", password);

    // Check if password already used
    if (isPasswordUsed(password)) {
        printf("\n❌ Password already used! Try a new one.\n");
        return 0;
    }

    int len = strlen(password);

    // Analyze password
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else hasSpecial = 1;
    }

    int score = hasUpper + hasLower + hasDigit + hasSpecial;

    printf("\n--- Password Analysis ---\n");

    // Strength check
    if (len < 6 || score <= 2) {
        printf("Strength: Weak ❌\n");
    } 
    else if (score == 3) {
        printf("Strength: Medium ⚠️\n");
    } 
    else {
        printf("Strength: Strong ✅\n");
    }

    // Suggestions
    printf("\nSuggestions:\n");

    if (len < 8)
        printf("- Increase length to at least 8 characters\n");
    if (!hasUpper)
        printf("- Add uppercase letters\n");
    if (!hasLower)
        printf("- Add lowercase letters\n");
    if (!hasDigit)
        printf("- Include numbers\n");
    if (!hasSpecial)
        printf("- Add special characters (e.g., @, #, $)\n");

    if (len >= 8 && score == 4)
        printf("- Your password is strong. Good job!\n");

    // Save password
    savePassword(password);

    return 0;
}