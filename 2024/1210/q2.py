from collections import deque

txt = open("input.txt").read().splitlines()
txt = [[int(c) for c in line] for line in txt]  # Convert to integers

directions = [(1, 0), (0, 1), (-1, 0), (0, -1)]

def in_bound(x, y):
    return 0 <= x < len(txt) and 0 <= y < len(txt[0])

def dfs(x, y, num, visited):
    if not in_bound(x, y) or (x, y) in visited:
        return 0
    if txt[x][y] != num + 1:
        return 0
    if txt[x][y] == 9:
        return 1
    
    # Add current position to visited
    visited.add((x, y))
    res = 0
    for dx, dy in directions:
        res += dfs(x + dx, y + dy, txt[x][y], visited)
    visited.remove((x, y))  # Backtrack
    return res

route_count = 0

for i in range(len(txt)):
    for j in range(len(txt[0])):
        if txt[i][j] == 0:  # Start at trailheads
            route_count += dfs(i, j, -1, set())
                            
print(route_count)
