txt = open("input.txt").read().splitlines()
occur = {}

for i in range(len(txt)):

    for j in range(len(txt[0])):

        if txt[i][j] == ".": continue
        if txt[i][j] not in occur:

            occur[txt[i][j]] = []  # Initialize a list for new characters

        occur[txt[i][j]].append((i, j))  # Append the position to the list

def valid(x , y):

    return 1 if x >= 0 and y >= 0 and x < len(txt) and y < len(txt[0]) and (txt[x][y] in "." or txt[x][y] in occur) else 0
 
antinodes = set()

for t in occur.keys():

    for (x1, y1) in occur[t]:

        for (x2, y2) in occur[t]:

            dx = x2 - x1
            dy = y2 - y1
            if dx == 0 and dy == 0:continue
            if valid(x1 - dx, y1 - dy):                    
                    antinodes.add((x1 - dx , y1 - dy))

print(len(antinodes))
