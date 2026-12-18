# 学生成绩管理系统（控制台版）

一个用纯 C 语言写的小型学生成绩管理程序：在黑框框里敲数字选菜单，就能增、删、改、查学生，并把数据保存到本地文件。

## 适合人群

- 大一刚学 C 语言、想找一个「真的能跑起来」的练手项目的同学
- 已经学过变量、循环、函数，正在学结构体和文件读写的同学
- 想看一份简单、干净、能直接交作业或放进简历的 C 语言小项目的人

这个项目**没有**链表、指针高级用法、动态内存和复杂工程结构，代码就放在一个 `main.c` 里，适合从头读到尾。

## 用到的 C 知识点

| 知识点 | 在项目里的位置 |
| --- | --- |
| `struct` 结构体 | `struct Student` 保存学号、姓名、成绩 |
| 数组 | `students[MAX_STUDENTS]` 一次性存多个学生 |
| 函数 | 添加、删除、修改、查找、保存分别写成函数 |
| 循环 | `while (1)` 做菜单循环，`for` 遍历学生 |
| `switch` / `if` 分支 | 根据菜单编号执行不同功能（本例用 `if` 链，同样简单） |
| `scanf` / `printf` | 从键盘读入数据、在屏幕上打印结果 |
| 文件 I/O | `fopen` / `fprintf` / `fscanf` / `fclose` 保存和读取 `students.txt` |
| 宏定义 | `#define MAX_STUDENTS 100` 这种简单常量，方便以后改大小 |

## 怎么编译运行

需要一台装了 GCC 的电脑（Windows 可以用 MinGW-w64，Linux / macOS 一般自带或很好装）。

打开终端，进入项目文件夹，执行：

```bash
gcc main.c -o student -Wall -Wextra
./student
```

在 Windows 的 PowerShell 里可以这样写：

```powershell
gcc main.c -o student.exe -Wall -Wextra
.\student.exe
```

`-Wall -Wextra` 会让编译器帮你检查常见错误；这个项目在这两个参数下是**零警告**的。

程序启动时会尝试读取 `students.txt`；第一次运行没有这个文件也没关系，程序会自动新建空数据。退出菜单（输入 `0`）时会自动保存。

## 示例运行输出

下面是实际运行的一段文字版示意（你敲的是带 `>` 的那几行）：

```text
请选择：> 1
请输入学号：> 1001
请输入姓名：> 1001 Alice
请输入成绩：> 95
添加成功！

请选择：> 1
请输入学号：> 1002
请输入姓名：> Bob
请输入成绩：> 88.5
添加成功！

请选择：> 5

学号    姓名    成绩
1001    Alice   95.0
1002    Bob     88.5

请选择：> 3
请输入要修改的学号：> 1001
当前姓名：Alice，成绩：95.0
请输入新成绩：> 97
修改成功！

请选择：> 0
已保存 2 个学生到 students.txt。
再见！
```

保存后的 `students.txt` 长这样，每一行是一个学生，用空格分开：

```text
1001 Alice 97.0
1002 Bob 88.5
```

## 项目文件

- `main.c`：全部源代码，每个函数上面都有中文说明
- `README.md`：就是你正在看的这份说明
- `LICENSE`：MIT 开源许可证，允许别人使用和修改
- `.gitignore`：忽略编译出来的 `.exe` 和运行时生成的 `students.txt`

## 如何参与贡献

欢迎新手来练手提 PR，流程很简单：

1. 点右上角 **Fork**，把仓库复制到你自己的账号下
2. 把 fork 后的仓库克隆到本地：`git clone https://github.com/<你的用户名>/c-student-manager.git`
3. 改代码，比如加一个「按成绩排序」的功能，记得先建分支：`git checkout -b my-feature`
4. 编译确认没有警告：`gcc main.c -o student -Wall -Wextra`
5. 提交并推送：`git add .` → `git commit -m "feat: 添加排序功能"` → `git push`
6. 回到 GitHub 页面，点 **Pull Request**，写清楚你改了什么，提交等待合并

小提示：提交前不要提交 `students.txt` 和编译生成的 `.exe`，它们已经在 `.gitignore` 里了。

## 许可证

本项目使用 MIT License，详见 [LICENSE](LICENSE)。
