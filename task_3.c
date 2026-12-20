#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

void addStudent() {
    FILE *fp = fopen("students.dat", "ab");
    struct Student s;
    printf("Roll: ");
    scanf("%d", &s.roll);
    getchar();
    printf("Name: ");
    fgets(s.name, 50, stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    printf("Marks: ");
    scanf("%f", &s.marks);
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
}

void displayStudents() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    if (!fp) {
        printf("No records\n");
        return;
    }
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
    }
    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    int roll, found = 0;
    if (!fp) return;
    printf("Enter roll to search: ");
    scanf("%d", &roll);
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("Found: %s (%.2f)\n", s.name, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) printf("Not found\n");
    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen("students.dat", "r+b");
    struct Student s;
    int roll, found = 0;
    if (!fp) return;
    printf("Enter roll to update: ");
    scanf("%d", &roll);
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            getchar();
            printf("New name: ");
            fgets(s.name, 50, stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            printf("New marks: ");
            scanf("%f", &s.marks);
            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            found = 1;
            break;
        }
    }
    if (!found) printf("Not found\n");
    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Student s;
    int roll, found = 0;
    if (!fp) return;
    printf("Enter roll to delete: ");
    scanf("%d", &roll);
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll != roll)
            fwrite(&s, sizeof(s), 1, temp);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("students.dat");
    rename("temp.dat", "students.dat");
    if (found) printf("Deleted\n");
    else printf("Not found\n");
}

int main() {
    int ch;
    do {
        printf("\n1.Add 2.Delete 3.Update 4.Search 5.Display 6.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) addStudent();
        else if (ch == 2) deleteStudent();
        else if (ch == 3) updateStudent();
        else if (ch == 4) searchStudent();
        else if (ch == 5) displayStudents();
    } while (ch != 6);
    return 0;
}