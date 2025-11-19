#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "cpgplot.h"
#define pi 3.1415926535897932384626433832795

int fixt()    
{
  //----------------------------------------------------------------------
  //Spatial temperature profile with fixed time using FTCS model
  //----------------------------------------------------------------------
  const int nintervals = 20;
  const int numax = 10;
  const int nxmax = 11;
  float x[nxmax+1], u[numax+1];
  int i;
  float L = 0.2032;
  float r = 0.05112;
  float dx = (L/(nxmax -1));
  float u0 = 3.;
  float t0 = 0.102;
  
  if (!cpgopen("/XWINDOW")) return 1;
  
  // Set-up plot axes
  cpgenv(0.,5.0,0.,5.0,0,2);
  // Label axes
  cpglab("x", "u", "Spatial Temperature Profile");

  // Change plot colour to colour 4 (BLUE)
  cpgsci(4);
  
  // Compute the function at the points
  for (i=0;i<=nintervals;i++) {
    x[i] = dx*i;
    u[i] = ((4.*u0)/pi)*(exp( -pi * pi * t0))*sin(pi * (x[i]));
  }
  // Plot the curve  
  cpgline(nintervals+1,x,u);
  
  // Pause and then close plot window
  cpgclos();
 
}    


int fixx()    
{

  //----------------------------------------------------------------------
  //Temperature profile with fixed position using FTCS model
  //----------------------------------------------------------------------
  const int nintervals = 10;
  const int ntmax = 6;
  float t[ntmax+1], u[nintervals+1];
  float T = 1.;
  float r = 0.05112;
  float dt= (T/(ntmax-1));
  float x0 = 0.5;
  float u0 = 1.;
  int i;

  if (!cpgopen("/XWINDOW")) return 1;

  // Set-up plot axes
  cpgenv(0.,2.0,0.,2.0,0,2);
  // Label axes
  cpglab("Time", "Temperature ", "Temperature Profile in Time");
  // Change plot colour to colour 4 (BLUE)
  cpgsci(4);
  // Compute the function at the points
  for (i=0;i<=nintervals;i++) {
    t[i] = dt*i;
    u[i] = (((4.*u0)/pi)*sin(pi * (x0))) * (exp( -pi * pi * t[i]));
  }

  // Plot the curve  
  cpgline(nintervals+1,t,u);
  // Pause and then close plot window
  cpgclos();
}