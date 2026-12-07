def f(k):
    while(k < 0):
        k += 100
    return k%100

lst = open("input.txt", "r").readlines()
curr = 50
ans = 0
prev = 50

for line in lst:
    mode = line[0]
    n = int(line[1:])
    if(mode == "R"):
        cycle = abs(int(n/100))
        ans += cycle
        curr += n%100
        if(curr >= 100 and prev != 0):
            ans += 1
    else:
        cycle = abs(int(n/100))
        ans += cycle
        curr -= n%100
        if(curr <= 0 and prev != 0):
            ans += 1
    curr = f(curr)
    # print(curr)
    prev = curr

print(ans)
