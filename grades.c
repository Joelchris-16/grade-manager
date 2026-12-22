#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define SUBJECTS 3
#define FILE_NAME "students.txt"

struct Student { int roll; char name[50]; float marks[SUBJECTS]; };

struct Student students[MAX];
int count = 0;

void readLine(char *buf, int size) {
    if (!fgets(buf, size, stdin)) exit(0);
    if (!strchr(buf, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(void) {
    char buf[20];
    readLine(buf, sizeof buf);
    return atoi(buf);
}

float readMark(int subject) {
    char buf[20];
    float m;
    while (1) {
        printf("Mark %d (0-100): ", subject);
        readLine(buf, sizeof buf);
        if (sscanf(buf, "%f", &m) == 1 && m >= 0 && m <= 100) return m;
        printf("Invalid mark.\n");
    }
}

float average(const struct Student *s) {
    float sum = 0;
    for (int i = 0; i < SUBJECTS; i++) sum += s->marks[i];
    return sum / SUBJECTS;
}

char grade(float avg) {
    if (avg >= 90) return 'A';
    if (avg >= 75) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 40) return 'D';
    return 'F';
}

int find(int roll) {
    for (int i = 0; i < count; i++)
        if (students[i].roll == roll) return i;
    return -1;
}

void load(void) {
    FILE *f = fopen(FILE_NAME, "r");
    if (!f) return;
    while (count < MAX) {
        struct Student *s = &students[count];
        if (fscanf(f, "%d %f %f %f %49[^\n]", &s->roll, &s->marks[0],
                   &s->marks[1], &s->marks[2], s->name) != 5) break;
        count++;
    }
    fclose(f);
}

void save(void) {
    FILE *f = fopen(FILE_NAME, "w");
    if (!f) { printf("Could not save.\n"); return; }
    for (int i = 0; i < count; i++) {
        struct Student *s = &students[i];
        fprintf(f, "%d %.2f %.2f %.2f %s\n", s->roll, s->marks[0],
                s->marks[1], s->marks[2], s->name);
    }
    fclose(f);
}

void add(void) {
    if (count == MAX) { printf("Storage full.\n"); return; }
    struct Student s;
    printf("Roll number: ");
    s.roll = readInt();
    if (s.roll <= 0 || find(s.roll) >= 0) { printf("Invalid or duplicate roll.\n"); return; }
    printf("Name: ");
    readLine(s.name, sizeof s.name);
    if (s.name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    for (int i = 0; i < SUBJECTS; i++) s.marks[i] = readMark(i + 1);
    students[count++] = s;
    save();
}

void show(const struct Student *s) {
    float avg = average(s);
    printf("%d  %-20s  Average: %.2f  Grade: %c\n", s->roll, s->name, avg, grade(avg));
}

void list(void) {
    if (count == 0) printf("No students yet.\n");
    for (int i = 0; i < count; i++) show(&students[i]);
}

void search(void) {
    printf("Roll number: ");
    int i = find(readInt());
    if (i < 0) printf("Not found.\n");
    else show(&students[i]);
}

int main(void) {
    load();
    while (1) {
        printf("\n1.Add 2.List 3.Search 4.Exit\nChoice: ");
        switch (readInt()) {
            case 1: add(); break;
            case 2: list(); break;
            case 3: search(); break;
            case 4: return 0;
            default: printf("Invalid choice.\n");
        }
    }
}
