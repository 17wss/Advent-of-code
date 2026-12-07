from tqdm import tqdm
import copy

txt = [list(line) for line in open("input.txt").read().splitlines()]

sign = ["^", ">", "v", "<"]
directions = {
    '^': (-1, 0), 
    '>': (0, 1),
    'v': (1, 0), 
    '<': (0, -1)
}


starter = [0, 0]
for i in range(len(txt)):
    for j in range(len(txt[0])):
        if txt[i][j] in sign:
            starter = [i, j]
            facing = txt[i][j]
            txt[i][j] = "x"



def bound(x, y):
    return 0 <= x < len(txt) and 0 <= y < len(txt[0])


def game(x, y):

    pos = [starter[0], starter[1]]
    direction = facing
    v = set()
    temp_map = copy.deepcopy(txt)
    temp_map[x][y] = "#"
    while True:

        v.add((pos[0],pos[1],direction))
        dx, dy = directions[direction]
        nx, ny = pos[0] + dx, pos[1] + dy

        # Check if out of bounds
        if not bound(nx, ny):
            return 0

        # Check if the next position is an obstacle
        if temp_map[nx][ny] == "#":
            current_index = sign.index(direction)
            direction = sign[(current_index + 1) % 4]

        else:
            # Move forward
            pos = [nx, ny]

            if (pos[0], pos[1], direction) in v:
                return 1

s = 0

for i in tqdm(range(len(txt))):

    for j in range(len(txt)):

            s += game(i , j)

print(s)