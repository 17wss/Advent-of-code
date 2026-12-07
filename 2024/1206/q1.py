txt = [list(line) for line in open("input.txt").read().splitlines()]

sign = ["^", ">", "v", "<"]
directions = {
    '^': (-1, 0), 
    '>': (0, 1),
    'v': (1, 0), 
    '<': (0, -1)
}

visit = [[0 for _ in range(len(txt[0]))] for _ in range(len(txt))]

starter = [0, 0]
for i in range(len(txt)):
    for j in range(len(txt[0])):
        if txt[i][j] in sign:
            starter = [i, j]
            facing = txt[i][j]
            txt[i][j] = "."

visit[starter[0]][starter[1]] = 1

print("Starting position:", starter)

def bound(x, y):
    return 0 <= x < len(txt) and 0 <= y < len(txt[0])

pos = [starter[0], starter[1]]
direction = facing
while True:

    dx, dy = directions[direction]
    nx, ny = pos[0] + dx, pos[1] + dy

    # Check if out of bounds
    if not bound(nx, ny):
        print(f"Out of bounds at position: {nx}, {ny}")
        break

    # Check if the next position is an obstacle
    if txt[nx][ny] == "#":

        current_index = sign.index(direction)
        direction = sign[(current_index + 1) % 4]
        print(f"Obstacle encountered, turning to {direction}")

    else:
        # Move forward
        pos = [nx, ny]
        visit[pos[0]][pos[1]] = 1
        print(f"Moving to position: {pos}, direction: {direction}")

s = sum(sum(row) for row in visit)
print("Distinct positions visited:", s)
