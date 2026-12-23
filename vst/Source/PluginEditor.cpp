#include "PluginEditor.h"

namespace
{
    const juce::Colour kBack   { 0xff000000 };
    const juce::Colour kInk    { 0xffffffff };
    const juce::Colour kMute   { 0xff8c8c8c };
    const juce::Colour kLine   { 0xff2a2a2a };
    const juce::Colour kAccent { 0xffff2a1a };
    const juce::Colour kHelix  { 0xffffe600 };
    const juce::Colour kStrand { 0xff00d5ff };
    const juce::Colour kCoil   { 0xff8a8a8a };

    juce::Font mono (float h, bool bold = false)
    {
        return juce::Font (juce::FontOptions (juce::Font::getDefaultMonospacedFontName(), h,
                                              bold ? juce::Font::bold : juce::Font::plain));
    }
}

void StructureView::paint (juce::Graphics& g)
{
    g.fillAll (kBack);
    g.setColour (kLine);
    g.drawRect (getLocalBounds(), 1);

    const Protein* p = proc.currentProtein();
    if (p == nullptr || p->n < 2) return;

    float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f;
    for (int i = 0; i < p->n; ++i)
    {
        minX = juce::jmin (minX, p->ca[(size_t) i * 3]);
        maxX = juce::jmax (maxX, p->ca[(size_t) i * 3]);
        minY = juce::jmin (minY, p->ca[(size_t) i * 3 + 1]);
        maxY = juce::jmax (maxY, p->ca[(size_t) i * 3 + 1]);
    }
    const auto area = getLocalBounds().reduced (14).toFloat();
    const float sx = area.getWidth()  / juce::jmax (1.0f, maxX - minX);
    const float sy = area.getHeight() / juce::jmax (1.0f, maxY - minY);
    const float s  = juce::jmin (sx, sy);
    const float ox = area.getCentreX() - (minX + maxX) * 0.5f * s;
    const float oy = area.getCentreY() + (minY + maxY) * 0.5f * s;
    auto at = [&] (int i) { return juce::Point<float> (ox + p->ca[(size_t) i * 3] * s,
                                                       oy - p->ca[(size_t) i * 3 + 1] * s); };

    const int now = proc.playingResidue();
    for (int i = 0; i + 1 < p->n; ++i)
    {
        const char ss = p->ss[(size_t) i];
        juce::Colour c = ss == 'H' ? kHelix : ss == 'E' ? kStrand : kCoil;
        if (p->plddt[(size_t) i] < 70.0f) c = juce::Colour (0xffff3bd4);
        g.setColour (c.withAlpha (i <= now ? 1.0f : 0.45f));
        g.drawLine (juce::Line<float> (at (i), at (i + 1)), ss == 'C' ? 1.4f : 2.6f);
    }
    if (now >= 0 && now < p->n)
    {
        const auto q = at (now);
        g.setColour (kAccent);
        g.drawLine (0.0f, q.y, (float) getWidth(), q.y, 1.0f);
        g.drawLine (q.x, 0.0f, q.x, (float) getHeight(), 1.0f);
        g.fillEllipse (q.x - 3.5f, q.y - 3.5f, 7.0f, 7.0f);
    }

    g.setFont (mono (11.0f));
    g.setColour (kMute);
    juce::String info = juce::String (p->name) + "   " + juce::String (p->n) + " AA";
    if (now >= 0 && now < p->n)
        info += "   RES " + juce::String (now + 1) + " " + juce::String::charToString (p->seq[(size_t) now]);
    g.drawText (info.toUpperCase(), getLocalBounds().reduced (10, 6), juce::Justification::topLeft);
    g.setColour (proc.hostIsPlaying() ? kAccent : kLine);
    g.drawText (proc.hostIsPlaying() ? "FOLLOWING THE HOST" : "HOST STOPPED",
                getLocalBounds().reduced (10, 6), juce::Justification::topRight);
}

ProteinFoldMusicEditor::ProteinFoldMusicEditor (ProteinFoldMusicProcessor& p)
    : AudioProcessorEditor (&p), proc (p), view (p)
{
    addAndMakeVisible (view);

    addCombo ("protein", "Protein");
    addCombo ("scale", "Scale");
    addCombo ("root", "Root");
    addCombo ("order", "Order amino acids by");
    addSlider ("cutoff", "Contact distance");
    addSlider ("separation", "Skip chain neighbours");
    addSlider ("voices", "Chord size");
    addSlider ("gain", "Output");
    addToggle ("rhythm", "Rhythm from structure");
    addToggle ("bass", "Bass on helices and strands");
    addToggle ("wander", "Disordered regions drift");
    addToggle ("drums", "Drums from the fold");
    addToggle ("loopOn", "Loop a segment");
    addSlider ("loopStart", "Loop start");
    addSlider ("loopEnd", "Loop end");
    addToggle ("sendMidi", "Send MIDI out");
    addToggle ("silent", "Mute the built-in synth");

    setResizable (true, true);
    setResizeLimits (720, 520, 1600, 1100);
    setSize (900, 620);
}

void ProteinFoldMusicEditor::addCombo (const juce::String& id, const juce::String& label)
{
    auto* box = new juce::ComboBox();
    if (auto* choice = dynamic_cast<juce::AudioParameterChoice*> (proc.apvts.getParameter (id)))
        box->addItemList (choice->choices, 1);
    box->setColour (juce::ComboBox::backgroundColourId, kBack);
    box->setColour (juce::ComboBox::outlineColourId, kLine);
    box->setColour (juce::ComboBox::textColourId, kInk);
    controls.add (box); addAndMakeVisible (box);
    comboAttachments.add (new APVTS::ComboBoxAttachment (proc.apvts, id, *box));
    auto* l = new juce::Label ({}, label.toUpperCase());
    l->setFont (mono (10.5f)); l->setColour (juce::Label::textColourId, kMute);
    labels.add (l); addAndMakeVisible (l);
}

void ProteinFoldMusicEditor::addSlider (const juce::String& id, const juce::String& label)
{
    auto* sl = new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    sl->setTextBoxStyle (juce::Slider::TextBoxRight, false, 64, 20);
    sl->setColour (juce::Slider::backgroundColourId, kLine);
    sl->setColour (juce::Slider::trackColourId, kInk);
    sl->setColour (juce::Slider::thumbColourId, kInk);
    sl->setColour (juce::Slider::textBoxTextColourId, kInk);
    sl->setColour (juce::Slider::textBoxOutlineColourId, kLine);
    controls.add (sl); addAndMakeVisible (sl);
    sliderAttachments.add (new APVTS::SliderAttachment (proc.apvts, id, *sl));
    auto* l = new juce::Label ({}, label.toUpperCase());
    l->setFont (mono (10.5f)); l->setColour (juce::Label::textColourId, kMute);
    labels.add (l); addAndMakeVisible (l);
}

void ProteinFoldMusicEditor::addToggle (const juce::String& id, const juce::String& label)
{
    auto* b = new juce::ToggleButton (label);
    b->setColour (juce::ToggleButton::textColourId, kInk);
    b->setColour (juce::ToggleButton::tickColourId, kInk);
    b->setColour (juce::ToggleButton::tickDisabledColourId, kLine);
    controls.add (b); addAndMakeVisible (b);
    buttonAttachments.add (new APVTS::ButtonAttachment (proc.apvts, id, *b));
    auto* l = new juce::Label ({}, {});
    labels.add (l); addAndMakeVisible (l);
}

void ProteinFoldMusicEditor::paint (juce::Graphics& g)
{
    g.fillAll (kBack);
    g.setColour (kInk);
    g.setFont (mono (12.0f, true));
    g.drawText ("PROTEIN FOLD MUSIC", 16, 10, 400, 18, juce::Justification::centredLeft);
    g.setColour (kMute);
    g.setFont (mono (10.5f));
    g.drawText ("THE FOLD IS THE SCORE  \xc2\xb7  FOLLOWS YOUR HOST'S TRANSPORT",
                16, 28, 600, 16, juce::Justification::centredLeft);
    g.setColour (kLine);
    g.drawLine (0.0f, 50.0f, (float) getWidth(), 50.0f, 1.0f);
}

void ProteinFoldMusicEditor::resized()
{
    auto r = getLocalBounds();
    r.removeFromTop (52);
    auto left = r.removeFromLeft (juce::jmax (320, r.getWidth() / 2));
    view.setBounds (left.reduced (10));

    auto panel = r.reduced (10, 6);
    const int rowH = 22, gap = 4;
    for (int i = 0; i < controls.size(); ++i)
    {
        auto* c = controls[i];
        auto* l = labels[i];
        if (dynamic_cast<juce::ToggleButton*> (c) != nullptr)
        {
            l->setBounds (0, 0, 0, 0);
            c->setBounds (panel.removeFromTop (rowH));
        }
        else
        {
            auto row = panel.removeFromTop (rowH + 13);
            l->setBounds (row.removeFromTop (12));
            c->setBounds (row);
        }
        panel.removeFromTop (gap);
    }
}
