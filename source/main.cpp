

#include <juce_gui_basics/juce_gui_basics.h>

using namespace juce;

struct MainComponent final : Component
{
    MainComponent()
    {
    }

    auto paint(Graphics& g) -> void override
    {
        g.fillAll(Colours::black);
    }
};

struct App final : JUCEApplication
{
    struct Window final : DocumentWindow
    {
        Window(String title, Component* contentComponent, int width, int height)
            : DocumentWindow(title, Colours::black, allButtons)
        {
            setContentOwned(contentComponent, false);
            centreWithSize(width, height);
            setResizable(true, false);
            setUsingNativeTitleBar(true);
            setVisible(true);
        }

        auto closeButtonPressed() -> void override
        {
            JUCEApplication::quit();
        }
    };

    auto getApplicationName()       -> const String override { return "juce_app_template"; }
    auto getApplicationVersion()    -> const String override { return "0.1"; }

    auto initialise(const String&) -> void override
    {
        window = std::make_unique<Window>(getApplicationName(), new MainComponent, 1920, 1200);
    }

    auto shutdown() -> void override
    {
        window = nullptr;
    }

private:
    std::unique_ptr<Window> window;
};

START_JUCE_APPLICATION(App);
