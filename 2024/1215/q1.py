txt = open("input.txt").read().split("\n\n")
directions = {"^" :(-1 , 0) , "<" : (0 , -1) , ">" : (0 , 1) , "v" : (1 , 0)}
MAP = [list(i) for i in txt[0].splitlines()]
COMMAND = txt[1].replace("\n" , "")
x = 0
y = 0

for i in range(len(MAP)):
    for j in range(len(MAP)):
        if MAP[i][j] == "@":
            x = i
            y = j

for cmd in COMMAND:
    dx = directions[cmd][0]
    dy = directions[cmd][1]
    
    if MAP[x + dx][y + dy] == "#":
        continue
    elif MAP[x + dx][y+dy] == ".":
        MAP[x][y], MAP[x + dx][y + dy] = MAP[x + dx][y + dy] , MAP[x][y]
        
    else:
        n = 0
        fx = x
        fy = y
        
        while(MAP[fx + dx][fy + dy] == "O"):
            n += 1
            fx += dx
            fy += dy

        # Move O
        if MAP[fx + dx][fy + dy] == ".":
            while(n + 1):
                MAP[x + (n+1) * dx][y + (n+1) * dy] = MAP[x + n * dx][y + n * dy]
                n -= 1
            MAP[x][y] = "."
        else:
            continue
    x += dx
    y += dy

# Calculate result 
res = 0
for i in range(len(MAP)):
    for j in range(len(MAP)):

        if(MAP[i][j] == "O"):
            res += 100 * i + j
print(res)