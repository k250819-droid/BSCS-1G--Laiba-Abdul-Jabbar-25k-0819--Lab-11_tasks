#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_EMPLOYEES 100

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    Date joiningDate;
    char phone[15];
    char email[50];
} Employee;

int calculateExperience(Date joining) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int currentYear = tm.tm_year + 1900;
    int currentMonth = tm.tm_mon + 1;
    int currentDay = tm.tm_mday;
    int years = currentYear - joining.year;
    if (currentMonth < joining.month || (currentMonth == joining.month && currentDay < joining.day)) {
        years--;
    }
    return years;
}

void inputEmployee(Employee *e) {
    printf("Enter Employee ID: ");
    scanf("%d", &e->id);
    getchar();
    printf("Enter Name: ");
    fgets(e->name, sizeof(e->name), stdin);
    e->name[strcspn(e->name, "\n")] = 0;
    printf("Enter Department (IT/HR/Finance/Marketing/Operations): ");
    scanf("%s", e->department);
    printf("Enter Designation (Intern/Junior/Senior/Manager/Director): ");
    scanf("%s", e->designation);
    printf("Enter Salary: ");
    scanf("%f", &e->salary);
    printf("Enter Joining Date (DD MM YYYY): ");
    scanf("%d %d %d", &e->joiningDate.day, &e->joiningDate.month, &e->joiningDate.year);
    getchar();
    printf("Enter Phone Number: ");
    fgets(e->phone, sizeof(e->phone), stdin);
    e->phone[strcspn(e->phone, "\n")] = 0;
    printf("Enter Email: ");
    fgets(e->email, sizeof(e->email), stdin);
    e->email[strcspn(e->email, "\n")] = 0;
}

void displayEmployee(Employee e) {
    int exp = calculateExperience(e.joiningDate);
    printf("ID: %d, Name: %s, Dept: %s, Designation: %s, Salary: %.2f, Experience: %d yrs, Phone: %s, Email: %s\n",
           e.id, e.name, e.department, e.designation, e.salary, exp, e.phone, e.email);
}

void displayByDepartment(Employee employees[], int count, char department[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(employees[i].department, department) == 0) displayEmployee(employees[i]);
    }
}

void displayByDesignation(Employee employees[], int count, char designation[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(employees[i].designation, designation) == 0) displayEmployee(employees[i]);
    }
}

void displayByExperience(Employee employees[], int count, int minExp) {
    for (int i = 0; i < count; i++) {
        if (calculateExperience(employees[i].joiningDate) >= minExp) displayEmployee(employees[i]);
    }
}

void departmentSalaryStats(Employee employees[], int count, char department[]) {
    float total = 0;
    int depCount = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(employees[i].department, department) == 0) {
            total += employees[i].salary;
            depCount++;
        }
    }
    if (depCount > 0) {
        printf("Department: %s, Total Salary: %.2f, Average Salary: %.2f\n", department, total, total / depCount);
    } else {
        printf("No employees in department %s\n", department);
    }
}

void annualAppraisal(Employee employees[], int count) {
    for (int i = 0; i < count; i++) {
        int performance;
        printf("Enter performance rating (1-5) for %s: ", employees[i].name);
        scanf("%d", &performance);
        if (performance < 1) performance = 1;
        if (performance > 5) performance = 5;
        float increment = 0.05 + (performance - 1) * 0.025; 
        employees[i].salary += employees[i].salary * increment;
    }
    printf("Annual appraisal completed.\n");
}

void displayPromotionEligible(Employee employees[], int count) {
    printf("Employees eligible for promotion (>3 years in current role):\n");
    for (int i = 0; i < count; i++) {
        if (calculateExperience(employees[i].joiningDate) > 3) displayEmployee(employees[i]);
    }
}

int main() {
    Employee employees[MAX_EMPLOYEES];
    int count = 0;
    int choice;

    do {
        printf("\nMenu:\n1. Add Employee\n2. Display All Employees\n3. Display by Department\n4. Display by Designation\n5. Display by Experience\n6. Department Salary Stats\n7. Annual Appraisal\n8. Promotion Eligibility\n9. Exit\nEnter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            inputEmployee(&employees[count++]);
        } else if (choice == 2) {
            for (int i = 0; i < count; i++) displayEmployee(employees[i]);
        } else if (choice == 3) {
            char dep[20];
            printf("Enter Department: ");
            scanf("%s", dep);
            displayByDepartment(employees, count, dep);
        } else if (choice == 4) {
            char desig[20];
            printf("Enter Designation: ");
            scanf("%s", desig);
            displayByDesignation(employees, count, desig);
        } else if (choice == 5) {
            int exp;
            printf("Enter minimum experience: ");
            scanf("%d", &exp);
            displayByExperience(employees, count, exp);
        } else if (choice == 6) {
            char dep[20];
            printf("Enter Department for stats: ");
            scanf("%s", dep);
            departmentSalaryStats(employees, count, dep);
        } else if (choice == 7) {
            annualAppraisal(employees, count);
        } else if (choice == 8) {
            displayPromotionEligible(employees, count);
        } else if (choice == 9) {
            printf("Exiting...\n");
        } else {
            printf("Invalid choice\n");
        }

    } while (choice != 9);

    return 0;
}
