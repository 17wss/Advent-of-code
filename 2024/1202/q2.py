lines = open("input.txt" , "r").readlines()
safe_count = 0

def is_safe_report(lst):

    delta = [lst[i+1] - lst[i] for i in range(len(lst) - 1)]
    is_safe = 1
    inc = delta[0] > 0

    for num in delta:

        if abs(num) > 3 or abs(num) < 1: 
            is_safe = 0

        elif num < 0 and inc == 1:
            is_safe = 0

        elif num > 0 and inc == 0:
            is_safe = 0

    return is_safe

for line in lines:

    report = [int(k) for k in line.split(" ")]

    if(is_safe_report(report)):

        safe_count += 1
        
    else:

        for i in range(len(report)):

            temp = report.copy()
            del(temp[i])
            temp1 = report.copy()
            temp1.remove(temp1[i])
            if temp != temp1:
                print(report , temp1 , temp)
            # -----------------
            if is_safe_report(temp):

                safe_count += 1
                break
            
print(safe_count)