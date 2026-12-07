disk = []

seq = open("input.txt").read()

for n in range(len(seq)):
    
    if n%2 == 0:
        disk.extend([n // 2] * int(seq[n]))
    else:
        disk.extend(["."] * int(seq[n]))


i = 0 
j = len(disk) - 1

back = len(disk) - 1

while True:
    id = None
    from_indicies = []
    to_indicies = []

    while back >= 0:
        item = disk[back]
        if item != '.' and (id == None or id == item):
            id = item
            from_indicies.append(back)
            back -= 1
        elif item == '.' and len(from_indicies) == 0:
            back -= 1
        else:
            break

    front = 0

    while front <= back:
        item = disk[front]
        if item == '.':
            to_indicies.append(front)
            if len(to_indicies) == len(from_indicies):
                for a, b in zip(from_indicies, to_indicies):
                    disk[a], disk[b] = disk[b], disk[a]

                break
        else:
            to_indicies = []
        front += 1

    if back < 0:
        break


s = 0

for i in range(len(disk)):

    if isinstance(disk[i] , int):
        s += disk[i] * i

print(s)

