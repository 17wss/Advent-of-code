lines = open("input.txt" , "r").readlines()
safe_count = 0

for line in lines:

    report = [int(k) for k in line.split(" ")]
    delta = [report[i+1] - report[i] for i in range(len(report) - 1)]
    is_safe = 1
    inc = delta[0] > 0

    for num in delta:

        if abs(num) > 3 or abs(num) < 1: 
            is_safe = 0

        elif num < 0 and inc == 1:
            is_safe = 0
            
        elif num > 0 and inc == 0:
            is_safe = 0
            
    safe_count += is_safe

print(safe_count)
    