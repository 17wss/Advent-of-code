import re
txt = open("input.txt").read().splitlines()
s = 0

def test(lst):
   
    num = int(lst[0])
    result = [int(lst[1])]

    for i in lst[2:]:
        
        i = int(i)
        new_result = set()
        for pos in result:
           
            new_result.add(pos * i)
            new_result.add(pos + i)
            new_result.add(int(str(pos) + str(i)))

        result = list(new_result)


    return 1 if num in result else 0


for line in txt:
    lst = re.findall(r"[0-9]+", line)
    s += test(lst) * int(lst[0])

print(s)