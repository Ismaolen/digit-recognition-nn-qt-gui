import matplotlib.pyplot as plt
import numpy as np 
import array
sisd_time_list = [];
hidden_LIst_num = [];
simd_time_list = [];
with open("/home/ismail/desktop/semester3/microprozesstechnik/ziffererkennung_ismail_2022_ss/graph_Laufzeit/sisd_time.txt") as f:
    for line in f:
        words = line.split()
        sisd_time_list.append(words[0])
        hidden_LIst_num.append(words[2])

with open("/home/ismail/desktop/semester3/microprozesstechnik/ziffererkennung_ismail_2022_ss/graph_Laufzeit/simd_time.txt") as d:
     for line in d:
        word = line.split()
        simd_time_list.append(word[0])



 #defintion size of titel and x , y kordination
font1 = {'family':'serif','color':'blue','size':20}
font2 = {'family':'serif','color':'darkred','size':15}


plt.plot(hidden_LIst_num, sisd_time_list,  color="blue", linewidth=2.5, linestyle="-", label='sisd_Time')
plt.plot(hidden_LIst_num, simd_time_list, color="green", linewidth=2.5, linestyle="-", label= 'simd_Time')

plt.title('time_think', fontdict = font1)
plt.xlabel('Nummber Of Hiddens', fontdict = font2)
plt.ylabel('time in second', fontdict = font2)
plt.grid(True)
plt.legend()
plt.show()

