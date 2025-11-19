#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define pi 3.1415926535897932384626433832795

float x,t;

  
float **heatFTCS(int nxmax, int ntmax, float **u){  //Forward Time, Centered Space finite approximation method
//setting initial conditions
  float L = 0.2032;
  float T = 1.;
  float r = 0.05112;
  float dx = (L/(nxmax -1));
  float dt= (T/(ntmax-1));
  //printf("%f %f\n",dx,dt);

  for(int i=0; i<nxmax;i++){
 
    x = i * dx;  
    //printf("%f\n",x); //test
    if (x < 1.0){
      u[i][0] = 10 * x;
      //printf("%f\n", u[i][0]); //test
      }  
    else{
      u[i][0] = 0;
      //printf("%f\n", u[i][0]); //test
      }
    }  


  for(int j=0; j<ntmax;j++){
    
    t =j* dt;
    u[0][j]=t;
    //printf("%f\n",t); //test
    }
  
  for(int j=0; j<(ntmax); j++){
    
    t = j * dt;
    //printf("%f\n", t);
    for(int i=1;i<=(nxmax-1);i++){
      x = i*dx;
      u[i][j+1] = u[i][j]+ r * (u[i+1][j] - 2.* u[i][j] + u[i-1][j]);
      }
  }  
 
  for (int i=0; i<nxmax; i++){   
    printf("\n");   
    for(int j=0; j<ntmax; j++){
      printf("%f,", u[i][j+1]);
      }
  }  
  return u;
    
}


float **heatBTCS(int nxmax, int ntmax, float **u){   //Backwards Time Centered Space Finite Approximation

  float L = 0.2032;
  float T = 1.;
  float r = 0.05112;
  float dx = (L/(nxmax -1));
  float dt= (T/(ntmax-1));
   
  //printf("%f %f\n",dx,dt);
  
  for(int i=0; i<nxmax;i++){
    x = i * dx;
    //printf("%f\n",x); //test
    
    if (x < 5.0){
      u[i][0] = 10 * x;
      //printf("%f\n", u[i][0]); //test
      }      
    else{
      u[i][0] = 0;
      //printf("%f\n", u[i][0]); //test
      }
    }  
  
  for(int j=0; j<ntmax;j++){
    t =j* dt;
    u[0][j] = t;
    //printf("%f\n",t); //test
    
    }   

  for(int j=0; j<(ntmax); j++){
    float l = ((r*r)*dt)/(dx*dx);
    t = j * dt;
    //printf("%f\n", t);
    
    for(int i=1;i<=(nxmax-1);i++){
      x = i*dx;
      u[i][j] = (1 + 2 * l)* u[i][j+1] - l * (u[i+1][j+1] + u[i-1][j+1]); 
      }
  }
   
  for (int i=0; i<nxmax; i++){
    printf("\n");
    
    for(int j=0; j<ntmax; j++){
      printf("%f,", u[i][j]);
      }
    }
    return u;
  }


float **heatCN(int nxmax, int ntmax, float **u){    //Crank-Nicolson (Weighted Average) Finite Approximation
  
  
  float L = 0.2032;
  float T = 1.;
  float r = 0.05112;
  float dx = (L/(nxmax -1));
  float dt= (T/(ntmax-1));
   
  //printf("%f %f\n",dx,dt);
   
   
   
  for(int i=0; i<nxmax;i++){  
    x = i * dx;   
    //printf("%f\n",x); //test
    
    if (x < 5.0){
      u[i][0] = 10 * x;
      //printf("%f\n", u[i][0]); //test
      }  
    
    else{
      u[i][0] = 0;
      //printf("%f\n", u[i][0]); //test
      }
    }  
  
  for(int j=0; j<ntmax;j++){
    t =j* dt;
    u[0][j] = t;
    //printf("%f\n",t); //test
    }

  for(int j=0; j<(ntmax); j++){
    float l = ((r*r)*dt)/(dx*dx);
    t = j * dt;
    //printf("%f\n", t);
    for(int i=1;i<=(nxmax-1);i++){
      x = i*dx;
      u[i][j+1] = l * (0.5*(u[i+1][j] - 2*u[i][j] + u[i-1][j]) + 0.5*(u[i+1][j+1] - 2 * u[i][j+1] + u[i-1][j+1]) + u[i][j]);
      }
  }
  for (int i=0; i<nxmax; i++){
    //printf("\n");    
    
    for(int j=0; j<ntmax; j++){
    //printf("%f,", u[i][j+1]);
    }
  }
  return u;
}








float** createArray(int m, int n){
  float* values = calloc(m*n, sizeof(float));
  float** rows = malloc(n*sizeof(float*));
  for (int i=0; i<n; i++){    
    rows[i] = values + i*m;
  }
  return rows;
}

int main(){
int nxmax = 11;
int ntmax = 6;
float err;
float** u = createArray(12,7);
heatFTCS(11,6,u);

 
//heatCN(11,6,u);
//err = error();

//printf("%f\n",BTCS);

//printf("%f\n" , CN);

//printf("%f\n", er);

 //fixt();
 //fixx();
}