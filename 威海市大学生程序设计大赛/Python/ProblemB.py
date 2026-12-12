# 这里是来解决问题B的Python代码
import sys

def check(a ,K, limit):
    segments = 1
    now = 0
    for i in range(0, a):
        if i > limit:
            return False
        if now + i > limit:
            segments = segments + 1
            now = i
        else:
            now += i
    return segments <= K


def main():
    data = [map(int, sys.stdin.read().split())]
    if not data:
        return
    it = iter(data)
    n = next(it)
    K = next(it)
    a = next
if __name__ == '__main__':
    main()