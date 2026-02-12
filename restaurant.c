#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum limits
#define MAX_RESTAURANTS 10000
#define MAX_STRING 256

// Restaurant data structure
typedef struct {
    char restaurantName[MAX_STRING];
    char city[MAX_STRING];
    int costForTwo;
    char currency[MAX_STRING];
    int priceRange;
    float rating;
    char ratingText[MAX_STRING];
    int votes;
} Restaurant;

// Global variables
Restaurant restaurants[MAX_RESTAURANTS];
int totalRestaurants = 0;

// Function prototypes
int readCSV(const char* filename);
void displayData();
void searchData();
void sortData();
void exportData();
void printRestaurant(Restaurant r);
void printHeader();
void toLowerCase(char* str);
void swap(Restaurant* a, Restaurant* b);
int partition(Restaurant arr[], int low, int high, int column, int isAsc);
void quickSort(Restaurant arr[], int low, int high, int column, int isAsc);

// ==================== MAIN FUNCTION ====================
int main() {
    // Read CSV file
    printf("Loading data from restaurant(in).csv...\n");
    if (readCSV("restaurant(in).csv") == 0) {
        printf("Error: Could not read file!\n");
        return 1;
    }
    printf("Successfully loaded %d restaurants!\n\n", totalRestaurants);
    
    int choice;
    while (1) {
        printf("========================================\n");
        printf("   RESTAURANT MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("What do you want to do?\n");
        printf("1. Display data\n");
        printf("2. Search Data\n");
        printf("3. Sort Data\n");
        printf("4. Export Data\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline
        
        printf("\n");
        
        switch (choice) {
            case 1:
                displayData();
                break;
            case 2:
                searchData();
                break;
            case 3:
                sortData();
                break;
            case 4:
                exportData();
                break;
            case 5:
                printf("Thank you for using Restaurant Management System!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n\n");
        }
    }
    
    return 0;
}

// ==================== FUNCTION 1: READ CSV FILE ====================
// This function reads the CSV file and stores data into the array
int readCSV(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }
    
    char line[2048];
    // Skip header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }
    
    totalRestaurants = 0;
    while (fgets(line, sizeof(line), file) && totalRestaurants < MAX_RESTAURANTS) {
        // Remove newline and carriage return
        line[strcspn(line, "\r\n")] = 0;
        
        // Skip empty lines
        if (strlen(line) == 0) continue;
        
        char lineCopy[2048];
        strcpy(lineCopy, line);
        
        char* token;
        int field = 0;
        
        token = strtok(lineCopy, ",");
        while (token != NULL && field < 8) {
            // Trim whitespace
            while (*token == ' ') token++;
            
            switch (field) {
                case 0:
                    strncpy(restaurants[totalRestaurants].restaurantName, token, MAX_STRING - 1);
                    restaurants[totalRestaurants].restaurantName[MAX_STRING - 1] = '\0';
                    break;
                case 1:
                    strncpy(restaurants[totalRestaurants].city, token, MAX_STRING - 1);
                    restaurants[totalRestaurants].city[MAX_STRING - 1] = '\0';
                    break;
                case 2:
                    restaurants[totalRestaurants].costForTwo = atoi(token);
                    break;
                case 3:
                    strncpy(restaurants[totalRestaurants].currency, token, MAX_STRING - 1);
                    restaurants[totalRestaurants].currency[MAX_STRING - 1] = '\0';
                    break;
                case 4:
                    restaurants[totalRestaurants].priceRange = atoi(token);
                    break;
                case 5:
                    restaurants[totalRestaurants].rating = atof(token);
                    break;
                case 6:
                    strncpy(restaurants[totalRestaurants].ratingText, token, MAX_STRING - 1);
                    restaurants[totalRestaurants].ratingText[MAX_STRING - 1] = '\0';
                    break;
                case 7:
                    restaurants[totalRestaurants].votes = atoi(token);
                    break;
            }
            field++;
            token = strtok(NULL, ",");
        }
        
        // Only increment if we got all fields
        if (field >= 8) {
            totalRestaurants++;
        }
    }
    
    fclose(file);
    return 1;
}

// ==================== FUNCTION 2: DISPLAY DATA ====================
// This function displays n rows of restaurant data
void displayData() {
    int n;
    printf("Number of rows: ");
    scanf("%d", &n);
    getchar();
    
    if (n <= 0) {
        printf("Error: Number of rows must be a positive integer!\n\n");
        return;
    }
    
    // If n > total, display all
    if (n > totalRestaurants) {
        n = totalRestaurants;
    }
    
    printf("\n");
    printHeader();
    for (int i = 0; i < n; i++) {
        printRestaurant(restaurants[i]);
    }
    printf("\n");
}

// ==================== FUNCTION 3: SEARCH DATA ====================
// This function searches for restaurants based on column and query value (case-sensitive)
void searchData() {
    char column[MAX_STRING];
    char query[MAX_STRING];
    int found = 0;
    
    printf("Choose column: ");
    if (fgets(column, sizeof(column), stdin) == NULL) {
        printf("Error reading input!\n\n");
        return;
    }
    column[strcspn(column, "\n")] = 0;
    
    printf("What data do you want to find? ");
    if (fgets(query, sizeof(query), stdin) == NULL) {
        printf("Error reading input!\n\n");
        return;
    }
    query[strcspn(query, "\n")] = 0;
    
    printf("\n");
    
    // Determine which column to search
    int columnIndex = -1;
    if (strcmp(column, "Restaurant Name") == 0 || strcmp(column, "Restaurant name") == 0) {
        columnIndex = 0;
    } else if (strcmp(column, "City") == 0) {
        columnIndex = 1;
    } else if (strcmp(column, "Currency") == 0) {
        columnIndex = 3;
    } else if (strcmp(column, "Rating text") == 0) {
        columnIndex = 6;
    }
    
    if (columnIndex == -1) {
        printf("Error: Invalid column name!\n\n");
        return;
    }
    
    // Search for matching data - print directly to avoid memory issues
    int resultCount = 0;
    
    for (int i = 0; i < totalRestaurants; i++) {
        int match = 0;
        
        switch (columnIndex) {
            case 0:
                if (strcmp(restaurants[i].restaurantName, query) == 0) match = 1;
                break;
            case 1:
                if (strcmp(restaurants[i].city, query) == 0) match = 1;
                break;
            case 3:
                if (strcmp(restaurants[i].currency, query) == 0) match = 1;
                break;
            case 6:
                if (strcmp(restaurants[i].ratingText, query) == 0) match = 1;
                break;
        }
        
        if (match) {
            if (resultCount == 0) {
                printHeader();
            }
            printRestaurant(restaurants[i]);
            resultCount++;
            found = 1;
        }
    }
    
    if (!found) {
        printf("Data not found!\n");
    }
    printf("\n");
}

// ==================== FUNCTION 4: SORT DATA ====================
// This function sorts data by specified column and order, then displays first 10 rows
void sortData() {
    char column[MAX_STRING];
    char order[MAX_STRING];
    
    printf("Choose column: ");
    if (fgets(column, sizeof(column), stdin) == NULL) {
        printf("Error reading input!\n\n");
        return;
    }
    column[strcspn(column, "\n")] = 0;
    
    printf("Sort ascending (asc) or descending (desc)? ");
    if (fgets(order, sizeof(order), stdin) == NULL) {
        printf("Error reading input!\n\n");
        return;
    }
    order[strcspn(order, "\n")] = 0;
    
    // Convert order to lowercase for comparison
    char orderLower[MAX_STRING];
    strcpy(orderLower, order);
    toLowerCase(orderLower);
    
    int isAsc = (strcmp(orderLower, "asc") == 0) ? 1 : 0;
    
    // Determine column index
    int columnIndex = -1;
    if (strcmp(column, "Restaurant Name") == 0 || strcmp(column, "Restaurant name") == 0) {
        columnIndex = 0;
    } else if (strcmp(column, "City") == 0) {
        columnIndex = 1;
    } else if (strcmp(column, "Cost for two") == 0) {
        columnIndex = 2;
    } else if (strcmp(column, "Rating") == 0) {
        columnIndex = 5;
    } else if (strcmp(column, "Rating text") == 0) {
        columnIndex = 6;
    } else if (strcmp(column, "Votes") == 0) {
        columnIndex = 7;
    }
    
    if (columnIndex == -1) {
        printf("\nError: Invalid column name!\n\n");
        return;
    }
    
    // Allocate memory dynamically for sorted data
    Restaurant* sortedData = (Restaurant*)malloc(totalRestaurants * sizeof(Restaurant));
    if (sortedData == NULL) {
        printf("\nError: Memory allocation failed!\n\n");
        return;
    }
    
    // Copy data to sorted array
    for (int i = 0; i < totalRestaurants; i++) {
        sortedData[i] = restaurants[i];
    }
    
    // Sort using Quick Sort
    quickSort(sortedData, 0, totalRestaurants - 1, columnIndex, isAsc);
    
    // Display first 10 rows
    printf("\n");
    printHeader();
    int displayCount = (totalRestaurants < 10) ? totalRestaurants : 10;
    for (int i = 0; i < displayCount; i++) {
        printRestaurant(sortedData[i]);
    }
    printf("\n");
    
    // Free allocated memory
    free(sortedData);
}

// ==================== FUNCTION 5: EXPORT DATA ====================
// This function exports current data to a CSV file
void exportData() {
    char filename[MAX_STRING];
    
    printf("File name: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;
    
    // Add .csv extension if not present
    char fullFilename[MAX_STRING];
    if (strstr(filename, ".csv") == NULL) {
        sprintf(fullFilename, "%s.csv", filename);
    } else {
        strcpy(fullFilename, filename);
    }
    
    FILE* file = fopen(fullFilename, "w");
    if (file == NULL) {
        printf("Error: Could not create file!\n\n");
        return;
    }
    
    // Write header
    fprintf(file, "Restaurant Name,City,Cost for two,Currency,Price range,Rating,Rating text,Votes\n");
    
    // Write data
    for (int i = 0; i < totalRestaurants; i++) {
        fprintf(file, "%s,%s,%d,%s,%d,%.1f,%s,%d\n",
                restaurants[i].restaurantName,
                restaurants[i].city,
                restaurants[i].costForTwo,
                restaurants[i].currency,
                restaurants[i].priceRange,
                restaurants[i].rating,
                restaurants[i].ratingText,
                restaurants[i].votes);
    }
    
    fclose(file);
    printf("Data successfully written to file %s!\n\n", fullFilename);
}

// ==================== HELPER FUNCTIONS ====================

// Print table header
void printHeader() {
    printf("%-30s %-20s %-15s %-20s %-12s %-8s %-15s %-8s\n",
           "Restaurant Name", "City", "Cost for two", "Currency", 
           "Price range", "Rating", "Rating text", "Votes");
    printf("---------------------------------------------------------------------------------------------------------------------\n");
}

// Print single restaurant data
void printRestaurant(Restaurant r) {
    printf("%-30s %-20s %-15d %-20s %-12d %-8.1f %-15s %-8d\n",
           r.restaurantName, r.city, r.costForTwo, r.currency,
           r.priceRange, r.rating, r.ratingText, r.votes);
}

// Convert string to lowercase
void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Swap two restaurants
void swap(Restaurant* a, Restaurant* b) {
    Restaurant temp = *a;
    *a = *b;
    *b = temp;
}

// Partition function for Quick Sort
int partition(Restaurant arr[], int low, int high, int column, int isAsc) {
    Restaurant pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        int shouldSwap = 0;
        
        switch (column) {
            case 0: // Restaurant Name
                shouldSwap = isAsc ? 
                    (strcmp(arr[j].restaurantName, pivot.restaurantName) <= 0) :
                    (strcmp(arr[j].restaurantName, pivot.restaurantName) >= 0);
                break;
            case 1: // City
                shouldSwap = isAsc ?
                    (strcmp(arr[j].city, pivot.city) <= 0) :
                    (strcmp(arr[j].city, pivot.city) >= 0);
                break;
            case 2: // Cost for two
                shouldSwap = isAsc ?
                    (arr[j].costForTwo <= pivot.costForTwo) :
                    (arr[j].costForTwo >= pivot.costForTwo);
                break;
            case 5: // Rating
                shouldSwap = isAsc ?
                    (arr[j].rating <= pivot.rating) :
                    (arr[j].rating >= pivot.rating);
                break;
            case 6: // Rating text
                shouldSwap = isAsc ?
                    (strcmp(arr[j].ratingText, pivot.ratingText) <= 0) :
                    (strcmp(arr[j].ratingText, pivot.ratingText) >= 0);
                break;
            case 7: // Votes
                shouldSwap = isAsc ?
                    (arr[j].votes <= pivot.votes) :
                    (arr[j].votes >= pivot.votes);
                break;
        }
        
        if (shouldSwap) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Quick Sort implementation
void quickSort(Restaurant arr[], int low, int high, int column, int isAsc) {
    if (low < high) {
        int pi = partition(arr, low, high, column, isAsc);
        quickSort(arr, low, pi - 1, column, isAsc);
        quickSort(arr, pi + 1, high, column, isAsc);
    }
}