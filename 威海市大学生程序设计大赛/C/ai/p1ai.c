#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ==========================================
// 工具函数：将数字格式化为8位字符串（补前导零）
// ==========================================
void format_number(int n, char *s) {
    sprintf(s, "%08d", n);
}

// ==========================================
// 模块1：计算连同号增值
// 找最长的连续相同数字段
// ==========================================
int calc_liantong(char *s) {
    int max_len = 1;
    int cur_len = 1;
    
    for (int i = 1; i < 8; i++) {
        if (s[i] == s[i-1]) {
            cur_len++;
        } else {
            if (cur_len > max_len) max_len = cur_len;
            cur_len = 1;
        }
    }
    if (cur_len > max_len) max_len = cur_len;
    
    // 长度>=3才有增值
    if (max_len < 3) return 0;
    
    // 长度3~8 对应 10%~60%，即增值1~6元
    // 增值 = (max_len - 2) * 10% * 10 = (max_len - 2) * 1
    return (max_len - 2) * 1;
}

// ==========================================
// 模块2：计算连续号增值（顺子）
// 找最长的连续升序或降序段
// ==========================================
int calc_lianshu(char *s) {
    // 分别找最长升序段和最长降序段
    int max_len = 1;
    
    // 升序：相邻差为+1
    int cur_len = 1;
    for (int i = 1; i < 8; i++) {
        if (s[i] - s[i-1] == 1) {
            cur_len++;
        } else {
            if (cur_len > max_len) max_len = cur_len;
            cur_len = 1;
        }
    }
    if (cur_len > max_len) max_len = cur_len;
    
    // 降序：相邻差为-1
    cur_len = 1;
    for (int i = 1; i < 8; i++) {
        if (s[i] - s[i-1] == -1) {
            cur_len++;
        } else {
            if (cur_len > max_len) max_len = cur_len;
            cur_len = 1;
        }
    }
    if (cur_len > max_len) max_len = cur_len;
    
    // 长度>=3才有增值
    if (max_len < 3) return 0;
    
    // 长度3~8 对应 20%~70%，即增值2~7元
    // 增值 = (max_len - 1) * 10% * 10 = (max_len - 1) * 1
    return (max_len - 1) * 1;
}

// ==========================================
// 辅助函数：判断是否是闰年
// ==========================================
int is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// ==========================================
// 辅助函数：获取某月的天数
// ==========================================
int days_in_month(int year, int month) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) return 29;
    return days[month];
}

// ==========================================
// 模块3：计算生日号增值
// 按4/2/2划分，判断是否合法日期
// ==========================================
int calc_shengri(char *s) {
    // 提取年月日
    char year_s[5], month_s[3], day_s[3];
    strncpy(year_s,  s,   4); year_s[4]  = '\0';
    strncpy(month_s, s+4, 2); month_s[2] = '\0';
    strncpy(day_s,   s+6, 2); day_s[2]   = '\0';
    
    int year  = atoi(year_s);
    int month = atoi(month_s);
    int day   = atoi(day_s);
    
    // 月份合法性：1-12
    if (month < 1 || month > 12) return 0;
    
    // 获取该月天数
    int max_days = days_in_month(year, month);
    
    // 日期合法性
    if (day < 1 || day > max_days) return 0;
    
    // 根据该月天数计算增值
    // 31天→10%→1元, 30天→20%→2元, 28天→40%→4元, 29天→60%→6元
    if (max_days == 31) return 1;
    if (max_days == 30) return 2;
    if (max_days == 28) return 4;
    if (max_days == 29) return 6;
    
    return 0;
}

// ==========================================
// 计算单张钞票总价值
// ==========================================
long long calc_value(int n) {
    char s[9];
    format_number(n, s);
    
    long long base = 10;
    long long add = 0;
    
    add += calc_liantong(s);
    add += calc_lianshu(s);
    add += calc_shengri(s);
    
    return base + add;
}

// ==========================================
// 主函数
// ==========================================
int main() {
    char sa[9], sb[9];
    scanf("%s %s", sa, sb);
    
    // 转为整数（题目说编号是绝对值形式输入）
    int a = atoi(sa);
    int b = atoi(sb);
    
    // 确保 a <= b
    if (a > b) {
        int tmp = a; a = b; b = tmp;
    }
    
    long long total = 0;
    for (int i = a; i <= b; i++) {
        total += calc_value(i);
    }
    
    printf("%lld\n", total);
    
    return 0;
}