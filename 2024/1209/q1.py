disk = []

seq = open("input.txt").read()

for n in range(len(seq)):
    
    if n%2 == 0:
        disk.extend([n // 2] * int(seq[n]))
    else:
        disk.extend(["."] * int(seq[n]))


i = 0 
j = len(disk) - 1

while(1):


    while disk[i] != ".":

        i += 1

    while disk[j] == ".":
        j -= 1
    
    if i > j:
        break

    disk[j] , disk[i] = disk[i] , disk[j]

s = 0

for i in range(len(disk)):

    if isinstance(disk[i] , int):
        s += disk[i] * i

print(s)