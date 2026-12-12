import java.util.Scanner;

public class p1a {

    /**
     * 工具函数：将数字格式化为8位字符串（不足补0）
     */
    static String formatNumber(int n) {
        return String.format("%08d", n);
    }

    /**
     * 计算连同号价值
     * 规则：最长连续相同数字长度>=3时，返回 (长度-2)*1
     */
    static int calculateSame(String s) {
        int maxLen = 1;  // 最大连同号长度
        int nowLen = 1;  // 当前连同号长度

        for (int i = 1; i < 8; i++) {
            if (s.charAt(i) == s.charAt(i - 1)) {
                nowLen++;
            } else {
                if (nowLen > maxLen) {
                    maxLen = nowLen;
                }
                nowLen = 1;
            }
        }

        // 处理末尾情况
        if (nowLen > maxLen) {
            maxLen = nowLen;
        }

        if (maxLen < 3) return 0;
        return (maxLen - 2) * 1;
    }

    /**
     * 计算顺子号码价值
     * 规则：最长递增/递减顺子长度>=3时，返回 (长度-1)
     */
    static int calculateShunzi(String s) {
        int maxLen = 1;
        int nowLen = 1;

        // 判断递增顺子（小顺子）
        for (int i = 1; i < 8; i++) {
            if (s.charAt(i) - s.charAt(i - 1) == 1) {
                nowLen++;
            } else {
                if (nowLen > maxLen) {
                    maxLen = nowLen;
                }
                nowLen = 1;
            }
        }
        if (nowLen > maxLen) {
            maxLen = nowLen;
        }

        // 判断递减顺子（大顺子）
        nowLen = 1;
        for (int i = 1; i < 8; i++) {
            if (s.charAt(i) - s.charAt(i - 1) == -1) {
                nowLen++;
            } else {
                if (nowLen > maxLen) {
                    maxLen = nowLen;
                }
                nowLen = 1;
            }
        }
        if (nowLen > maxLen) {
            maxLen = nowLen;
        }

        if (maxLen < 3) return 0;
        return (maxLen - 1);
    }

    /**
     * 判断是否为闰年
     */
    static boolean isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    /**
     * 获取指定年月的天数
     */
    static int monthDays(int year, int month) {
        int[] days = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month == 2 && isLeapYear(year)) {
            return 29;
        }
        return days[month];
    }

    /**
     * 计算生日号码价值
     * 规则：前4位年+中间2位月+最后2位日，合法日期根据月份天数返回对应值
     */
    static int calculateBirthday(String s) {
        // 截取年月日
        String yearStr = s.substring(0, 4);
        String monthStr = s.substring(4, 6);
        String dayStr = s.substring(6, 8);

        int year = Integer.parseInt(yearStr);
        int month = Integer.parseInt(monthStr);
        int day = Integer.parseInt(dayStr);

        // 月份合法性检查
        if (month < 1 || month > 12) return 0;

        // 获取该月最大天数
        int maxDays = monthDays(year, month);

        // 日期合法性检查
        if (day < 1 || day > maxDays) return 0;

        // 根据月份天数返回增值
        if (maxDays == 31) return 1;
        if (maxDays == 30) return 2;
        if (maxDays == 28) return 4;
        if (maxDays == 29) return 6;

        return 0;
    }

    /**
     * 计算单个号码的总价值
     * 基础值10 + 连同号价值 + 生日价值 + 顺子价值
     */
    static long calculateValue(int n) {
        String s = formatNumber(n);

        long base = 10;
        long add = 0;

        add += calculateSame(s);
        add += calculateBirthday(s);
        add += calculateShunzi(s);

        return base + add;
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        // 读取输入的两个号码（字符串形式，避免前导0丢失）
        String sa = scanner.next();
        String sb = scanner.next();

        int a = Integer.parseInt(sa);
        int b = Integer.parseInt(sb);

        // 确保 a <= b
        if (a > b) {
            int tmp = a;
            a = b;
            b = tmp;
        }

        long total = 0;
        for (int i = a; i <= b; i++) {
            total += calculateValue(i);
        }

        System.out.println(total);
        scanner.close();
    }
}