import matplotlib.pyplot as plt 
import numpy as np 
import csv 
import os

print("Path at terminal when executing this file")
print(os.getcwd() + "\n")

print("This file path, relative to os.getcwd()")
print(__file__ + "\n")

print("This file full path (following symlinks)")
full_path = os.path.realpath(__file__)
print(full_path + "\n")

print("This file directory and name")
path, filename = os.path.split(full_path)
print(path + ' --> ' + filename + "\n")

print("This file directory only")
print(os.path.dirname(full_path))


def heat_diff_plot(dataset,model_soln,show= False):
    #initiailize position, time and diffusion
    x = []
    t = []
    u = []
    full_path = os.path.realpath(__file__)
    path , filename = os.path.split(full_path)
    data_csv = f'{path}\{dataset}'
    with open(data_csv,'r') as csvfile:
        model = csv.reader(csvfile, delimiter = ',')
        for row in model:
            x.append(float(row[0]))
            t.append(float(row[1]))
            u.append(float(row[2]))

    x_ = set(x)
    t_ = set(t)

    plt.contourf(sorted(t_), sorted(x_), np.array(u).reshape(len(x_),len(t_)),500, cmap=plt.cm.afmhot)
    plt.xlabel("Time")
    plt.ylabel('Position')
    plt.title(f'Heat Diffusion Model Solved Using {model_soln}')
    plt.colorbar()

    if show:
        plt.show()


def spatial_temp_profile(L,r,x, show = False):
    plt.figure(figsize = (10,8))
    plt.xlabel('Position')
    plt.ylabel('Temperature')
    plt.title('Spatial Temperature Profile')

    for t in range(10):
        u = (np.exp(-r*(((np.pi)/L)**2) * t/50)) * (np.sin(((np.pi)*x)/L))
        plt.plot(x, u, label = "t={}".format(t))
        plt.legend(loc= 'lower left')
    if show:
        plt.show()

def time_temp_profile(L,r, t, show = False):
    plt.figure(figsize = (10,8))
    plt.xlabel('Position')
    plt.ylabel('Temperature')
    plt.title('Spatial Temperature Profile')

    for x in range(10):
        u = (np.sin(((np.pi)*x/50)/L)) * (np.exp(-r*(((np.pi)/L)**2)*t))
        plt.plot(t, u, label = "x={}".format(x))
        plt.legend(loc = 'best')

    if show:
        plt.show()


datasets = ['BTCS_data.csv','CN_data.csv','FTCS_data.csv','PDE_data.csv']
model_soln = ['BTCS', 'CN', 'FTCS', 'PDE']

for i in range(len(datasets)):
    heat_diff_plot(datasets[i],model_soln[i], show = True)


L = 0.2032
r = 0.05112
t = np.arange(0,1.0,0.01)
x = np.arange(0,1,0.02032)

spatial_temp_profile(L,r,x,show = True)

time_temp_profile(L,r,t, show = True)