line = open("input.txt" , "r").readlines()
left_side = []
right_side = []
similarity = 0

for i in line:
    left_side.append(int(i.split("   ")[0]))
    right_side.append(int(i.split("   ")[1]))


print(sum(right_side.count(x) * x for x in left_side))