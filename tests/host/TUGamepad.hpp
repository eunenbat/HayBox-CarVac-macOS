#pragma once
#include "stdlib.hpp"

struct UsbFixture {
    bool attached = true;
    bool mounted() { return attached; }
    void detach() { attached = false; }
    void attach() { attached = true; }
    void setProductDescriptor(const char*) {}
};
inline UsbFixture TinyUSBDevice;
inline auto& USBDevice = TinyUSBDevice;

struct Report {
    uint8_t x = 128, y = 128, lt = 0, rt = 0;
    bool buttons[16] = {};
};
inline Report sent;
inline unsigned reports = 0;

struct TUGamepad {
    Report state;
    static void registerDescriptor() {}
    void begin() {}
    void resetInputs() { state = {}; }
    bool ready() { return USBDevice.mounted(); }
    void setButton(int index, bool pressed) { state.buttons[index] = pressed; }
    void leftXAxis(uint8_t x) { state.x = x; }
    void leftYAxis(uint8_t y) { state.y = y; }
    void rightXAxis(uint8_t) {}
    void rightYAxis(uint8_t) {}
    void triggerLAnalog(uint8_t v) { state.lt = v; }
    void triggerRAnalog(uint8_t v) { state.rt = v; }
    void hatSwitch(bool, bool, bool, bool) {}
    void sendState() { sent = state; ++reports; }
};
