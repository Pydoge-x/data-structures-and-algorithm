#include <stdio.h>

#define MAXN 100005

int n, K;
int a[MAXN];

// 检查给定的上限 limit 是否可行
// 可行返回 1，不可行返回 0
int check(long long limit) {
    // 如果某个单独的酒箱数就超过了上限，直接不可行
    for (int i = 0; i < n; i++) {
        if (a[i] > limit) return 0;
    }
    
    int segments = 1;           // 当前已经分出的段数（至少1段）
    long long current_sum = 0;  // 当前段已经累加的和
    
    for (int i = 0; i < n; i++) {
        if (current_sum + a[i] > limit) {
            // 加上 a[i] 会超限，就在前一个位置切一刀，另起一段
            segments++;
            current_sum = a[i];
        } else {
            // 不会超限，继续往当前段里装
            current_sum += a[i];
        }
    }
    
    // 最终段数 ≤ K 就说明可以做到
    return segments <= K;
}

int main() {
    // 读入 n 和 K
    scanf("%d %d", &n, &K);
    
    long long low = 0, high = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        // 下界至少是最大的单个格子
        if (a[i] > low) low = a[i];
        // 上界最大是所有酒的总和
        high += a[i];
    }
    
    long long ans = high;
    // 二分查找最小的可行上限
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (check(mid)) {
            // 如果 mid 可行，尝试找更小的
            ans = mid;
            high = mid - 1;
        } else {
            // 不可行，需要增大上限
            low = mid + 1;
        }
    }
    
    printf("%lld\n", ans);
    return 0;
}