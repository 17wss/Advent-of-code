import re
from functools import reduce


txt = open("input.txt").read()
pattern = r"p=(-?\d+),(-?\d+) v=(-?\d+),(-?\d+)"
N = 101
M = 103
vector = [0 , 0 , 0 , 0]

# Find the values using the pattern
match = re.findall(pattern, txt)

for m in match:
    m = [int(i) for i in m ]
    position = (m[0] , m[1])
    velocity = (m[2] , m[3])
    position = (position[0] + 100 * velocity[0]) % N, (position[1] + 100 * velocity[1]) % M
    if position[0] < N // 2 and position[1] < M // 2:
        vector[0] += 1
    elif position[0] > N // 2 and position[1] > M // 2:
        vector[1] += 1
    elif position[0] < N// 2 and position[1] > M // 2:
        vector[2] += 1
    elif position[0] >  N // 2 and position[1] < M // 2:
        vector[3] += 1

print(reduce(lambda x, y: x * y, vector))