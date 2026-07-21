#define STBTT_assert(x) ((void)0)
#define TESLA_INIT_IMPL
#include <tesla.hpp>

namespace {

constexpr auto OVERLAY_TITLE   = "Quick Power";
constexpr auto OVERLAY_VERSION = "v1.0.0";

// -------------------------------------------------------------------
// Confirmation Gui — shown when the user picks Reboot or Shutdown
// -------------------------------------------------------------------

class ConfirmGui : public tsl::Gui {
public:
    ConfirmGui(const char *title, const char *action)
        : m_title(title), m_action(action) {}

    virtual tsl::elm::Element *createUI() override {
        auto frame = new tsl::elm::OverlayFrame(OVERLAY_TITLE, OVERLAY_VERSION);
        auto list  = new tsl::elm::List();

        list->addItem(new tsl::elm::CategoryHeader("Are you sure?"));

        auto *yesItem = new tsl::elm::ListItem(m_title);
        yesItem->setClickListener([this](u64 keys) -> bool {
            if (keys & HidNpadButton_A) {
                if (m_action && m_action[0] == 'r')
                    bpcRebootSystem();
                else if (m_action)
                    bpcShutdownSystem();
                return true;
            }
            return false;
        });
        list->addItem(yesItem);

        auto *noItem = new tsl::elm::ListItem("  No, Go Back");
        noItem->setClickListener([](u64 keys) -> bool {
            if (keys & HidNpadButton_A) {
                tsl::goBack();
                return true;
            }
            return false;
        });
        list->addItem(noItem);

        frame->setContent(list);
        return frame;
    }

    virtual void update() override {}

    virtual bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos,
                             HidAnalogStickState leftStick, HidAnalogStickState rightStick) override {
        if (keysDown & HidNpadButton_B) {
            tsl::goBack();
            return true;
        }
        return false;
    }

private:
    const char *m_title;
    const char *m_action;
};

// -------------------------------------------------------------------
// Main Gui — the first screen the user sees
// -------------------------------------------------------------------

class MainGui : public tsl::Gui {
public:
    virtual tsl::elm::Element *createUI() override {
        auto frame = new tsl::elm::OverlayFrame(OVERLAY_TITLE, OVERLAY_VERSION);
        auto list  = new tsl::elm::List();

        auto *rebootItem = new tsl::elm::ListItem("Reboot");
        rebootItem->setClickListener([this](u64 keys) -> bool {
            if (keys & HidNpadButton_A) {
                tsl::changeTo<ConfirmGui>("  Yes, Reboot", "reboot");
                return true;
            }
            return false;
        });
        list->addItem(rebootItem);

        auto *shutdownItem = new tsl::elm::ListItem("Shutdown");
        shutdownItem->setClickListener([this](u64 keys) -> bool {
            if (keys & HidNpadButton_A) {
                tsl::changeTo<ConfirmGui>("  Yes, Shutdown", "shutdown");
                return true;
            }
            return false;
        });
        list->addItem(shutdownItem);

        frame->setContent(list);
        return frame;
    }

    virtual void update() override {}

    virtual bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos,
                             HidAnalogStickState leftStick, HidAnalogStickState rightStick) override {
        return false;
    }
};

// -------------------------------------------------------------------
// Overlay entry point
// -------------------------------------------------------------------

class OverlayPower : public tsl::Overlay {
public:
    virtual void initServices() override {
        // bpc may already be initialized by Tesla's process on newer
        // Atmosphere; don't crash if init fails — the calls will just
        // return an error result, which is harmless.
        if (R_FAILED(bpcInitialize()))
            return;
        m_bpcInitialized = true;
    }

    virtual void exitServices() override {
        if (m_bpcInitialized)
            bpcExit();
    }

    virtual void onShow() override {}
    virtual void onHide() override {}

    virtual std::unique_ptr<tsl::Gui> loadInitialGui() override {
        return initially<MainGui>();
    }

private:
    bool m_bpcInitialized = false;
};

} // anonymous namespace

int main(int argc, char **argv) {
    return tsl::loop<OverlayPower>(argc, argv);
}