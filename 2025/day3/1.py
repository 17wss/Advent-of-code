lines = open("input.txt").readlines()
ans = 0

for line in lines:

    line = line.replace("\n", "")
    mx_front = -1
    mx_id = -1
    for i in range(len(line) - 1):
        
        if(int(line[i]) > mx_front):
            mx_id = i
            mx_front = int(line[i])
        
    mx_back = -1
    for i in range(len(line)-1 , mx_id, -1):

        mx_back = max(mx_back, int(line[i]))
    
    ans += mx_front * 10 + mx_back

print(ans)