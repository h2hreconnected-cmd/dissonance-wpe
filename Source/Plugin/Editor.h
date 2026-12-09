#pragma once
class Editor final:public juce::AudioProcessorEditor,private juce::Timer {
 Processor& p;juce::LookAndFeel_V4 theme;juce::Slider amount;juce::TextButton enabled{"DE-REVERB"},adaptive{"ADAPTIVE"},listen{"LISTEN"},reset{"RESET"},about{"ABOUT"};
 using BA=juce::AudioProcessorValueTreeState::ButtonAttachment;using SA=juce::AudioProcessorValueTreeState::SliderAttachment;
 std::unique_ptr<SA> a;std::unique_ptr<BA> e,ad,l;std::unique_ptr<juce::Drawable> logo;
public:
 Editor(Processor& proc):AudioProcessorEditor(proc),p(proc){
 theme.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff242424));theme.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff555555));theme.setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xffbbbbbb));setLookAndFeel(&theme);
 for(auto* b:{&enabled,&adaptive,&listen,&reset,&about})addAndMakeVisible(*b);
 for(auto* b:{&enabled,&adaptive,&listen})b->setClickingTogglesState(true);
 addAndMakeVisible(amount);amount.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);amount.setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,25);amount.setTextValueSuffix(" %");
 a=std::make_unique<SA>(p.state,"amount",amount);e=std::make_unique<BA>(p.state,"enabled",enabled);ad=std::make_unique<BA>(p.state,"adaptive",adaptive);l=std::make_unique<BA>(p.state,"listen",listen);
 reset.onClick=[this]{p.resetRequested.store(true);};about.onClick=[] {juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,"DISSONANCE WPE","ALPHA 0.1 / BLACK EDITION\nExperimental recursive WPE\n© 2026 РАЗНОГЛАСИЯ");};
 logo=juce::Drawable::createFromImageData(BinaryData::Signature_svg,BinaryData::Signature_svgSize);setSize(760,420);startTimerHz(30);}
 ~Editor()override{stopTimer();setLookAndFeel(nullptr);}
 void resized()override{about.setBounds(675,12,70,30);enabled.setBounds(510,76,220,30);amount.setBounds(555,115,130,140);adaptive.setBounds(510,264,220,32);listen.setBounds(510,306,105,32);reset.setBounds(625,306,105,32);}
 void timerCallback()override{repaint();}
 void paint(juce::Graphics& g)override{g.fillAll(juce::Colour(0xff101010));if(logo)logo->drawWithin(g,{15,8,40,40},juce::RectanglePlacement::centred,1.f);
 g.setColour(juce::Colours::white);g.setFont(22.f);g.drawText("DISSONANCE",62,8,350,28,juce::Justification::centredLeft);g.setFont(12.f);g.drawText("WPE / BLACK EDITION",63,35,350,18,juce::Justification::centredLeft);
 g.setColour(juce::Colour(0xff181818));g.fillRoundedRectangle(498,62,246,290,5);g.setColour(juce::Colour(0xff080808));g.fillRoundedRectangle(16,62,470,290,5);
 juce::Rectangle<float> r{45,82,425,240};g.setFont(10.f);for(int db=0;db>=-72;db-=12){float y=r.getY()-db/72.f*r.getHeight();g.setColour(juce::Colour(0xff292929));g.drawHorizontalLine(int(y),r.getX(),r.getRight());g.setColour(juce::Colours::grey);g.drawText(juce::String(db),16,int(y)-7,26,14,juce::Justification::centredRight);}
 for(int n=0;n<2;++n){juce::Path path;for(int i=0;i<425;++i){float f=20.f*std::pow(1000.f,i/424.f);int bin=juce::jlimit(0,1024,int(f*2048/std::max(1.0,p.getSampleRate())));float v=(n?p.engine->post[bin]:p.engine->pre[bin]).load();float db=juce::Decibels::gainToDecibels(v,-72.f);float y=r.getY()+juce::jlimit(0.f,1.f,-db/72.f)*r.getHeight();if(i==0)path.startNewSubPath(r.getX(),y);else path.lineTo(r.getX()+i,y);}g.setColour(juce::Colour(n?0xffc5a36d:0xff888888));g.strokePath(path,juce::PathStrokeType(1.2f));}
 g.setColour(juce::Colours::grey);g.drawText("INPUT / OUTPUT   •   20 Hz – 20 kHz",45,328,425,18,juce::Justification::centred);
 for(int i=0;i<2;++i){int x=20+i*255;g.setColour(juce::Colours::grey);g.drawText(i?"OUT":"IN",x,367,28,18,juce::Justification::centredLeft);g.setColour(juce::Colour(0xff292929));g.fillRect(x+30,373,210,7);float v=(i?p.outPeak:p.inPeak).load();g.setColour(juce::Colour(0xffa5c4af));g.fillRect(x+30,373,int(210*juce::jlimit(0.f,1.f,(juce::Decibels::gainToDecibels(v,-60.f)+60)/60)),7);}
 g.setColour(juce::Colours::grey);g.drawText("ALPHA 0.1 / EXPERIMENTAL",20,393,720,20,juce::Justification::centredLeft);}
};
