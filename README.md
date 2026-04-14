# C++ 学生成绩管理系统（MySQL 版）
基于 C++ 和 MySQL 实现的学生成绩增删改查管理系统

## 功能介绍
- 添加学生信息
- 显示所有学生
- 按学号删除学生
- 按学号修改成绩
- 按学号查询学生
- MySQL 数据库持久化存储

## 技术栈
- C++
- MySQL 数据库
- C++ 连接 MySQL
- 控制台菜单交互

## 数据库准备
先在 MySQL 中执行：
```sql
CREATE DATABASE student_db;
USE student_db;
CREATE TABLE student (
    id INT PRIMARY KEY,
    name VARCHAR(20),
    score FLOAT
);
