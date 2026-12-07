def f(k):
    while(k < 0):
        k += 100
    return k%100

lst = open("input.txt", "r").readlines()
curr = 50
ans = 0
for line in lst:
    mode = line[0]
    n = int(line[1:])
    if(mode == "R"):
        curr += n
    else:
        curr -= n
    curr = f(curr)
    print(curr)
    if(curr == 0):
        ans+=1

print(ans)
