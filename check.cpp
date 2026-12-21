/*
 * @kangkang 
 */
#include "check.h"

using namespace std;

vector< vector< pair<int, int> > > check::getCheck(image &im){     
        vector< vector< pair<int, int> > > post = getV(im);
        return post;
}


vector< vector< pair<int, int> > > check::getV(image &im){
     vector< vector< pair<int, int> > > position;
     vector< vector<pre> > v = im.getImage();
     int xx, yx;    
       
//*/////////////////////////////////////////////////////////////////////////////
     vector<double> xz;
     vector<double> yz;   
     double stdv = -1;   
for(int i = 0 - rg; i <= rg; i++){
                
                double xl = i * 1.0 / v[0].size();
                vector<int> zb;
                if(i >= 0){                    
                  for(int l = 0; l < v[0].size(); l++){                    
                           zb.push_back(round(0 + xl * l));    
                  }
                }else{
                  for(int l = 0; l < v[0].size(); l++){                    
                           zb.push_back(round(0 - i + xl * l));    
                  }                      
                }                    
                vector<double> xzt;
                
                for(int k = 0; k < v.size(); k++){
                      double sum = 0;
                      if(zb[0] + k < v.size() && zb[zb.size() - 1] + k < v.size()){
                        for(int t = 0; t < zb.size(); t++){
                              sum += v[zb[t] + k][t];        
                        }
                        xzt.push_back(sum); 
                      }else{ break; }  
                        
                } 
                double stp = stdf(xzt);
                if(stp > stdv){
                           stdv = stp;
                           xz = xzt;
                           xx = i;       
                }
                             
}
      stdv = -1;
for(int i = 0 - rg; i <= rg; i++){
                
                double xl = i * 1.0 / v.size();
                vector<int> zb;
                if(i >= 0){                    
                  for(int l = 0; l < v.size(); l++){                    
                           zb.push_back(round(0 + xl * l));    
                  }
                }else{
                  for(int l = 0; l < v.size(); l++){                    
                           zb.push_back(round(0 - i + xl * l));    
                  }                      
                }                    
                vector<double> xzt;
                
                for(int k = 0; k < v[0].size(); k++){
                      double sum = 0;
                      if(zb[0] + k < v[0].size() && zb[zb.size() - 1] + k < v[0].size()){
                        for(int t = 0; t < zb.size(); t++){
                              sum += v[t][zb[t] + k];        
                        }
                        xzt.push_back(sum); 
                      }    
                        
                } 
                double stp = stdf(xzt);
                if(stp > stdv){
                           stdv = stp;
                           yz = xzt;
                           yx = i;    
                }
                             
}     
int stopx = xz.size() / step;
int stopy = yz.size() / step;
vector<int> outx;
vector<int> outy;
int tim = 0;

for(int n = 1; n <= stopx; n++){
   double minx = 1e300;
   double mxp;
   int usr;
   int dsr;
   if(n == 1){usr = tim + step * n;dsr = tim + r;}
   else{usr = tim + step + step / sr + r>xz.size() - 1?xz.size() - 1:tim + step + step / sr + r;dsr = tim + step - step / sr;}  
   for(int i = dsr; i <= usr; i++){
      double tmx = 0;     
      for(int j = i - r; j < i; j++){
          tmx+=xz[j];            
      } 
      if(tmx < minx){
             minx = tmx;  
             mxp = i;     
      }    
   }
   tim = mxp;
   outx.push_back(mxp);
} 
tim = 0;
for(int n = 1; n <= stopy; n++){
   double minx = 1e300;
   double mxp;
   int usr;
   int dsr;
   if(n == 1){usr = tim + step * n;dsr = tim + r;}
   else{usr = tim + step + step / sr + r>yz.size() - 1?yz.size() - 1:tim + step + step / sr + r;dsr = tim + step - step / sr;}  
   for(int i = dsr; i <= usr; i++){
      double tmx = 0;     
      for(int j = i - r; j < i; j++){
          tmx+=yz[j];            
      } 
      if(tmx < minx){
             minx = tmx;  
             mxp = i;     
      }    
   }
   tim = mxp;
   outy.push_back(mxp);
}   

//for(int t1 = 0; t1 < outx.size(); t1++){
        //cout<<outx[t1]<<"\t";        
//}
//cout<<endl;

//for(int t2 = 0; t2 < outy.size(); t2++){
        //cout<<outy[t2]<<"\t";
//}
//cout<<endl;

vector< vector<int> > pox;
vector< vector<int> > poy;

int oi;
if(xx >= 0){ 
      oi = 0;
}else{
      oi = 0 - xx;   
}
for(int l = 0; l < outx.size(); l++){
    vector<int> temp;
    for(int i = 0; i < v[0].size(); i++){
        temp.push_back(round(oi + xx * 1.0 / v[0].size() * i) + outx[l]);        
    }
    pox.push_back(temp);
}
if(yx >= 0){ 
      oi = 0;
}else{
      oi = 0 - yx;   
}
for(int l = 0; l < outy.size(); l++){
    vector<int> temp;
    for(int i = 0; i < v.size(); i++){
        temp.push_back(round(oi + yx * 1.0 / v.size() * i) + outy[l]);        
    }
    poy.push_back(temp);
}

for(int i = 0; i < pox.size() - 1; i++){
        for(int j = 0; j < poy.size() - 1; j++){  
            vector< pair<int, int> > tp; 
            pair<int, int> p1;
            pair<int, int> p2;
            pair<int, int> p3;
            pair<int, int> p4;       
            int min1=10000;
            int min2=10000;
            int min3=10000;
            int min4=10000; 
              
            for(int t1 = 0; t1 < v.size(); t1++){
                    for(int t2 = 0; t2 < v[t1].size(); t2++){
                            
                            if(abs(t2 - poy[j][t1]) + abs(t1 - pox[i][t2]) < min1){
                                  min1 = abs(t2 - poy[j][t1]) + abs(t1 - pox[i][t2]);
                                  p1 = make_pair(t1, t2);
                            }
                            if(abs(t2 - (poy[j+1][t1] - r - 1)) + abs(t1 - pox[i][t2]) < min2){
                                  min2 = abs(t2 - (poy[j+1][t1] - r - 1)) + abs(t1 - pox[i][t2]);
                                  p2 = make_pair(t1, t2);
                            }
                            if(abs(t2 - poy[j][t1]) + abs(t1 - (pox[i+1][t2] -r - 1)) < min3){
                                  min3 = abs(t2 - poy[j][t1]) + abs(t1 - (pox[i+1][t2] -r - 1));
                                  p3 = make_pair(t1, t2);
                            }
                            if(abs(t2 - (poy[j+1][t1] - r - 1)) + abs(t1 - (pox[i+1][t2] -r - 1)) < min4){
                                  min4 = abs(t2 - (poy[j+1][t1] - r - 1)) + abs(t1 - (pox[i+1][t2] -r - 1));
                                  p4 = make_pair(t1, t2);
                            }    
                                
                    }        
            }
            tp.push_back(p1);tp.push_back(p2);tp.push_back(p3);tp.push_back(p4);
            position.push_back(tp);
        }        
}
//*/////////////////////////////////////////////////////////////////////////////           
        return  position;           
}

double check::stdf(vector<double> &v){
      double ave = 0;
      for(vector<double>::iterator it = v.begin(); it != v.end(); it++){
                                   ave += *it;                             
      } 
      ave /= v.size();
      double distance = 0;
      for(int i = 0; i < v.size(); i++){
              distance += abs(v[i] - ave);        
      }
      distance /= v.size();
      return distance;
}



/*
#include "readWriteTIFF.h"
int main(void){
        readWriteTIFF rwt;
        rwt.load("test_check_dnb9.tif");
        image im(rwt);
        check ck;
        ck.getCheck(im, false); 
}
*/
