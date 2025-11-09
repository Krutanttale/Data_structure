#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    char name[100];
    float salary;
    struct Employee* left;
    struct Employee* right;
};

struct Employee* newEmployee(char name[], float salary) {
    struct Employee* employee = (struct Employee*)malloc(sizeof(struct Employee));
    strcpy(employee->name, name);
    employee->salary = salary;
    employee->left = employee->right = NULL;
    return employee;
}

struct Employee* insert(struct Employee* root, char name[], float salary) {
    if (root == NULL) {
        return newEmployee(name, salary);
    }

    if (salary < root->salary) {
        root->left = insert(root->left, name, salary);
    } else {
        root->right = insert(root->right, name, salary);
    }
    return root;
}

void inorder(struct Employee* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%s\n", root->name);
        inorder(root->right);
    }
}

struct Employee* findMin(struct Employee* root) {
    struct Employee* current = root;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

struct Employee* findMax(struct Employee* root) {
    struct Employee* current = root;
    while (current && current->right != NULL) {
        current = current->right;
    }
    return current;
}

float totalSalary(struct Employee* root) {
    if (root == NULL) {
        return 0;
    }
    return root->salary + totalSalary(root->left) + totalSalary(root->right);
}

int main() {
    struct Employee* root = NULL;
    int n;
    char name[100];
    float salary;

    printf("Enter the number of employees: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter name of employee %d: ", i + 1);
        scanf("%s", name);
        printf("Enter salary of employee %d: ", i + 1);
        scanf("%f", &salary);
        root = insert(root, name, salary);
    }

    printf("\nEmployee names sorted by salary:\n");
    inorder(root);

    struct Employee* minEmployee = findMin(root);
    struct Employee* maxEmployee = findMax(root);
    printf("\nEmployee with minimum salary: %s (%f)\n", minEmployee->name, minEmployee->salary);
    printf("Employee with maximum salary: %s (%f)\n", maxEmployee->name, maxEmployee->salary);

    float total = totalSalary(root);
    printf("\nTotal monthly salary expenses: %.2f\n", total);

    return 0;
}
