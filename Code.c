#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMP 100

// Employee Structure
struct Employee {
    int emp_id;
    char name[50];
    float basic_salary;
    float tax;
    float net_salary;
};

struct Employee employees[MAX_EMP];
int emp_count = 0;

// Function Prototypes
float CalculateTax(float basic_salary);
void CalculateNetSalary(struct Employee *e);
void AddEmployee();
void DisplayEmployee(int emp_id);
void SaveToFile();
void LoadFromFile();
void DisplayMenu();

// Calculate tax based on salary slabs
float CalculateTax(float basic_salary) {
    if (basic_salary < 10000)
        return 0;
    else if (basic_salary <= 30000)
        return basic_salary * 0.10f;
    else if (basic_salary <= 50000)
        return basic_salary * 0.20f;
    else
        return basic_salary * 0.30f;
}

// Calculate net salary
void CalculateNetSalary(struct Employee *e) {
    e->tax = CalculateTax(e->basic_salary);
    e->net_salary = e->basic_salary - e->tax;
}

// Add new employee record
void AddEmployee() {
    if (emp_count >= MAX_EMP) {
        printf("\n[!] Maximum employee limit reached!\n");
        return;
    }

    struct Employee e;
    printf("\n--- Add New Employee ---\n");
    printf("Enter Employee ID: ");
    scanf("%d", &e.emp_id);
    printf("Enter Employee Name: ");
    getchar();
    fgets(e.name, sizeof(e.name), stdin);
    e.name[strcspn(e.name, "\n")] = 0;

    printf("Enter Basic Salary: ");
    scanf("%f", &e.basic_salary);

    CalculateNetSalary(&e);
    employees[emp_count++] = e;

    SaveToFile();
    printf("\n[✓] Employee Added Successfully!\n");
}

// Search and display employee by ID
void DisplayEmployee(int emp_id) {
    struct Employee *ptr = employees;
    for (int i = 0; i < emp_count; i++, ptr++) {
        if (ptr->emp_id == emp_id) {
            printf("\n--- Employee Details ---\n");
            printf("ID          : %d\n", ptr->emp_id);
            printf("Name        : %s\n", ptr->name);
            printf("Basic Salary: %.2f\n", ptr->basic_salary);
            printf("Tax Deducted: %.2f\n", ptr->tax);
            printf("Net Salary  : %.2f\n", ptr->net_salary);
            return;
        }
    }
    printf("\n[!] Employee Not Found!\n");
}

// Save all employees to file
void SaveToFile() {
    FILE *fp = fopen("employees.txt", "w");
    if (!fp) return;

    for (int i = 0; i < emp_count; i++) {
        fprintf(fp, "%d,%s,%.2f,%.2f,%.2f\n",
                employees[i].emp_id,
                employees[i].name,
                employees[i].basic_salary,
                employees[i].tax,
                employees[i].net_salary);
    }

    fclose(fp);
}

// Load employees from file at start
void LoadFromFile() {
    FILE *fp = fopen("employees.txt", "r");
    if (!fp) return;

    while (!feof(fp)) {
        struct Employee e;
        if (fscanf(fp, "%d,%49[^,],%f,%f,%f\n",
                   &e.emp_id,
                   e.name,
                   &e.basic_salary,
                   &e.tax,
                   &e.net_salary) == 5) {
            employees[emp_count++] = e;
        }
    }
    fclose(fp);
}

// Menu UI
void DisplayMenu() {
    int choice, id;

    while (1) {
        printf("\n==============================\n");
        printf("   JaneC Pvt. Ltd - Payroll   \n");
        printf("==============================\n");
        printf("1. Add Employee\n");
        printf("2. Search Employee\n");
        printf("3. Exit\n");
        printf("------------------------------\n");
        printf("Enter Option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: AddEmployee(); break;
            case 2:
                printf("Enter Employee ID to Search: ");
                scanf("%d", &id);
                DisplayEmployee(id);
                break;
            case 3:
                SaveToFile();
                printf("\n[✓] Exiting System. Goodbye!\n");
                return;
            default:
                printf("\n[!] Invalid Option. Try Again.\n");
        }
    }
}

// Main function
int main() {
    LoadFromFile();
    DisplayMenu();
    return 0;
}
