#pragma once
#include <array>
#include <complex>
#include <algorithm>
#include <cmath>
namespace wpe {
template<int K=10,int D=3> struct Predictor {
 using C=std::complex<float>;
 std::array<C,K+D> history{};
 std::array<C,K> g{};
 std::array<std::array<C,K>,K> p{};
 float power=1e-4f; int frames=0;
 Predictor(){for(int i=0;i<K;++i)p[i][i]=1.f;}
 C process(C x,float amount,bool adaptive=true){
 std::array<C,K> u{},v{};
 for(int i=0;i<K;++i)u[i]=history[D-1+i];
 C pred{};for(int i=0;i<K;++i)pred+=std::conj(g[i])*u[i];
 C e=x-pred;
 power=std::max(1e-6f,.95f*power+.05f*std::norm(e));
 if(adaptive&&frames>=K+D&&std::norm(x)>1e-10f){
 for(int i=0;i<K;++i)for(int j=0;j<K;++j)v[i]+=p[i][j]*u[j];
 float den=.99f*power;for(int i=0;i<K;++i)den+=(std::conj(u[i])*v[i]).real();
 if(std::isfinite(den)&&den>1e-9f){
 for(int i=0;i<K;++i)g[i]+=v[i]*std::conj(e)/den;
 for(int i=0;i<K;++i)for(int j=0;j<K;++j)p[i][j]=(p[i][j]-v[i]*std::conj(v[j])/den)/.99f;
 }}
 for(int i=K+D-1;i>0;--i)history[i]=history[i-1];history[0]=x;
 if(frames<K+D)++frames;
 if(!std::isfinite(std::abs(pred))){*this=Predictor{};return x;}
 float cap=.8f*std::abs(x);if(std::abs(pred)>cap)pred*=cap/std::max(1e-12f,std::abs(pred));
 return x-std::clamp(amount,0.f,1.f)*pred;
 }
};
}
