from tqdm import tqdm
txt = [int(i) for i in open("input.txt").read().split(" ")]

arr = txt.copy()
for _ in tqdm(range(25)):

    res_arr = []
    for x in range(len(arr)):

        if len(str(arr[x])) % 2 == 0:
            num = str(arr[x])
            res_arr.extend([int(num[:len(num) // 2]) , int(num[len(num) // 2:])])
        elif arr[x] == 0:
            res_arr.append(1)
        else:
            res_arr.append(arr[x] * 2024)

    # print(res_arr)
    arr = res_arr[:]
    res_arr.clear()

print(len(arr))