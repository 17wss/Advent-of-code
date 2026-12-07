txt = open("input.txt").read().splitlines()
visited = [[0]*len(txt) for _ in range(len(txt))]
alphabet = {}
res = 0
directions = [(1, 0), (0, 1), (-1, 0), (0, -1)]

def in_bound(x, y):
    return 0 <= x < len(txt) and 0 <= y < len(txt)

def calc_side(i , j , c):
    side = 4
    for d in directions:
        if in_bound(i + d[0] , j + d[1]):
            if txt[i + d[0]][j + d[1]] == c:
                side -= 1
    return side


for i in txt:
    for j in i:
        if j not in alphabet.keys():
            alphabet[j] = 1

sign = 0

for c in alphabet:
    
    
    for i in range(len(txt)):
        for j in range(len(txt)):
            
            if txt[i][j] == c and visited[i][j] == 0:

                area = 0
                perimeter = 0
                point = [(i , j)]
                visited[i][j] = 1

                while(point):
                    # print(point)
                    for x,y in point:
                        # print((x,y) , c , calc_side(x, y, c) , visited)
                        perimeter += calc_side(x , y , c)
                        area += 1
                        visited[x][y] = 1
                        # print(visited)

                    for (x,y) in point:
                        for dx,dy in directions:

                            if not(in_bound(x + dx , y + dy)):continue
                            if (x + dx ,y + dy) in point:continue
                            if visited[x + dx][y + dy] == 0 and txt[x + dx][y + dy] == c:
                                point.append((x+dx , y+dy))

                    point = [(x, y) for x, y in point if visited[x][y] == 0]
                
                res += perimeter * area

print(res)