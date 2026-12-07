def factor(k):
    lst = []
    for i in range(1, k):
        if(k%i == 0):
            lst.append(i)
    return lst

line = open("input.txt").read()
ans = 0
for ln in line.split(","):
    i, j = int(ln.split("-")[0]), int(ln.split("-")[1])
    for k in range(i ,j+1):
        s = str(k)
        lst = factor(len(s))
        p = 0
        for z in lst:
            f = s[0:z]
            p = 1
            for b in range(z, len(s),z):
                # print(s[b : b+z])
                if(f != s[b : b+z]):
                    p = 0
            if(p):
                ans += k
                break
                

print(ans)