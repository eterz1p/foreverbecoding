from matplotlib import pyplot as plt
import numpy as np

min = 1
max = 500

x = np.array(range(min,max+1))
y1 = x - 1

def mcount(n):
	c = -2
	while( n > 0 ):
		c += 1
		if ( n%2 == 1 ):
			c += 1
		n /= 2
	return c
	
y2 = [mcount(z) for z in x]	
	
plt.autoscale(tight = True)
plt.plot(x,y1)
plt.plot(x,y2,c='r')
plt.show()
