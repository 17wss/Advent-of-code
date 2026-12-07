txt = open("input.txt").read().splitlines()


res = 0

for line in txt:

    res += line.count("SAMX") + line.count("XMAS")

for i in range(len(txt)):

    horizon_line = ""

    for j in range(len(txt)):

        horizon_line += txt[j][i]
    
    res += horizon_line.count("SAMX") + horizon_line.count("XMAS")

for i in range(len(txt) - 3):

    for j in range(len(txt) - 3):

        left_top = txt[i][j] + txt[i+1][j+1] + txt[i+2][j+2] + txt[i+3][j+3]
        right_top = txt[i+3][j] + txt[i+2][j+1] + txt[i+1][j+2]+ txt[i][j+3]

        if left_top == "XMAS" or  left_top == "SAMX":
            res += 1
            
        if right_top == "XMAS" or  right_top == "SAMX":
            res += 1
        
print(res)
