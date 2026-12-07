line = open("input.txt" , "r").readlines()
left_side = []
right_side = []
distance = 0

for i in line:
    left_side.append(int(i.split("   ")[0]))
    right_side.append(int(i.split("   ")[1]))

while(len(left_side) > 0):
    distance += abs(max(left_side) - max(right_side))
    left_side.remove(max(left_side))
    right_side.remove(max(right_side))

print(distance)