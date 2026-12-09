#include <JuceHeader.h>
#include "../DSP/SpectralEngine.h"
class Processor final:public juce::AudioProcessor {
public:
 std::unique_ptr<wpe::SpectralEngine> engine=std::make_unique<wpe::SpectralEngine>();
 std::atomic<bool> resetRequested{false};std::atomic<float> inPeak{0},outPeak{0};
 juce::AudioProcessorValueTreeState state{*this,nullptr,"WPE",layout()};
 static juce::AudioProcessorValueTreeState::ParameterLayout layout(){juce::AudioProcessorValueTreeState::ParameterLayout l;
 l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"amount",1},"Reduction",0.f,100.f,35.f));
 for(auto id:{"enabled","adaptive","listen"})l.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{id,1},id,juce::String(id)!="listen"));return l;}
 Processor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)){setLatencySamples(wpe::SpectralEngine::N);}
 float v(const char* id){return state.getRawParameterValue(id)->load();}
 void prepareToPlay(double,int)override{engine->reset();}
 void releaseResources()override{}
 bool isBusesLayoutSupported(const BusesLayout& l)const override{return l.getMainInputChannelSet()==l.getMainOutputChannelSet()&&(l.getMainOutputChannelSet()==juce::AudioChannelSet::mono()||l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo());}
 void processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&)override{juce::ScopedNoDenormals n;if(resetRequested.exchange(false))engine->reset();float a=0;for(int c=0;c<b.getNumChannels();++c)a=std::max(a,b.getMagnitude(c,0,b.getNumSamples()));inPeak.store(a);bool on=v("enabled")>.5f;engine->process(b,on?v("amount")*.01f:0.f,on&&v("adaptive")>.5f,on&&v("listen")>.5f);a=0;for(int c=0;c<b.getNumChannels();++c)a=std::max(a,b.getMagnitude(c,0,b.getNumSamples()));outPeak.store(a);}
 const juce::String getName()const override{return "DISSONANCE WPE";}bool acceptsMidi()const override{return false;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}double getTailLengthSeconds()const override{return .05;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const juce::String getProgramName(int)override{return {};}void changeProgramName(int,const juce::String&)override{}
 bool hasEditor()const override{return true;}juce::AudioProcessorEditor* createEditor()override;
 void getStateInformation(juce::MemoryBlock& b)override{if(auto xml=state.copyState().createXml())copyXmlToBinary(*xml,b);}
 void setStateInformation(const void* data,int size)override{if(auto xml=getXmlFromBinary(data,size))if(xml->hasTagName(state.state.getType()))state.replaceState(juce::ValueTree::fromXml(*xml));}
};
#include "Editor.h"
juce::AudioProcessorEditor* Processor::createEditor(){return new Editor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Processor();}
