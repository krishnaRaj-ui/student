#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[50];
    float m1, m2, m3;
};

void addStudent() {
    FILE *fp = fopen("students.dat", "ab");
    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Marks of 3 subjects: ");
    scanf("%f %f %f", &s.m1, &s.m2, &s.m3);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student record added successfully!\n");
}

void displayStudents() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("Roll: %d | Name: %s | Marks: %.2f %.2f %.2f\n",
               s.roll, s.name, s.m1, s.m2, s.m3);
    }

    fclose(fp);
}

void rankList() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s[100];
    int i = 0;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&s[i], sizeof(struct Student), 1, fp)) {
        i++;
    }
    fclose(fp);

    // Sorting (descending total marks)
    for (int a = 0; a < i - 1; a++) {
        for (int b = a + 1; b < i; b++) {
            float total1 = s[a].m1 + s[a].m2 + s[a].m3;
            float total2 = s[b].m1 + s[b].m2 + s[b].m3;

            if (total2 > total1) {
                struct Student temp = s[a];
                s[a] = s[b];
                s[b] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");
    for (int j = 0; j < i; j++) {
        float total = s[j].m1 + s[j].m2 + s[j].m3;
        printf("Rank %d -> Roll: %d | Name: %s | Total: %.2f\n",
               j + 1, s[j].roll, s[j].name, total);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n1. Add Student\n2. Display Students\n3. Rank List\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: rankList(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
