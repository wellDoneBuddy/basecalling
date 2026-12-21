/*
 * @kangkang
 */

#include "BB.h"

using namespace std;

void BB::MLR(Intensity &its, vector< vector<float> > &position, vector<short> &atcg){//³éÑù/////////////////// 
    int fcy5 = 2;///////////////////////////////////////////////////////////////
    int fcy3 = 3;///////////////////////////////////////////////////////////////
    vector< vector<float> > newPs;
    for(long long i = 0; i < position.size(); i++){
             bool flag = false;
             for(int j = 1; j < 5; j++){////////////////////////////////////////
                     if(position[i][0] == position[i][j]){
                                       flag = true; 
                                       break;                 
                     }        
             }  
             if(!flag){newPs.push_back(position[i]);}      
    }
vector< vector<db> > it = its.getIntensity(); 
vector< vector<db> > out = it;
   
for(int j = prefix; j < it[0].size(); j += bsize){ 
           
    for(register short i = 0; i < bbsize; i++){
             for(register short l = 0; l < bbsize; l++){
                          if(i == l)
                               matrix[i][l] = 1;
                          else
                               matrix[i][l] = 0;
             }
    }   


            vector<db> v1, v2, v3, v4;
            
            for(int l1 = 0; l1 < bbsize; l1++){
                for(int l2 = 0; l2 < bbsize; l2++){
                    if(l1 != l2){
                       v1.clear();
                       v2.clear();
                       v3.clear();
                       v4.clear();
            
                       for(long long n = 0; n < newPs.size(); n++){
                           if(atcg[(long long)newPs[n][l1] - 1] == 2 && atcg[(long long)newPs[n][l2] - 1] == 3){
                                                v1.push_back(it[(long long)newPs[n][l1] - 1][j + fcy5]);
                                                v2.push_back(it[(long long)newPs[n][l2] - 1][j + fcy5]);                    
                           }      
                       } 
                       for(long long n = 0; n < newPs.size(); n++){
                           if(atcg[(long long)newPs[n][l1] - 1] == 3 && atcg[(long long)newPs[n][l2] - 1] == 2){
                                                v3.push_back(it[(long long)newPs[n][l1] - 1][j + fcy5]);
                                                v4.push_back(it[(long long)newPs[n][l2] - 1][j + fcy5]);                    
                           }      
                       }               
                      LeastSquare ls1(v1,v2);
                      LeastSquare ls2(v4,v3);                                         
                      matrix[l1][l2] = ls1.getCoefficient();
                      matrix[l2][l1] = ls2.getCoefficient();  
                      
                    }
                }
            }  
        matrix = inversion::inv(matrix, bbsize);
        for(long long i = 0; i < position.size(); i++){
                 out[(long long)position[i][0] - 1][j + fcy5] = matrix[0][0] * it[(long long)position[i][0] - 1][j + fcy5];
                 for(short k = 1; k < bbsize; k++){
                    if(position[i][0] != position[i][k])  
                                      out[(long long)position[i][0] - 1][j + fcy5] += matrix[0][k] * it[(long long)position[i][k] - 1][j + fcy5];                
                 }     
        }   

        
    for(register short i = 0; i < bbsize; i++){
             for(register short l = 0; l < bbsize; l++){
                          if(i == l)
                               matrix[i][l] = 1;
                          else
                               matrix[i][l] = 0;
             }
    }  
    
            for(int l1 = 0; l1 < bbsize; l1++){
                for(int l2 = 0; l2 < bbsize; l2++){
                    if(l1 != l2){
                       v1.clear();
                       v2.clear();
                       v3.clear();
                       v4.clear(); 
                       
                       
                       for(long long n = 0; n < newPs.size(); n++){
                           if(atcg[(long long)newPs[n][l1] - 1] == 1 && atcg[(long long)newPs[n][l2] - 1] == 3){
                                                v1.push_back(it[(long long)newPs[n][l1] - 1][j + fcy3]);
                                                v2.push_back(it[(long long)newPs[n][l2] - 1][j + fcy3]);                    
                           }      
                       } 
                       for(long long n = 0; n < newPs.size(); n++){
                           if(atcg[(long long)newPs[n][l1] - 1] == 3 && atcg[(long long)newPs[n][l2] - 1] == 1){
                                                v3.push_back(it[(long long)newPs[n][l1] - 1][j + fcy3]);
                                                v4.push_back(it[(long long)newPs[n][l2] - 1][j + fcy3]);                    
                           }      
                       }                    
                      LeastSquare ls1(v1,v2);
                      LeastSquare ls2(v4,v3);                                         
                      matrix[l1][l2] = ls1.getCoefficient();
                      matrix[l2][l1] = ls2.getCoefficient();  
                      
                    }
                }
            }  
        matrix = inversion::inv(matrix, bbsize);
        for(long long i = 0; i < position.size(); i++){
                 out[(long long)position[i][0] - 1][j + fcy3] = matrix[0][0] * it[(long long)position[i][0] - 1][j + fcy3];
                 for(short k = 1; k < bbsize; k++){
                    if(position[i][0] != position[i][k])  
                                      out[(long long)position[i][0] - 1][j + fcy3] += matrix[0][k] * it[(long long)position[i][k] - 1][j + fcy3];                
                 }     
        }   
            
}
 
        its.setIntensity(out);
    
}
