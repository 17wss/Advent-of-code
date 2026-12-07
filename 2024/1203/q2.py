import re

res = 0
s = 1
txt = open("input.txt").read()

mul = re.finditer(r"mul\(([0-9]+),([0-9]+)\)" , txt)

idx = {}

for f in mul:

    idx[f.start()] = (int(f.groups()[0]), int(f.groups()[1]))


for i in range(len(txt) - 7):

    if txt[i:i+4] == "do()":
        s = 1
        
    elif txt[i:i+7] == "don't()":
        s = 0

    try:
        if s == 1:
            
            res += idx[i][0] * idx[i][1]
    
    except Exception:
        pass

print(res)