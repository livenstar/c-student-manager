/*
 * 学生成绩管理系统（控制台版）
 * 只使用 C 语言入门知识：struct、数组、函数、循环、switch、文件读写。
 */

#include <stdio.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50
#define DATA_FILE "students.txt"

/* 一个学生的基本信息 */
struct Student {
    int id;
    char name[NAME_LEN];
    float score;
};

/* 清掉这一行剩下的输入，避免回车影响下一次读取 */
void clear_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* 读取一个整数，输错时提示重新输入 */
int read_int(const char *prompt)
{
    int value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clear_line();
        if (result == 1) {
            return value;
        }
        printf("输入无效，请输入整数。\n");
    }
}

/* 读取一个浮点数，输错时提示重新输入 */
float read_float(const char *prompt)
{
    float value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);
        clear_line();
        if (result == 1) {
            return value;
        }
        printf("输入无效，请输入数字。\n");
    }
}

/* 打印菜单 */
void print_menu(void)
{
    printf("\n===== 学生成绩管理系统 =====\n");
    printf("1. 添加学生\n");
    printf("2. 删除学生\n");
    printf("3. 修改成绩\n");
    printf("4. 查找学生\n");
    printf("5. 显示所有学生\n");
    printf("6. 保存到文件\n");
    printf("0. 退出（自动保存）\n");
    printf("请选择：");
}

/* 找到学号对应的位置，找不到返回 -1 */
int find_index(const struct Student students[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* 添加一个学生，返回添加后的人数 */
int add_student(struct Student students[], int count)
{
    int id;

    if (count >= MAX_STUDENTS) {
        printf("人数已满，最多保存 %d 个学生。\n", MAX_STUDENTS);
        return count;
    }

    id = read_int("请输入学号：");
    if (find_index(students, count, id) != -1) {
        printf("该学号已存在，不能重复添加。\n");
        return count;
    }

    students[count].id = id;
    printf("请输入姓名：");
    if (scanf("%49s", students[count].name) != 1) {
        clear_line();
        printf("姓名读取失败，已取消添加。\n");
        return count;
    }
    clear_line();
    students[count].score = read_float("请输入成绩：");
    count++;

    printf("添加成功！\n");
    return count;
}

/* 按学号删除学生，返回删除后的人数 */
int delete_student(struct Student students[], int count)
{
    int id;
    int index;
    int i;

    id = read_int("请输入要删除的学号：");
    index = find_index(students, count, id);
    if (index == -1) {
        printf("没有找到该学号。\n");
        return count;
    }

    for (i = index; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    printf("删除成功！\n");
    return count - 1;
}

/* 按学号修改成绩，人数不变 */
void update_score(struct Student students[], int count)
{
    int id;
    int index;

    id = read_int("请输入要修改的学号：");
    index = find_index(students, count, id);
    if (index == -1) {
        printf("没有找到该学号。\n");
        return;
    }

    printf("当前姓名：%s，成绩：%.1f\n", students[index].name, students[index].score);
    students[index].score = read_float("请输入新成绩：");
    printf("修改成功！\n");
}

/* 按学号查找并打印学生信息 */
void find_student(const struct Student students[], int count)
{
    int id;
    int index;

    id = read_int("请输入要查找的学号：");
    index = find_index(students, count, id);
    if (index == -1) {
        printf("没有找到该学号。\n");
        return;
    }

    printf("学号：%d，姓名：%s，成绩：%.1f\n",
           students[index].id, students[index].name, students[index].score);
}

/* 打印所有学生 */
void list_students(const struct Student students[], int count)
{
    int i;

    if (count == 0) {
        printf("目前还没有学生，请先添加。\n");
        return;
    }

    printf("\n学号\t姓名\t成绩\n");
    for (i = 0; i < count; i++) {
        printf("%d\t%s\t%.1f\n", students[i].id, students[i].name, students[i].score);
    }
}

/* 把所有学生写入文件 */
void save_students(const struct Student students[], int count)
{
    FILE *file;
    int i;

    file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("保存失败，无法打开文件。\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%d %s %.1f\n", students[i].id, students[i].name, students[i].score);
    }
    fclose(file);
    printf("已保存 %d 个学生到 %s。\n", count, DATA_FILE);
}

/* 从文件读取学生，返回读到的人数 */
int load_students(struct Student students[])
{
    FILE *file;
    int count = 0;

    file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        return 0;
    }

    while (count < MAX_STUDENTS &&
           fscanf(file, "%d %49s %f",
                  &students[count].id,
                  students[count].name,
                  &students[count].score) == 3) {
        count++;
    }
    fclose(file);
    printf("已从 %s 读取 %d 个学生。\n", DATA_FILE, count);
    return count;
}

/* 主函数：菜单循环 */
int main(void)
{
    struct Student students[MAX_STUDENTS];
    int count;
    int choice;

    count = load_students(students);

    while (1) {
        print_menu();
        choice = read_int("");
        printf("\n");

        if (choice == 1) {
            count = add_student(students, count);
        } else if (choice == 2) {
            count = delete_student(students, count);
        } else if (choice == 3) {
            update_score(students, count);
        } else if (choice == 4) {
            find_student(students, count);
        } else if (choice == 5) {
            list_students(students, count);
        } else if (choice == 6) {
            save_students(students, count);
        } else if (choice == 0) {
            save_students(students, count);
            printf("再见！\n");
            break;
        } else {
            printf("无效选项，请输入 0 到 6 之间的数字。\n");
        }
    }

    return 0;
}
