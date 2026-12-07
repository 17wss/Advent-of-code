from collections import deque

txt = open("input.txt").read().splitlines()

directions = [(1, 0), (0, 1), (-1, 0), (0, -1)]

def in_bound(x, y):
    return 0 <= x < len(txt) and 0 <= y < len(txt[0])

route_count = 0  

for i in range(len(txt)):
    for j in range(len(txt[0])):
        if txt[i][j] == "9":  
            queue = deque([(i, j)])  # Initialize queue with the starting point
            visited = set()
            visited.add((i, j))
            num = 9  # Start number

            while queue and num >= 0:
                next_queue = deque()
                while queue:
                    x, y = queue.popleft()

                    # Check all neighbors
                    for dx, dy in directions:
                        nx, ny = x + dx, y + dy
                        if in_bound(nx, ny) and (nx, ny) not in visited:
                            if int(txt[nx][ny]) == num - 1:
                                next_queue.append((nx, ny))
                                visited.add((nx, ny))
                
                queue = next_queue
                num -= 1
                if num == -1:
                    for p in visited:
                        if int(txt[p[0]][p[1]]) == 0:
                 
                            route_count += 1
                            
print(route_count)
            

