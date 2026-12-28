#include <cassert>
#include "comms/DInputBackend.hpp"
#include "modes/Melee20Button.hpp"
#include "modes/FgcMode.hpp"
#include "modes/ProjectM.hpp"

struct Pins : InputSource {
    InputState held;
    unsigned scans = 0;
    InputScanSpeed ScanSpeed() override { return InputScanSpeed::FAST; }
    void UpdateInputs(InputState& inputs) override {
        inputs = held;
        inputs.z = ++scans <= 3 || held.z;
    }
};

int main() {
    Pins pins;
    InputSource* sources[] = {&pins};
    DInputBackend usb(sources, 1, true);
    assert(pins.scans == 4 && reports == 4 && !sent.buttons[4]);
    auto* melee = new Melee20Button(socd::SOCD_2IP_NO_REAC);
    usb.SetGameMode(melee);
    auto poll = [&](int n) { while (n--) usb.SendReport(); };
    poll(120); // let the upstream timing detector settle
    assert(sent.x == 128 && sent.rt == 0);
    pins.held.right = true;
    poll(1);
    assert(sent.x < 239); // bypassing limitOutputs would jump directly to 240
    poll(30);
    assert(sent.x >= 239 && sent.x <= 241);
    pins.held.left = true;
    poll(30);
    assert(sent.x == 128);
    pins.held = {};
    pins.held.lightshield = true;
    poll(1);
    assert(sent.rt == 49 && !sent.buttons[5]);
    pins.held.r = true;
    poll(1);
    assert(sent.rt == 255 && sent.buttons[5]);
    pins.held = {};
    pins.held.z = true;
    usb.SetGameMode(new ProjectM(socd::SOCD_2IP_NO_REAC, {.true_z_press = true}));
    poll(1);
    assert(sent.buttons[4] && !sent.buttons[1] && sent.rt == 0);
    usb.SetGameMode(new FgcMode(socd::SOCD_NEUTRAL, socd::SOCD_NEUTRAL));
    poll(1);
    assert(sent.buttons[5] && sent.rt == 255);
}
