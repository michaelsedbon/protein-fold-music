#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Black room, white data, one red line: the same rules as the web app.
namespace PFM
{
    const juce::Colour back   { 0xff000000 };
    const juce::Colour panel  { 0xff0b0b0b };
    const juce::Colour ink    { 0xffffffff };
    const juce::Colour mute   { 0xff8c8c8c };
    const juce::Colour line   { 0xff2a2a2a };
    const juce::Colour accent { 0xffff2a1a };
    const juce::Colour helix  { 0xffffe600 };
    const juce::Colour strand { 0xff00d5ff };
    const juce::Colour coil   { 0xff8a8a8a };
    const juce::Colour dis    { 0xffff3bd4};

    inline juce::String dot() { return juce::String::charToString ((juce::juce_wchar) 0x00B7); }
}

class PfmLook : public juce::LookAndFeel_V4
{
public:
    PfmLook()
    {
        setColour (juce::ResizableWindow::backgroundColourId, PFM::back);
        setColour (juce::Label::textColourId, PFM::ink);
        setColour (juce::ComboBox::backgroundColourId, PFM::back);
        setColour (juce::ComboBox::outlineColourId, PFM::line);
        setColour (juce::ComboBox::textColourId, PFM::ink);
        setColour (juce::ComboBox::arrowColourId, PFM::mute);
        setColour (juce::PopupMenu::backgroundColourId, PFM::back);
        setColour (juce::PopupMenu::textColourId, PFM::ink);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, PFM::ink);
        setColour (juce::PopupMenu::highlightedTextColourId, PFM::back);
        setColour (juce::Slider::textBoxTextColourId, PFM::ink);
        setColour (juce::Slider::textBoxBackgroundColourId, PFM::back);
        setColour (juce::Slider::textBoxOutlineColourId, PFM::line);
        setColour (juce::Slider::textBoxHighlightColourId, PFM::line);
        setColour (juce::ToggleButton::textColourId, PFM::ink);
        setColour (juce::TextButton::buttonColourId, PFM::back);
        setColour (juce::TextButton::textColourOffId, PFM::ink);
        setColour (juce::CaretComponent::caretColourId, PFM::accent);
    }

    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override
    {
        if (monoFace == nullptr)
            monoFace = juce::Font (juce::FontOptions (juce::Font::getDefaultMonospacedFontName(), 12.0f,
                                                      juce::Font::plain)).getTypefacePtr();
        return monoFace;
    }

    juce::Font getLabelFont (juce::Label&) override        { return mono (11.5f); }
    juce::Font getComboBoxFont (juce::ComboBox&) override  { return mono (12.0f); }
    juce::Font getPopupMenuFont() override                 { return mono (12.0f); }

    static juce::Font mono (float h, bool bold = false)
    {
        return juce::Font (juce::FontOptions (juce::Font::getDefaultMonospacedFontName(), h,
                                              bold ? juce::Font::bold : juce::Font::plain));
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox& box) override
    {
        g.setColour (PFM::back);
        g.fillRect (0, 0, width, height);
        g.setColour (box.hasKeyboardFocus (false) ? PFM::ink : PFM::line);
        g.drawRect (0, 0, width, height, 1);
        juce::Path p;
        const float cx = (float) width - 14.0f, cy = (float) height * 0.5f;
        p.startNewSubPath (cx - 4.0f, cy - 2.0f);
        p.lineTo (cx, cy + 2.5f);
        p.lineTo (cx + 4.0f, cy - 2.0f);
        g.setColour (PFM::mute);
        g.strokePath (p, juce::PathStrokeType (1.2f));
    }

    void positionComboBoxText (juce::ComboBox& box, juce::Label& label) override
    {
        label.setBounds (7, 0, box.getWidth() - 26, box.getHeight());
        label.setFont (mono (12.0f));
    }

    void drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float, float, juce::Slider::SliderStyle,
                           juce::Slider& s) override
    {
        const float cy = (float) y + (float) height * 0.5f;
        g.setColour (PFM::line);
        g.fillRect ((float) x, cy - 0.5f, (float) width, 1.0f);
        g.setColour (PFM::ink);
        g.fillRect ((float) x, cy - 0.5f, juce::jmax (0.0f, sliderPos - (float) x), 1.0f);
        g.setColour (s.isMouseOverOrDragging() ? PFM::accent : PFM::ink);
        g.fillRect (sliderPos - 1.0f, cy - 7.0f, 2.0f, 14.0f);
    }

    void drawTickBox (juce::Graphics& g, juce::Component&, float x, float y, float w, float h,
                      bool ticked, bool, bool over, bool) override
    {
        const float s = 13.0f;
        juce::Rectangle<float> box (x + 1.0f, y + (h - s) * 0.5f, s, s);
        g.setColour (over ? PFM::ink : PFM::line);
        g.drawRect (box, 1.0f);
        if (ticked)
        {
            g.setColour (PFM::ink);
            g.fillRect (box.reduced (3.0f));
        }
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&,
                               bool over, bool down) override
    {
        auto r = b.getLocalBounds().toFloat();
        g.setColour (down ? PFM::ink : PFM::back);
        g.fillRect (r);
        g.setColour (over || down ? PFM::ink : PFM::line);
        g.drawRect (r, 1.0f);
    }

    void drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool down) override
    {
        g.setFont (mono (11.0f));
        g.setColour (down ? PFM::back : PFM::ink);
        g.drawText (b.getButtonText().toUpperCase(), b.getLocalBounds(), juce::Justification::centred, false);
    }

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool over, bool down) override
    {
        drawTickBox (g, b, 0.0f, 0.0f, 16.0f, (float) b.getHeight(),
                     b.getToggleState(), b.isEnabled(), over, down);
        g.setColour (PFM::ink);
        g.setFont (mono (11.5f));
        g.drawText (b.getButtonText(), 24, 0, b.getWidth() - 24, b.getHeight(),
                    juce::Justification::centredLeft, false);
    }

    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override
    {
        g.fillAll (PFM::back);
        g.setColour (PFM::line);
        g.drawRect (0, 0, width, height, 1);
    }

private:
    juce::Typeface::Ptr monoFace;
};
