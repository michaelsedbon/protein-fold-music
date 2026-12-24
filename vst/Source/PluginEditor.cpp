#include "PluginEditor.h"
#include <algorithm>

// ---------------------------------------------------------------- structure

void StructureView::timerCallback()
{
    if (spin) yaw += 0.0045f;
    repaint();
}

void StructureView::mouseDown (const juce::MouseEvent&)
{
    startYaw = yaw; startPitch = pitch; spin = false;
}

void StructureView::mouseDrag (const juce::MouseEvent& e)
{
    yaw   = startYaw   + (float) e.getDistanceFromDragStartX() * 0.01f;
    pitch = juce::jlimit (-1.4f, 1.4f, startPitch + (float) e.getDistanceFromDragStartY() * 0.01f);
}

void StructureView::rebuildIfNeeded()
{
    const Protein* p = proc.currentProtein();
    if (p == cached || p == nullptr) return;
    cached = p;
    centred.assign (p->ca.begin(), p->ca.end());
    double cx = 0, cy = 0, cz = 0;
    for (int i = 0; i < p->n; ++i)
    {
        cx += centred[(size_t) i * 3]; cy += centred[(size_t) i * 3 + 1]; cz += centred[(size_t) i * 3 + 2];
    }
    cx /= p->n; cy /= p->n; cz /= p->n;
    radius = 1.0f;
    for (int i = 0; i < p->n; ++i)
    {
        centred[(size_t) i * 3]     -= (float) cx;
        centred[(size_t) i * 3 + 1] -= (float) cy;
        centred[(size_t) i * 3 + 2] -= (float) cz;
        radius = juce::jmax (radius, std::sqrt (centred[(size_t) i * 3] * centred[(size_t) i * 3]
                                              + centred[(size_t) i * 3 + 1] * centred[(size_t) i * 3 + 1]
                                              + centred[(size_t) i * 3 + 2] * centred[(size_t) i * 3 + 2]));
    }
}

void StructureView::paint (juce::Graphics& g)
{
    g.fillAll (PFM::back);
    g.setColour (PFM::line);
    g.drawRect (getLocalBounds(), 1);

    rebuildIfNeeded();
    const Protein* p = cached;
    if (p == nullptr || p->n < 3) return;

    const float cy_ = std::cos (pitch), sy_ = std::sin (pitch);
    const float cw = std::cos (yaw),    sw = std::sin (yaw);
    const auto area = getLocalBounds().reduced (26).toFloat();
    const float scale = juce::jmin (area.getWidth(), area.getHeight()) * 0.46f / radius;
    const float ox = area.getCentreX(), oy = area.getCentreY();

    std::vector<juce::Point<float>> pt ((size_t) p->n);
    std::vector<float> depth ((size_t) p->n);
    for (int i = 0; i < p->n; ++i)
    {
        const float x = centred[(size_t) i * 3], y = centred[(size_t) i * 3 + 1], z = centred[(size_t) i * 3 + 2];
        const float x1 =  x * cw + z * sw;
        const float z1 = -x * sw + z * cw;
        const float y1 =  y * cy_ - z1 * sy_;
        const float z2 =  y * sy_ + z1 * cy_;
        pt[(size_t) i] = { ox + x1 * scale, oy - y1 * scale };
        depth[(size_t) i] = z2;
    }

    const int now = proc.playingResidue();

    struct Seg { int i; float z; };
    std::vector<Seg> order;
    order.reserve ((size_t) p->n);
    for (int i = 0; i + 1 < p->n; ++i)
        order.push_back ({ i, (depth[(size_t) i] + depth[(size_t) (i + 1)]) * 0.5f });
    std::sort (order.begin(), order.end(), [] (const Seg& a, const Seg& b) { return a.z < b.z; });

    for (const auto& s : order)
    {
        const int i = s.i;
        const char ss = p->ss[(size_t) i];
        juce::Colour c = ss == 'H' ? PFM::helix : ss == 'E' ? PFM::strand : PFM::coil;
        if (p->plddt[(size_t) i] < 70.0f) c = PFM::dis;

        const float near = juce::jlimit (0.0f, 1.0f, (s.z / radius + 1.0f) * 0.5f);
        const float width = (ss == 'H' ? 5.0f : ss == 'E' ? 4.2f : 1.8f) * (0.55f + 0.65f * near);
        const float alpha = (i <= now || now < 0 ? 1.0f : 0.5f) * (0.40f + 0.60f * near);

        g.setColour (c.withAlpha (alpha));
        g.drawLine (juce::Line<float> (pt[(size_t) i], pt[(size_t) (i + 1)]), width);
    }

    if (now >= 0 && now < p->n)
    {
        const auto q = pt[(size_t) now];
        g.setColour (PFM::accent.withAlpha (0.85f));
        g.drawLine (1.0f, q.y, (float) getWidth() - 1.0f, q.y, 1.0f);
        g.drawLine (q.x, 1.0f, q.x, (float) getHeight() - 1.0f, 1.0f);
        g.setColour (PFM::accent);
        g.fillEllipse (q.x - 4.0f, q.y - 4.0f, 8.0f, 8.0f);
    }

    g.setFont (PfmLook::mono (10.5f));
    g.setColour (PFM::mute);
    g.drawText (juce::String (p->name).toUpperCase(), 12, 8, getWidth() - 24, 14,
                juce::Justification::topLeft, false);
    juce::String right = juce::String (p->n) + " AA";
    if (now >= 0 && now < p->n)
        right = "RES " + juce::String (now + 1) + " " + juce::String::charToString (p->seq[(size_t) now])
              + "   " + right;
    g.drawText (right, 12, 8, getWidth() - 24, 14, juce::Justification::topRight, false);

    g.setColour (proc.hostIsPlaying() ? PFM::accent : PFM::line);
    g.drawText (proc.hostIsPlaying() ? "FOLLOWING THE HOST" : "HOST STOPPED",
                12, getHeight() - 22, getWidth() - 24, 14, juce::Justification::bottomLeft, false);
    g.setColour (PFM::line);
    g.drawText (spin ? "DRAG TO TURN" : "DOUBLE CLICK TO SPIN",
                12, getHeight() - 22, getWidth() - 24, 14, juce::Justification::bottomRight, false);
}

// ---------------------------------------------------------------- sequence

void SequenceStrip::paint (juce::Graphics& g)
{
    g.fillAll (PFM::back);
    const Protein* p = proc.currentProtein();
    if (p == nullptr || p->n < 2) return;

    const float w = (float) getWidth(), h = (float) getHeight();
    const int now = proc.playingResidue();
    for (int i = 0; i < p->n; ++i)
    {
        const char ss = p->ss[(size_t) i];
        juce::Colour c = ss == 'H' ? PFM::helix : ss == 'E' ? PFM::strand : PFM::coil;
        if (p->plddt[(size_t) i] < 70.0f) c = PFM::dis;
        const float x = (float) i * w / (float) p->n;
        g.setColour (c.withAlpha (i <= now || now < 0 ? 0.95f : 0.4f));
        g.fillRect (x, 0.0f, juce::jmax (1.0f, w / (float) p->n - 0.4f), h);
    }
    if (now >= 0)
    {
        g.setColour (PFM::accent);
        g.fillRect ((float) now * w / (float) p->n, 0.0f, 1.6f, h);
    }
}

// ---------------------------------------------------------------- editor

ProteinFoldMusicEditor::ProteinFoldMusicEditor (ProteinFoldMusicProcessor& p)
    : AudioProcessorEditor (&p), proc (p), view (p), strip (p)
{
    setLookAndFeel (&look);
    addAndMakeVisible (view);
    addAndMakeVisible (strip);

    addSection ("01  Protein");
    addCombo ("protein", "Model");
    addSection ("02  Mapping");
    addCombo ("scale", "Scale");
    addCombo ("root", "Root");
    addCombo ("order", "Order amino acids by");
    addSlider ("cutoff", "Contact distance");
    addSlider ("separation", "Skip chain neighbours");
    addSlider ("voices", "Chord size");
    addSection ("03  Rules");
    addToggle ("rhythm", "Rhythm from structure");
    addToggle ("bass", "Bass on helices and strands");
    addToggle ("wander", "Disordered regions drift");
    addToggle ("drums", "Drums from the fold");
    addSlider ("density", "Drum density");
    addSection ("04  Loop");
    addToggle ("loopOn", "Loop a segment");
    addSlider ("loopStart", "Start");
    addSlider ("loopEnd", "End");
    addSection ("05  Out");
    addToggle ("sendMidi", "Send MIDI out");
    addToggle ("silent", "Mute the built-in synth");
    addSlider ("gain", "Output");

    setResizable (true, true);
    setResizeLimits (860, 560, 2200, 1400);
    setSize (1100, 700);
}

ProteinFoldMusicEditor::~ProteinFoldMusicEditor()
{
    setLookAndFeel (nullptr);
}

void ProteinFoldMusicEditor::addSection (const juce::String& title)
{
    auto* l = new juce::Label ({}, title.toUpperCase());
    l->setFont (PfmLook::mono (10.0f));
    l->setColour (juce::Label::textColourId, PFM::mute);
    sections.add (l); addAndMakeVisible (l);
    sectionAt.push_back ({ (int) rows.size(), l });
}

void ProteinFoldMusicEditor::addCombo (const juce::String& id, const juce::String& label)
{
    auto* box = new juce::ComboBox();
    if (auto* choice = dynamic_cast<juce::AudioParameterChoice*> (proc.apvts.getParameter (id)))
        box->addItemList (choice->choices, 1);
    owned.add (box); addAndMakeVisible (box);
    combos.add (new APVTS::ComboBoxAttachment (proc.apvts, id, *box));

    auto* name = new juce::Label ({}, label.toUpperCase());
    name->setFont (PfmLook::mono (10.0f));
    name->setColour (juce::Label::textColourId, PFM::mute);
    owned.add (name); addAndMakeVisible (name);
    rows.push_back ({ box, name, nullptr, false });
}

void ProteinFoldMusicEditor::addSlider (const juce::String& id, const juce::String& label)
{
    auto* sl = new juce::Slider (juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
    sl->setTextBoxStyle (juce::Slider::TextBoxRight, false, 58, 18);
    owned.add (sl); addAndMakeVisible (sl);
    sliders.add (new APVTS::SliderAttachment (proc.apvts, id, *sl));

    auto* name = new juce::Label ({}, label.toUpperCase());
    name->setFont (PfmLook::mono (10.0f));
    name->setColour (juce::Label::textColourId, PFM::mute);
    owned.add (name); addAndMakeVisible (name);
    rows.push_back ({ sl, name, nullptr, false });
}

void ProteinFoldMusicEditor::addToggle (const juce::String& id, const juce::String& label)
{
    auto* b = new juce::ToggleButton (label);
    owned.add (b); addAndMakeVisible (b);
    buttons.add (new APVTS::ButtonAttachment (proc.apvts, id, *b));
    rows.push_back ({ b, nullptr, nullptr, true });
}

void ProteinFoldMusicEditor::paint (juce::Graphics& g)
{
    g.fillAll (PFM::back);

    g.setColour (PFM::ink);
    g.setFont (PfmLook::mono (12.0f, true));
    g.drawText ("PROTEIN FOLD MUSIC", 18, 12, 420, 16, juce::Justification::centredLeft, false);

    g.setColour (PFM::mute);
    g.setFont (PfmLook::mono (10.0f));
    g.drawText ("THE FOLD IS THE SCORE   " + PFM::dot() + "   FOLLOWS YOUR HOST'S TRANSPORT",
                18, 30, 620, 14, juce::Justification::centredLeft, false);

    g.setColour (PFM::line);
    g.drawLine (0.0f, 52.0f, (float) getWidth(), 52.0f, 1.0f);

    for (const auto& s : sectionAt)
    {
        auto r = s.second->getBounds();
        g.setColour (PFM::line);
        g.drawLine ((float) r.getX(), (float) r.getBottom() + 1.0f,
                    (float) r.getRight(), (float) r.getBottom() + 1.0f, 1.0f);
    }
}

void ProteinFoldMusicEditor::resized()
{
    auto r = getLocalBounds();
    r.removeFromTop (54);

    auto left = r.removeFromLeft (juce::jmax (360, juce::roundToInt ((float) r.getWidth() * 0.54f)));
    left.reduce (12, 8);
    strip.setBounds (left.removeFromBottom (26));
    left.removeFromBottom (8);
    view.setBounds (left);

    auto panel = r.reduced (12, 8);
    size_t nextSection = 0;
    for (size_t i = 0; i < rows.size(); ++i)
    {
        while (nextSection < sectionAt.size() && sectionAt[nextSection].first == (int) i)
        {
            if (i > 0) panel.removeFromTop (10);
            sectionAt[nextSection].second->setBounds (panel.removeFromTop (13));
            panel.removeFromTop (6);
            ++nextSection;
        }
        auto& row = rows[i];
        if (row.toggle)
        {
            row.control->setBounds (panel.removeFromTop (20));
            panel.removeFromTop (3);
        }
        else
        {
            row.name->setBounds (panel.removeFromTop (12));
            row.control->setBounds (panel.removeFromTop (22));
            panel.removeFromTop (6);
        }
    }
}
