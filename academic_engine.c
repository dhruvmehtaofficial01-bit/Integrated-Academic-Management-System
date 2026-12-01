/* Integrated Academic Management System - C engine
   Dhruv Mehta | 0261CSDS258 | DCSE0151 | BTech CSE-DS
   Run it free in any online C compiler (paste and press Run),
   or locally:  gcc academic_engine.c -o academic && ./academic          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXSUB 6
#define FILE_NAME "academic.dat"

typedef struct { char code[12]; char name[32]; int max; } Subject;
typedef struct { float marks[MAXSUB]; int held[MAXSUB], attended[MAXSUB]; } Record; /* nested structure */
typedef struct { int roll; char name[32]; Record rec; } Student;
typedef union  { int roll; float marks; char grade; } StudentData;                  /* union demo */

Subject subj[MAXSUB]; int nsub = 0;           /* fixed array of subjects            */
Student *db = NULL;   int count = 0, cap = 0; /* dynamic array of students          */

/* ---------- safe input (no scanf loops) ---------- */
double readNum(const char *p, double lo, double hi) {
    char b[64], *e; double v;
    for (;;) {
        printf("%s", p);
        if (!fgets(b, sizeof b, stdin)) exit(0);
        v = strtod(b, &e);
        if (e != b && (*e == '\n' || *e == 0) && v >= lo && v <= hi) return v;
        printf("  Enter a number from %g to %g.\n", lo, hi);
    }
}
void readStr(const char *p, char *out, size_t n) {
    char b[128];
    for (;;) {
        printf("%s", p);
        if (!fgets(b, sizeof b, stdin)) exit(0);
        b[strcspn(b, "\n")] = 0;
        if (b[0] && strlen(b) < n) { strcpy(out, b); return; }
        printf("  Required, at most %zu characters.\n", n - 1);
    }
}

/* ---------- dynamic memory ---------- */
void add(Student s) {
    if (count == cap) {                                   /* full: grow the block */
        cap = cap ? cap * 2 : 2;
        Student *t = realloc(db, cap * sizeof(Student));  /* realloc(NULL,..) acts as malloc */
        if (!t) { puts("Out of memory"); exit(1); }
        db = t;
    }
    db[count++] = s;
}
int find(int roll) { for (int i = 0; i < count; i++) if (db[i].roll == roll) return i; return -1; }

/* ---------- calculations ---------- */
float sumFrom(const Student *s, int i, float *max) {      /* recursion */
    if (i >= nsub) return 0;
    if (s->rec.marks[i] < 0) return sumFrom(s, i + 1, max);
    *max += subj[i].max;
    return s->rec.marks[i] + sumFrom(s, i + 1, max);
}
float percent(const Student *s) { float m = 0, t = sumFrom(s, 0, &m); return m ? t * 100 / m : 0; }
char grade(float p) { return p>=90?'O':p>=80?'A':p>=70?'B':p>=60?'C':p>=50?'D':'F'; }
float attPct(const Student *s) {
    int h = 0, a = 0;
    for (int i = 0; i < nsub; i++) { h += s->rec.held[i]; a += s->rec.attended[i]; }
    return h ? a * 100.0f / h : 0;
}

/* ---------- file storage ---------- */
void save(void) {
    FILE *f = fopen(FILE_NAME, "wb"); if (!f) { puts("Could not save."); return; }
    fwrite(&nsub, sizeof nsub, 1, f); fwrite(subj, sizeof(Subject), nsub, f);
    fwrite(&count, sizeof count, 1, f); fwrite(db, sizeof(Student), count, f);
    fclose(f);
}
void load(void) {
    FILE *f = fopen(FILE_NAME, "rb"); int n; Student s; if (!f) return;
    if (fread(&nsub, sizeof nsub, 1, f) != 1 || nsub < 0 || nsub > MAXSUB) { nsub = 0; fclose(f); return; }
    if (fread(subj, sizeof(Subject), nsub, f) != (size_t)nsub) nsub = 0;
    if (fread(&n, sizeof n, 1, f) == 1) while (n-- > 0 && fread(&s, sizeof s, 1, f) == 1) add(s);
    fclose(f);
}

/* ---------- menu actions ---------- */
void addSubject(void) {
    if (nsub == MAXSUB) { puts("Subject limit reached."); return; }
    Subject s; readStr("Subject code: ", s.code, sizeof s.code);
    for (int i = 0; i < nsub; i++) if (strcmp(subj[i].code, s.code) == 0) { puts("Code already exists."); return; }
    readStr("Subject name: ", s.name, sizeof s.name);
    s.max = (int)readNum("Maximum marks (1-1000): ", 1, 1000);
    subj[nsub] = s;
    for (int i = 0; i < count; i++) db[i].rec.marks[nsub] = -1;
    nsub++; save(); puts("Subject added.");
}
void addStudent(void) {
    Student s; memset(&s, 0, sizeof s);
    s.roll = (int)readNum("Roll number: ", 1, 999999);
    if (find(s.roll) >= 0) { puts("That roll number already exists."); return; }
    readStr("Name: ", s.name, sizeof s.name);
    for (int i = 0; i < MAXSUB; i++) s.rec.marks[i] = -1;     /* -1 = not entered */
    add(s); save(); puts("Student added.");
}
int pick(void) {
    int i = find((int)readNum("Roll number: ", 1, 999999));
    if (i < 0) puts("No such student.");
    return i;
}
void updateName(void) { int i = pick(); if (i < 0) return; char n[32]; readStr("New name: ", n, sizeof n); strcpy(db[i].name, n); save(); puts("Updated."); }
void deleteStudent(void) {
    int i = pick(); if (i < 0) return;
    memmove(&db[i], &db[i + 1], (count - i - 1) * sizeof(Student)); count--;
    save(); puts("Deleted.");
}
void enterMarks(void) {
    int i = pick(); if (i < 0) return;
    for (int j = 0; j < nsub; j++) {
        char p[64]; snprintf(p, sizeof p, "%s marks (0-%d): ", subj[j].code, subj[j].max);
        db[i].rec.marks[j] = (float)readNum(p, 0, subj[j].max);
    }
    save(); puts("Marks saved.");
}
void enterAttendance(void) {
    int i = pick(); if (i < 0) return;
    for (int j = 0; j < nsub; j++) {
        int h = (int)readNum("Classes held: ", 0, 500);
        db[i].rec.held[j] = h; db[i].rec.attended[j] = (int)readNum("Classes attended: ", 0, h);
    }
    save(); puts("Attendance saved.");
}
void list(void) {
    printf("%-8s %-20s %7s %6s %8s\n", "Roll", "Name", "%", "Grade", "Attend");
    for (Student *p = db; p < db + count; p++)            /* pointer walk */
        printf("%-8d %-20s %7.1f %6c %7.0f%%\n", p->roll, p->name, percent(p), grade(percent(p)), attPct(p));
}
void search(void) {
    char q[32]; int hit = 0; readStr("Name to find: ", q, sizeof q);
    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].name, q) == 0) { printf("Exact match: %d %s\n", db[i].roll, db[i].name); hit = 1; }
        else if (strstr(db[i].name, q))   { printf("Partial match: %d %s\n", db[i].roll, db[i].name); hit = 1; }
    }
    if (!hit) puts("No match.");
}
void report(void) {
    int i = pick(); if (i < 0) return;
    char line[100], num[16];
    strcpy(line, db[i].name); strcat(line, " (Roll ");
    snprintf(num, sizeof num, "%d", db[i].roll); strcat(line, num); strcat(line, ") - Grade ");
    num[0] = grade(percent(&db[i])); num[1] = 0; strcat(line, num);
    puts(line);
}
void unionDemo(void) {
    StudentData d;
    d.roll = 258;   printf("Stored roll   : %d\n", d.roll);
    d.marks = 87.5f; printf("Stored marks  : %.1f   roll now reads: %d (same bytes!)\n", d.marks, d.roll);
    printf("sizeof(union)=%zu bytes, sizeof(Student)=%zu bytes\n", sizeof d, sizeof(Student));
}

int main(void) {
    int ch; load();
    do {
        puts("\n 1 Add subject   2 Add student   3 Rename student   4 Delete student");
        puts(" 5 Enter marks   6 Attendance    7 List              8 Search");
        puts(" 9 Report line  10 Union demo    0 Exit");
        ch = (int)readNum("> ", 0, 10);
        switch (ch) {
            case 1: addSubject(); break;      case 2: addStudent(); break;
            case 3: updateName(); break;      case 4: deleteStudent(); break;
            case 5: enterMarks(); break;      case 6: enterAttendance(); break;
            case 7: list(); break;            case 8: search(); break;
            case 9: report(); break;          case 10: unionDemo(); break;
        }
    } while (ch != 0);
    free(db); return 0;
}
