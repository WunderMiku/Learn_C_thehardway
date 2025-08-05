#!/bin/bash
# filepath: /home/misuzu/ysyx-workbench/CPP_study_workbench/ex19/test.sh

set -e

# 检查程序是否存在
if [ ! -x "./ex19" ]; then
    echo "错误: ./ex19 程序不存在或不可执行"
    exit 1
fi


echo -e "---------------------\n\n测试1:正常移动和攻击\n"
echo -e "l\nn\nl\ne\nl\nw\nl\nw\na\na\na\na\ne\n"| ./ex19

echo -e "---------------------\n\n测试2:连续攻击\n"
echo -e "a\na\na\n" | ./ex19

echo -e "---------------------\n\n测试3:无效输入\n"
echo -e "x\nz\ny\n" | ./ex19

echo -e "---------------------\n\n测试4:直接退出\n"
echo -n "" | ./ex19

echo -e "---------------------\n\n所有测试完成"