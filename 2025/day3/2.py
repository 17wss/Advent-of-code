lines = open("input.txt").read().splitlines()

NEED = 12
ans = 0

for s in lines:
    k = len(s) - NEED
    stack = []

    for ch in s:
        d = int(ch)
        while stack and k > 0 and stack[-1] < d:
            stack.pop()
            k -= 1
        stack.append(d)

    if k > 0:
        stack = stack[:-k]

    num = 0
    for d in stack[:NEED]:
        num = num * 10 + d

    ans += num

print(ans)
