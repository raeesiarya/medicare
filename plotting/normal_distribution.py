import numpy as np
import matplotlib.pyplot as plt

def normal_distribution(x, mu, sigma):
    return (1/(sigma*np.sqrt(2*np.pi))) * np.exp((-1/2)*(((x-mu)/sigma))**2)


temperature = 0

b = temperature + 1
a = temperature - 1
mu = (b+a)/2
variance = (1/12)*((b-a)**2) #Assuming a unifrom distribution

n = 60*5*10


min = -0.1
max = 0.1

x = np.linspace(min,max, 1000)

#average = (normal_distribution(x,0,1)*np.sqrt(sigma**2/n)+mu)
#y = normal_distribution(x, 0, 1)
z = (x-mu)/np.sqrt(variance/n)
y = normal_distribution((x-mu)/np.sqrt(variance/n), 0, 1)


plt.title('Approximation of Uniform Distribution as Normal Distribution')
plt.xlabel('x')
plt.ylabel('Probability Density')
plt.plot(x,y)
plt.show()


#x1 = np.linspace(-10, 10, 1000)
#y1 = normal_distribution(x1,0,1)
