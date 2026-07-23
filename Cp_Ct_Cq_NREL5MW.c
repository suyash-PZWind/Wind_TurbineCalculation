#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 4096
#define NUM_SENSORS 6

// Structure to hold data for a single sensor
typedef struct {
    char name[64];
    double **matrix; // 2D dynamic matrix: matrix[row][col]
    int rows;
    int cols;
} SensorData;

// Checks if a line is empty or contains only whitespace
int is_blank_line(const char *str) {
    while (*str) {
        if (!isspace((unsigned char)*str)) return 0; // Contains non-space char
        str++;
    }
    return 1; // Pure blank line
}

// Checks if a line starts with valid numbers
int is_numeric_line(const char *str) {
    while (*str) {
        if (isdigit((unsigned char)*str) || *str == '-' || *str == '+' || *str == '.') {
            return 1;
        }
        if (!isspace((unsigned char)*str)) {
            return 0; // Found non-numeric text character
        }
        str++;
    }
    return 0;
}

int main() {
    FILE *file = fopen("C:/Users/PZWind-SuyashR/Downloads/Cp_Ct_Cq.NREL5MW.txt","r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char *target_sensors[NUM_SENSORS] = {
        "Pitch",
        "TSR",
        "Wind",
        "Power",
        "Thrust",
        "Torque"
    };

    SensorData sensors[NUM_SENSORS];

    // Initialize sensor structures
    for (int i = 0; i < NUM_SENSORS; i++) {
        strncpy(sensors[i].name, target_sensors[i], sizeof(sensors[i].name));
        sensors[i].matrix = NULL;
        sensors[i].rows = 0;
        sensors[i].cols = 0;
    }

    char line[MAX_LINE];

    //SCAN THE FILE LINE BY LINE
    while (fgets(line, sizeof(line), file) != NULL) {

        // Check if current line contains ANY of our target sensor names
        for (int i = 0; i < NUM_SENSORS; i++) {
            
            if (strstr(line, target_sensors[i]) != NULL) {
                
                int row_capacity = 10;
                sensors[i].matrix = malloc(row_capacity * sizeof(double *));
                sensors[i].rows = 0;

                long file_pos;

                // Loop to skip blank lines and read all rows of the matrix
                while (1) {
                    file_pos = ftell(file); // Save file pointer position

                    if (fgets(line, sizeof(line), file) == NULL) break; // EOF

                    // Skip blank lines between sensor name and numerical data
                    if (is_blank_line(line)) continue;

                    // Stop reading if we hit non-numeric text (e.g., next header)
                    if (!is_numeric_line(line)) {
                        fseek(file, file_pos, SEEK_SET); // Rewind 1 line back
                        break;
                    }

                    // Expand row pointer capacity if needed
                    if (sensors[i].rows >= row_capacity) {
                        row_capacity *= 2;
                        sensors[i].matrix = realloc(sensors[i].matrix, row_capacity * sizeof(double *));
                    }

                    // Allocate space for values in this row
                    int col_capacity = 20;
                    double *row_values = malloc(col_capacity * sizeof(double));
                    int current_cols = 0;

                    // Parse numbers across the row
                    char *ptr = line;
                    char *end_ptr;

                    while (*ptr != '\0') {
                        double val = strtod(ptr, &end_ptr);
                        if (ptr == end_ptr) break;

                        if (current_cols >= col_capacity) {
                            col_capacity *= 2;
                            row_values = realloc(row_values, col_capacity * sizeof(double));
                        }

                        row_values[current_cols++] = val;
                        ptr = end_ptr;
                    }

                    if (current_cols > 0) {
                        sensors[i].matrix[sensors[i].rows] = row_values;
                        sensors[i].rows++;
                        sensors[i].cols = current_cols; // Save column count
                    } else {
                        free(row_values);
                    }
                }
            }
        }
    }

    fclose(file);

    // DISPLAY LOADED MATRIX DATA
    printf("--- ALL SENSOR DATA LOADED ---\n\n");

    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor Name: %s\n", sensors[i].name);
        
        if (sensors[i].rows == 0) {
            printf("  Status: NO DATA FOUND IN FILE\n\n");
            continue;
        }

        printf("  Dimensions: (%d Rows x %d Columns)\n", sensors[i].rows, sensors[i].cols);

        for (int r = 0; r < sensors[i].rows; r++) {
            printf("  Row %6d: ", r + 1);
            for (int c = 0; c < sensors[i].cols; c++) {
                printf("%.6f ", sensors[i].matrix[r][c]);
            }
            printf("\n");
        }
        printf("\n");

        // Free allocated memory
        for (int r = 0; r < sensors[i].rows; r++) {
            free(sensors[i].matrix[r]);
        }
        free(sensors[i].matrix);
    }

    return 0;
}