
import matplotlib.pyplot as plt
import numpy as np 
time_list = [];
numElements = [];

with open("/home/ismail/desktop/semester3/microprozesstechnik/ziffererkennung_ismail_2022_ss/graph_Laufzeit/think_time_sisd.txt") as f:
    for line in f:
        words = line.split()
        time_list.append(words[0])
        numElements.append(words[1])

# defintion size of titel and x , y kordination
font1 = {'family':'serif','color':'blue','size':20}
font2 = {'family':'serif','color':'darkred','size':15}
   



plt.plot(time_list)
plt.plot(numElements)
plt.title('time_think', fontdict = font1)
plt.xlabel('time', fontdict = font2)
plt.ylabel('NumElements', fontdict = font2)
plt.grid(axis = 'y')
plt.show()

