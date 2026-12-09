#include "../Source/DSP/DereverbWPE.h"
#include <iostream>
int main(){wpe::Predictor<> p; for(int i=0;i<10000;++i){std::complex<float> x{std::sin(i*.1f),std::cos(i*.1f)};if(p.process(x,0)!=x)return 1;} for(int i=0;i<10000;++i)if(!std::isfinite(std::abs(p.process({0,0},1))))return 2;std::cout<<"Smoke tests passed\n";}
