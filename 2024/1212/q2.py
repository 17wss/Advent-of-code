from collections import deque

txt = open("input.txt").read().splitlines()
alphabet = {}
visited = set()
directions = [(1, 0), (0, 1), (-1, 0), (0, -1)]
regions = []

def in_bound(x , y):
  return (0 <= x < len(txt)) and (0 <= y < len(txt))

# Get region
for i in range(len(txt)):
    for j in range(len(txt)):
        if (i, j) in visited:continue
        region = set()
        visited.add((i , j))
        q = deque([(i , j)])

        while(q):
            x , y = q.popleft()

            for dx,dy in directions:

                if not(in_bound(x + dx , y + dy)):continue
                if txt[x + dx][y + dy] != txt[i][j]:continue
                if (x + dx , y + dy) in region:continue
                region.add((x+dx , y+dy))
                q.append((x+dx , y+dy))

        visited |= region
        regions.append(region)

def sides(region):
    candidate = set()
    for r, c in region:
        for cr , cc in [(r - 0.5 , c -0.5 ) , (r + 0.5 , c - 0.5) , (r + 0.5 , c + 0.5) , (r - 0.5, c + 0.5)]:
            candidate.add((cr,cc))
    corner = 0
    for cr , cc in candidate:
        config = [(sr , sc) in region for sr , sc in [(cr - 0.5 , cc -0.5 ) , (cr + 0.5 , cc - 0.5) , (cr + 0.5 , cc + 0.5) , (cr - 0.5, cc + 0.5)]]
        num = sum(config)
        if num == 1:
            corner += 1
        elif num == 2:
            if config == [True , False , True ,False] or config == [False , True , False , True]:
                corner += 2
        elif num == 3:
            corner += 1
    return corner
print(sum(len(region) * sides(region) for region in regions))


# Reference https://www.youtube.com/watch?v=KXwKGWSQvS0