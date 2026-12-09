#pragma once
#include <JuceHeader.h>
#include "DereverbWPE.h"
#include <atomic>
namespace wpe {
struct SpectralEngine {
 static constexpr int N=2048,H=512,B=N/2+1;
 struct Channel {std::array<float,N> in{},out{};std::array<float,2*N> fft{};std::array<Predictor<>,B> pred{};};
 std::array<Channel,2> ch;std::array<float,N> win{};juce::dsp::FFT transform{11};int pos=0;
 std::array<std::atomic<float>,B> pre{},post{};
 SpectralEngine(){for(int i=0;i<N;++i)win[i]=std::sqrt(.5f-.5f*std::cos(juce::MathConstants<float>::twoPi*i/N));}
 void reset(){pos=0;for(auto& c:ch){c.in.fill(0);c.out.fill(0);c.fft.fill(0);for(auto& p:c.pred)p=Predictor<>{};}for(auto& v:pre)v.store(0);for(auto& v:post)v.store(0);}
 void process(juce::AudioBuffer<float>& b,float amount,bool adaptive,bool listen){
 for(int s=0;s<b.getNumSamples();++s){
 for(int k=0;k<b.getNumChannels();++k){auto& c=ch[k];float x=b.getSample(k,s);c.in[pos]=std::isfinite(x)?x:0.f;b.setSample(k,s,c.out[pos]);c.out[pos]=0;}
 pos=(pos+1)%N;if(pos%H)continue;
 for(int k=0;k<b.getNumChannels();++k){auto& c=ch[k];c.fft.fill(0);for(int i=0;i<N;++i)c.fft[i]=c.in[(pos+i)%N]*win[i];transform.performRealOnlyForwardTransform(c.fft.data(),true);
 for(int i=0;i<B;++i){std::complex<float> x{c.fft[2*i],c.fft[2*i+1]};auto y=c.pred[i].process(x,amount,adaptive);if(listen)y=x-y;if(k==0){pre[i].store(std::abs(x)/N,std::memory_order_relaxed);post[i].store(std::abs(y)/N,std::memory_order_relaxed);}c.fft[2*i]=y.real();c.fft[2*i+1]=y.imag();}
 c.fft[1]=c.fft[N+1]=0;transform.performRealOnlyInverseTransform(c.fft.data());for(int i=0;i<N;++i)c.out[(pos+i)%N]+=c.fft[i]*win[i]*.5f;
 }}
 }
};
}
