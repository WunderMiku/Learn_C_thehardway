#!/bin/bash
#set -e 
# 我更加倾向去写清楚到底哪里出错了，再退出

# 定义C文件和可执行文件名
C_FILE="ex17_1.cpp"
OUTPUT="ex17_1_test"
DatabaseFile="test_1.db"

# 编译C程序
echo "编译文件..."
gcc $C_FILE -o $OUTPUT 2> /dev/null

# 检查编译是否成功
if [ $? -ne 0 ]; then
    echo "编译失败!"
    exit 1
fi

sleep 1

# 运行程序
echo "创建数据库文件..."
./$OUTPUT $DatabaseFile c 512 100

if [ $? -ne 0 ]; then
    echo "创建数据库失败！"
    exit 1
fi

sleep 1

echo "设置数据1..."
./$OUTPUT $DatabaseFile s 0 Miku Hatsune_Miku@3939.com "A singer"
if [ $? -ne 0 ]; then
    echo "设置 数据1 失败！"
    exit 1
fi

sleep 1

echo "设置数据2..."
./$OUTPUT $DatabaseFile s 1 Rin Kagamine_Rin@1227.com "Another singer"
if [ $? -ne 0 ]; then
    echo "设置 数据2 失败！"
    exit 1
fi

sleep 1

echo "测试命令 l:"
./$OUTPUT $DatabaseFile l
if [ $? -ne 0 ]; then
    echo "命令 list 执行失败！"
    exit 1
fi

sleep 1

echo "测试命令 f 0:"
./$OUTPUT $DatabaseFile f 0 Miku
if [ $? -ne 0 ]; then
    echo "命令 find 执行失败！"
    exit 1
fi

sleep 1

echo "测试命令 f 2:"
./$OUTPUT $DatabaseFile f 2 singer
if [ $? -ne 0 ]; then
    echo "命令 find 执行失败！"
    exit 1
fi
echo

sleep 1

echo "删除可执行文件..."
rm $OUTPUT

