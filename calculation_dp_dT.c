#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


typedef struct {
    double Speed;
    double fi;
    double fi_degree;
    double alfa;
    double CD_alfa;
    double CL;
    double CD;
    double sigma;
    double CT;
    double CQ;
    double a_cal;
    double VR;
    double dT;
    double dQ;
    double dP;
    double mR2;
    double Torque;
} ResultData;


ResultData cal_a(int i, double d, double B, double R, double V, double OO,
                 double Chord, double Ratio, double Ratio0, double Twist,
                 double a_val, double CL_alfa, double Mass) {
    
    ResultData res;
    
    double r = Ratio * R;
    double r0 = Ratio0 * R;
    
    res.Speed = OO * r * 2.0 * M_PI;
    res.fi = atan((V * (1.0 - a_val)) / res.Speed);
    res.fi_degree = (res.fi * 180.0) / M_PI;
    res.alfa = res.fi_degree - Twist;
    
    res.CD_alfa = ((0.1 * 0.04) * 180.0) / (10.0 * M_PI);
    res.CL = CL_alfa * res.alfa * (M_PI / 180.0);
    res.CD = res.CD_alfa * res.alfa * (M_PI / 180.0);
    
    if (i == 0) {
        res.sigma = B * Chord * r / (M_PI * r * r);
    } else {
        res.sigma = B * Chord * (r - r0) / (M_PI * ((r * r) - (r0 * r0)));
    }
    
    res.CT = (res.CL * cos(res.fi)) + (res.CD * sin(res.fi));
    res.CQ = (res.CL * sin(res.fi)) - (res.CD * cos(res.fi));
    
    // Calculates inverse of terms to match python (((4 * sin^2) / (sigma * CT)) + 1)^-1
    res.a_cal = 1.0 / ( ( (4.0 * pow(sin(res.fi), 2)) / (res.sigma * res.CT) ) + 1.0 );
    
    res.VR = sqrt(pow(V * (1.0 - res.a_cal), 2) + pow(res.Speed, 2));
    
    // Condition mapping for dT
    if (res.alfa < 12.0 && res.alfa > -10.0) {
        if (i == 0) {
            res.dT = B * 0.5 * d * res.VR * res.VR * res.CT * Chord * r;
        } else {
            res.dT = B * 0.5 * d * res.VR * res.VR * res.CT * Chord * (r - r0);
        }
    } else {
        res.dT = 0.0;
    }
    
    // Condition mapping for dQ
    if (res.alfa < 12.0 && res.alfa > -10.0) {
        if (i == 0) {
            res.dQ = B * 0.5 * d * res.VR * res.VR * res.CQ * Chord * r * r;
        } else {
            res.dQ = B * 0.5 * d * res.VR * res.VR * res.CQ * Chord * (r - ((r - r0) / 2.0)) * (r - r0);
        }
    } else {
        res.dQ = 0.0;
    }
    
    res.dP = res.dQ * (OO * 2.0 * M_PI);
    
    if (i == 0) {
        res.mR2 = Mass * pow(r / 2.0, 2);
    } else {
        res.mR2 = Mass * pow(((r - r0) / 2.0) + r0, 2);
    }
    
    res.Torque = res.mR2 * ((OO * 2.0 * M_PI) / 60.0);
    
    return res;
}

int main() {
    // Dataset Inputs
    double d = 1.225;
    double B = 3.0;
    double R = 50.0;
    double V = 9.0;
    double OO = 15.0 / 60.0;
    
    double Chord[10] = {1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2};
    double Ratio[10] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0};
    double Twist[10] = {30.0, 29.0, 24.0, 16.0, 11.0, 8.0, 5.0, 3.0, 2.0, 0.0};
    double a[10]     = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    double Mass[10]  = {3782.8, 1580.6, 920.3, 884.9, 593.8, 592.9, 408.4, 360.6, 211.6, 151.5};
    double CL_alfa   = 5.013;
    
    ResultData aa[10]; // Container for outer loop results
    double AAA[10];    // Temporary buffer holding calculated 'a_cal' values
    
    // Execution Iterations
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < 10; i++) {
  
            double ratio0 = (i == 0) ? Ratio[9] : Ratio[i - 1];
            
            // Execute computation
            ResultData AA = cal_a(i, d, B, R, V, OO, Chord[i], Ratio[i], 
                                  ratio0, Twist[i], a[i], CL_alfa, Mass[i]);
            
            AAA[i] = AA.a_cal; //  AAA.append(AA[10])
            aa[i] = AA;        // aa.append(AA)
        }
        
   
        for (int i = 0; i < 10; i++) {
            a[i] = AAA[i];
        }
    }
    
    // Clean Output Display (Prints aa array contents)
    printf("--- Execution results for 'aa' array (Final Row States) ---\n");
    printf("%-5s | %-8s | %-8s | %-8s | %-8s | %-8s\n", "Idx", "Speed", "fi_deg", "alfa", "a_cal", "VR");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < 10; i++) {
        printf("i=[%d] | %-8.3f | %-8.3f | %-8.3f | %-8.5f | %-8.3f\n", 
               i, aa[i].Speed, aa[i].fi_degree, aa[i].alfa, aa[i].a_cal, aa[i].VR);
    }
    
    return 0;
}
