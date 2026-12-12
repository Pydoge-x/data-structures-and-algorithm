// 这段代码用来解决ProblemB的问题

#include <stdio.h>

#define MAXN 100005

int n, K;
int a[MAXN];

// 检查给定的上限是否可行，如果可行返回1，不可行返回0
int check(long long limit) {
    // 如果某个单独的酒箱数量超过了上限，直接不可行
    for (int i = 0; i < n; i++) {
        if (a[i] > limit) return 0;
    }

    int segments = 1; // 当前已经分出的段数
    long long now_sum = 0; // 当前段已经累加的和

    for (int i = 0; i < n; i++) {
        if (now_sum + a[i] > limit) {
            // 如果加上a[i]会超过上限，就在前面的一个位置砍一刀
            segments++;
            now_sum = a[i];
        }
        else {
            // 如果没超过限制，就继续往里面装
            now_sum += a[i];
        }
    }

    // 最终段数 ≤k就说明可以做到
    return segments <= K;
}

int main() {
    // 读入n和K
    scanf("%d %d", &n, &K);

    long long low = 0, high = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        // 下界至少是最大的单个格子
        if (a[i] > low) low = a[i];
        // 上界最大的是所有酒的总和
        high += a[i];
    }

    long long ans = high;

    // 二分查找最小的可行上限
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (check(mid)) {
            // 如果mid可行，尝试找更小的
            ans = mid;
            high = mid - 1;
        }
        else {
            // 如果不可行，就增大上限
            low = mid + 1;
        }
    }

    printf("%lld\n", ans);

    return 0;
}