from functools import cache

txt = [int(i) for i in open("input.txt").read().split(" ")]

@cache
def rec(step , stone):

    if step == 0:
        return 1
    if stone == 0:
        return rec(step - 1, 1)
    if len(str(stone)) % 2 ==0:
        return rec(step - 1, int(str(stone)[:len(str(stone)) // 2])) + rec(step - 1, int(str(stone)[len(str(stone)) // 2:]))
    return rec(step - 1, stone * 2024)

print(sum(rec(75, stone) for stone in txt))