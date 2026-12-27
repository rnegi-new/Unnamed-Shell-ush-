def parser(command):
    list1 = []
    temp = ""
    for i in range(0, len(command)):
        if(command[i] == ' '):
            print(temp)
            list1.append(temp)
            temp = ""
            continue
        print("Temp is : ", temp)
        
        temp = temp + command[i]
    print(temp)
    list1.append(temp)
    temp = ""
        
    print(list1)

x = input("Enter the statement to parse: ")
parser(x)
