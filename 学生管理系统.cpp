#include <iostream>
#include <string>
#include <mysql.h>
using namespace std;

MYSQL* conn;
class Student
{
private:
    int id;             
    string name;        
    float score;        

public:
    Student(int id_, string name_, float score_)
        : id(id_), name(name_), score(score_)
    {}
    int getId() const { return id; }
    string getName() const { return name; }
    float getScore() const { return score; }
    void setScore(float new_score) { score = new_score; }
    void showInfo() const
    {
        cout << "学号：" << id
            << "\t姓名：" << name
            << "\t成绩：" << score << endl;
    }
};

bool initDatabase()
{
    conn = mysql_init(NULL);

    mysql_set_character_set(conn, "utf8");
    if (!mysql_real_connect(conn, "localhost", "root", "123456", "student_db", 3306, NULL, 0)) {
        cout << "数据库连接失败:" << mysql_error(conn) << endl;
        return false;
    }
    cout << "数据库链接成功" << endl;
    return true;

}

bool executeSQL(const string& sql) {
    if (mysql_query(conn, sql.c_str()) != 0) {
        cout << "执行失败:" << mysql_error(conn) << endl;
        return false;
    }
    cout << "执行成功" << endl;
    return true;
}
void addStudent()
{
    int id;
    string name;
    float score;

    cout << "请输入学号：";
    cin >> id;
    cout << "请输入姓名：";
    cin >> name;
    cout << "请输入成绩：";
    cin >> score;

    char sql[256];
    sprintf_s(sql,
        "INSERT INTO student(id, name, score) VALUES (%d, '%s', %.1f)",
        id, name.c_str(), score);

    if (executeSQL(sql))
    {
        cout << "添加成功！" << endl;
    }
}

void showAllStudents()
{
    string sql = "SELECT id, name, score FROM student";
    if (!executeSQL(sql))
        return;
    MYSQL_RES* res = mysql_store_result(conn);
    if (!res)
    {
        cout << "获取结果失败" << endl;
        return;
    }

    MYSQL_ROW row;
    cout << "\n======= 学生列表 =======" << endl;
    while ((row = mysql_fetch_row(res)))
    {
        int id = atoi(row[0]);
        string name = row[1];
        float score = (float)atof(row[2]);

        Student s(id, name, score);
        s.showInfo();
    }

    mysql_free_result(res);
}

void deleteStudent()
{
    int id;
    cout << "请输入要删除的学号：";
    cin >> id;

    char sql[256];
    sprintf_s(sql, "DELETE FROM student WHERE id = %d", id);

    if (executeSQL(sql))
    {
        // mysql_affected_rows 表示受影响的行数
        if (mysql_affected_rows(conn) > 0)
            cout << "删除成功！" << endl;
        else
            cout << "未找到该学号" << endl;
    }
}

void modifyScore()
{
    int id;
    float new_score;

    cout << "请输入要修改的学号：";
    cin >> id;
    cout << "请输入新成绩：";
    cin >> new_score;

    char sql[256];
    sprintf_s(sql,
        "UPDATE student SET score = %.1f WHERE id = %d",
        new_score, id);

    if (executeSQL(sql))
    {
        if (mysql_affected_rows(conn) > 0)
            cout << "修改成功！" << endl;
        else
            cout << "未找到该学号" << endl;
    }
}

void searchStudent()
{
    int id;
    cout << "请输入要查询的学号：";
    cin >> id;

    char sql[256];
    sprintf_s(sql, "SELECT id, name, score FROM student WHERE id = %d", id);

    if (!executeSQL(sql))
        return;

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);

    if (row)
    {
        Student s(atoi(row[0]), row[1], (float)atof(row[2]));
        cout << "查询结果：" << endl;
        s.showInfo();
    }
    else
    {
        cout << "未找到该学生" << endl;
    }

    mysql_free_result(res);
}

void showMenu()
{
    cout << "\n===== 学生成绩管理系统（MySQL版）=====" << endl;
    cout << "1. 添加学生" << endl;
    cout << "2. 显示所有学生" << endl;
    cout << "3. 删除学生" << endl;
    cout << "4. 修改学生成绩" << endl;
    cout << "5. 查询学生" << endl;
    cout << "0. 退出" << endl;
    cout << "请输入选项：";
}

int main()
{

    if (!initDatabase())
    {
        system("pause");
        return -1;
    }

    int choice;
    while (true)
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
        case 1: addStudent(); break;
        case 2: showAllStudents(); break;
        case 3: deleteStudent(); break;
        case 4: modifyScore(); break;
        case 5: searchStudent(); break;
        case 0:
            cout << "退出程序" << endl;
            mysql_close(conn);
            system("pause");
            return 0;
        default:
            cout << "输入无效，请重新输入" << endl;
        }
    }
}
