#pragma once

namespace lucky
{

/** A bar along the bottom of a plugin's view, as in Ableton Live's Info View: empty until you point at something,
    then that control's tooltip, with the name before the first ": " in bold ("Attack: how fast…"). It replaces
    floating tooltips, so a plugin using it has no juce::TooltipWindow; its controls just call setTooltip(). While a
    control is dragged it keeps showing that control. The plugin decides whether it shows (a ••• menu item). */
class InfoBar final : public juce::Component,
                      private juce::Timer
{
public:
    static constexpr int height = 28;
    static constexpr int refreshHz = 20;

    /** Shows the tooltips of watched and the components inside it. */
    explicit InfoBar (juce::Component& watchedComponent) : watched (watchedComponent)
    {
        setInterceptsMouseClicks (false, false);
    }

    /** The text shown now, for tests and snapshots; empty while nothing with a tooltip is pointed at. */
    const juce::String& getText() const noexcept { return text; }

    /** Shows text as if a control with that tooltip were pointed at (for snapshots). */
    void showText (const juce::String& newText)
    {
        if (text != newText)
        {
            text = newText;
            repaint();
        }
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (theme::topBar);
        g.setColour (theme::background);
        g.fillRect (getLocalBounds().removeFromTop (1));
        if (text.isEmpty())
            return;

        const auto split = text.indexOf (": ");
        const auto name = split > 0 ? text.substring (0, split) : juce::String();
        const auto rest = split > 0 ? text.substring (split + 2) : text;
        const auto description = rest.substring (0, 1).toUpperCase() + rest.substring (1);
        const auto nameFont = juce::Font (theme::labelFont (12.5f).withStyle ("Bold"));
        const auto bodyFont = juce::Font (juce::FontOptions (13.0f));

        juce::AttributedString line;
        line.setWordWrap (juce::AttributedString::none);
        if (name.isNotEmpty())
            line.append (name + "  ", nameFont, theme::text);
        line.append (description, bodyFont, theme::textDim);
        line.setJustification (juce::Justification::centredLeft);

        juce::TextLayout layout;
        const auto area = getLocalBounds().withTrimmedTop (1).reduced (16, 0).toFloat();
        layout.createLayout (line, 100000.0f);
        if (layout.getWidth() > area.getWidth())
        {
            // Too long for one line: keep the bold name whole and fit the description with an ellipsis.
            auto descriptionArea = area.toNearestInt();
            if (name.isNotEmpty())
            {
                const auto nameWidth = juce::GlyphArrangement::getStringWidthInt (nameFont, name + "  ");
                g.setFont (nameFont);
                g.setColour (theme::text);
                g.drawText (name, descriptionArea.removeFromLeft (nameWidth), juce::Justification::centredLeft, false);
            }
            g.setFont (bodyFont);
            g.setColour (theme::textDim);
            g.drawFittedText (description, descriptionArea, juce::Justification::centredLeft, 1, 0.85f);
            return;
        }
        layout.draw (g, area.withSizeKeepingCentre (area.getWidth(), layout.getHeight()).withX (area.getX()));
    }

    void visibilityChanged() override
    {
        if (isVisible())
            startTimerHz (refreshHz);
        else
        {
            stopTimer();
            showText ({});
        }
    }

private:
    void timerCallback() override
    {
        auto source = juce::Desktop::getInstance().getMainMouseSource();
        auto* under = source.getComponentUnderMouse();
        if (under == nullptr || (under != &watched && ! watched.isParentOf (under)))
        {
            showText ({});
            return;
        }
        for (auto* c = under; c != nullptr; c = c->getParentComponent())
        {
            if (auto* client = dynamic_cast<juce::TooltipClient*> (c))
                if (const auto tip = client->getTooltip(); tip.isNotEmpty())
                {
                    showText (tip);
                    return;
                }
            if (c == &watched)
                break;
        }
        showText ({});
    }

    juce::Component& watched;
    juce::String text;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InfoBar)
};

} // namespace lucky
