txt = open("input.txt").read().split("\n")

rule = {}
update = []

res = 0
s = 1

for line in txt:

    if line == "":

        s = 0
        continue

    if s:
        if int(line.split("|")[0]) not in rule:

            rule[int(line.split("|")[0])] = [int(line.split("|")[1])]
        else:
            rule[int(line.split("|")[0])].append(int(line.split("|")[1]))
    else:
        update.append([int(i) for i in line.split(",")])

for test in update:
    
    current_node = test[0]
    is_valid = 1

    for num in test[1:]:

        child = [i for i in rule[current_node]]


        if num not in child and num != test[-1]:

            is_valid = 0

        current_node = num

        if current_node not in rule.keys() and current_node!= test[-1]:

            is_valid = 0
            break
    
    if is_valid:

        res += test[(len(test)-1) // 2]


    print(is_valid , test)

print(res)
