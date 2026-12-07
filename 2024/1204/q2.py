txt = open("input.txt").read().splitlines()


res = 0

for i in range(len(txt)):

    for j in range(len(txt)):

        inbound = (i > 0 and j > 0 and i < len(txt) - 1 and j < len(txt) - 1)
        if txt[i][j] == "A" and inbound:

            if txt[i-1][j-1] + txt[i+1][j+1] == "MS" or txt[i-1][j-1] + txt[i+1][j+1] == "SM":

                if txt[i-1][j+1] + txt[i+1][j-1] == "MS" or txt[i-1][j+1] + txt[i+1][j-1] == "SM":
                
                    res += 1

print(res)