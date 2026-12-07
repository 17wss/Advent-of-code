line = open("input.txt").read()
ans = 0
for ln in line.split(","):
    i, j = int(ln.split("-")[0]), int(ln.split("-")[1])
    for k in range(i ,j+1):
        if not(len(str(k)) % 2): # split k to two same-length string is impossible
            s = str(k)
            if(s[0:len(s)//2] == s[len(s)//2 :]):
                ans += k
                print(k)

print(ans)