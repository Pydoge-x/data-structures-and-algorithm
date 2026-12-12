// 完成Problem A. 收藏家题目，详情请见./高职组题目.pdf内容

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 工具函数，将数字转换为字符串处理
void format_number(int n, char *s) {
    sprintf(s, "%08d", n);
}

// 计算连同号码
int calculate_same(char *s) {
    // 定义最大连同号长度
    int max_len = 1;
    // 定义当前连同号的长度
    int now_len = 1;

    for (int i = 1; i < 8; i++) {
        // 判断当前位的数字和后一个数字是否相同
        if (s[i] == s[i - 1]) {
            now_len++;
            // 如果当前一个数字和后一个数字值相同，那么就使now_len不断加一
        }
        else {
            if (now_len > max_len) {
                max_len = now_len;

            }
            now_len = 1;
            // 如果当前一个数字和后一个数字值不相同，那么就判断当前的now_len 是否比max_len大如果：True，那么就将now_len的值赋值给max_len，这就是当前找到的最大相同数字的长度。

        }
    }

    if (now_len > max_len) {
        max_len = now_len;
    }

    if (max_len < 3) return 0;

    return (max_len - 2) * 1;

}

// 计算顺子号码
int calculate_shunzi(char *s) {
    // 初始化最大顺子长度
    int max_len = 1;
    // 初始化当前顺子长度
    int now_len = 1;

    // 1. 判断小顺子
    for (int i = 1; i < 8; i++) {

        // 判断当前
        if (s[i] - s[i - 1] == 1) {
            // 如果后一个比当前的值大1，那么就使得now_len++
            now_len++;
        }
        else {
            if (now_len > max_len) {
                max_len = now_len;
            }
            now_len = 1;
        }
    }

    if (now_len > max_len) {
        max_len = now_len;
    }

    now_len = 1;

    // 2.  判断大顺子
    for (int i = 1; i < 8;i++) {
        if (s[i] - s[i - 1] == -1) {
            // 如果后一个比当前的值小1,那么就让now_len++
            now_len++;
        }
        else {
            if (now_len > max_len) {
                max_len = now_len;
            }
            now_len = 1;
        }
    }
    if (now_len > max_len) max_len = now_len;
    if (max_len < 3) return 0;

    return (max_len - 1);
}


// 计算闰年
int run_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 获取月的天数
int month_days(int year, int month) {
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && run_year(year)) return 29;
    return days[month];
}

// 计算出生年月日
int calculate_birthday(char *s) {
    // 切割字符串，前四位为年，中间两位为月，结尾两位为日
    char year_s[5], month_s[3], day_s[3];
    strncpy(year_s, s, 4);
    year_s[4] = '\0';
    strncpy(month_s, s + 4, 2);
    month_s[2] = '\0';
    strncpy(day_s, s + 6, 2);
    day_s[2] = '\0';

    // 将字符串转换为数字
    int year = atoi(year_s);
    int month = atoi(month_s);
    int day = atoi(day_s);

    // 如果超出月份范围，就返回false;
    if (month < 1 || month >12) return 0;

    // 获取该月的天数
    int max_days = month_days(year, month);

    // 日期合法性
    if (day < 1 || day > max_days) return 0;

    // 计算增值数
    if (max_days == 31) return 1;
    if (max_days == 30) return 2;
    if (max_days == 28) return 4;
    if (max_days == 29) return 6;

    return 0;
}

// 计算单个钞票的总价值,这里使用long long 避免int溢出
long long calculate_value(int n) {
    char s[9];
    format_number(n, s);

    long long base = 10;
    long long add = 0;

    add += calculate_same(s);
    add += calculate_birthday(s);
    add += calculate_shunzi(s);

    return base + add;
}


// 主函数
int main() {
    char sa[9], sb[9];
    scanf("%s %s", sa, sb);

    // 转为整数
    int a = atoi(sa);
    int b = atoi(sb);

    // 确保 a <= b
    if (a > b) {
        int tmp = a; a = b; b = tmp;
    }
    long long total = 0;
    for (int i = a; i <= b; i++) {
        total += calculate_value(i);
    }

    printf("%lld\n", total);

    return 0;
}