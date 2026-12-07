import re
txt = open("input.txt").read()

res = 0

pattern = re.compile(r"mul\(([0-9]+),([0-9]+)\)")
for num1 , num2 in re.findall(pattern , txt):
    
    res += int(num1) * int(num2) 

print(res)