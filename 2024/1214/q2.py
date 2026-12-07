import re
from statistics import variance

txt = open("input.txt").read()
pattern = r"p=(-?\d+),(-?\d+) v=(-?\d+),(-?\d+)"
W = 101
H = 103

# Find the values using the pattern
match = re.findall(pattern, txt)

position = []
velocity = []

for m in match:
    m = [int(i) for i in m]
    position.append([m[0] , m[1]])
    velocity.append([m[2] , m[3]])

def simulate(t):

    x_position = [pos[0] for pos in position]
    y_position = [pos[1] for pos in position]
    x_velo = [vel[0] for vel in velocity]
    y_velo = [vel[1] for vel in velocity]
    return [((sx + t*vx) % W, (sy + t*vy) % H) for (sx, sy, vx, vy) in zip(x_position , y_position , x_velo , y_velo)]

x_var = 10**50
y_var = 10**50
x = 0
y = 0

for sec in range(max(W , H)):

    xs, ys = zip(*simulate(sec))

    if(variance(xs) < x_var):
        x_var = variance(xs)
        x = sec

    if(variance(ys) < y_var):
        y_var = variance(ys)
        y = sec
    
time = x+((pow(W, -1, H)*(y - x)) % H)*W

print(f"Seconds : {time}")
xs, ys = zip(*simulate(time))
# print(xs)

for i in range(W):
    for j in range(H):
        if (j, i) in zip(xs, ys):
            print("*" , end="")
        else:
            print("." ,  end="")
    print("\n")

# https://www.reddit.com/r/adventofcode/comments/1hdvhvu/comment/m1zws1g/?utm_source=share&utm_medium=web3x&utm_name=web3xcss&utm_term=1&utm_content=share_button
