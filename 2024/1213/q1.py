import re

def find_sol(a , b , c1 , c , d , c2):
    x = (c1*d - c2*b) /  (a*d - b *c)
    y = (a*c2 - c*c1) /  (a*d - b *c)
    if int(x) != x or int(y) != y:
        return (-1 , -1)
    elif x < 0 or y < 0 or x > 100 or y > 100:
        return (-1 , -1)
    else:
        return (x , y)
txt = open("input.txt").read()
pattern = r"Button A: X\+(\d+), Y\+(\d+)\nButton B: X\+(\d+), Y\+(\d+)\nPrize: X=(\d+), Y=(\d+)"
match = re.findall(pattern, txt)
result = 0

for m in match:

    m = [int(i) for i in m]
    x, y  = find_sol(m[0], m[2] , m[4] , m[1], m[3] , m[5])
    if (x , y) == (-1 , -1):
        continue
    result += 3 * x + y

print(round(result))