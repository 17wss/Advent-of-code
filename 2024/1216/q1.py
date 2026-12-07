from collections import deque

MAP = [[w for w in line] for line in open("input.txt").read().splitlines()]
DIRECTION = {"^" : (-1 , 0), ">" : (0, 1), "v" : (1, 0), "<" : (0, -1)}
STARTER = [0 , 0]
cost_record = set()

def pos_direction(dir):
    if dir == "<":
        return ["^", "<", "v"]
    elif dir == ">":
        return ["^", ">", "v"]
    elif dir == "^":
        return ["<", "^", ">"]
    elif dir == "v":
        return ["<", "v", ">"]
    
def is_valid(i , j):
     
    if 0 <= i < len(MAP) and 0 <= j < len(MAP[0]):
        return 1 if MAP[i][j] != "#" else 0
    return 0

STARTER=(len(MAP) - 2, 1)
END = (1 , len(MAP) - 2)
queue = deque([[STARTER , 0 , ">"]])
MAP[STARTER[0]][STARTER[1]] = 0

while(queue):

    
    position ,cost , point_dir = queue.popleft()

    for d in pos_direction(point_dir):

        nx = position[0] + DIRECTION[d][0]
        ny = position[1] + DIRECTION[d][1]
        ncost = cost + 1 if d == point_dir else cost + 1001
        if not(is_valid(nx , ny)):
            continue
   
        if MAP[nx][ny] in ["." , "E"] or (isinstance(MAP[nx][ny], int) and MAP[nx][ny] > ncost):
            
            MAP[nx][ny] = ncost
            queue.append(([nx , ny] , ncost , d))
        
    # print(MAP  ,queue)
    # input()
    # if cost_record:
    #     print(cost_record)

print(MAP[END[0]][END[1]])