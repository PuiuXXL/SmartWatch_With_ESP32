#pragma once

#include <IDoomDisplay.h>
#include <Adafruit_GC9A01A.h>

class DoomDisplayAdapter : public IDoomDisplay {

private:

    Adafruit_GC9A01A& screen;

    uint16_t scaledRow[240];

    int outputRow = 0;

public:

    DoomDisplayAdapter(Adafruit_GC9A01A& tft)
        : screen(tft) {
    }


    bool begin() override {

        screen.begin();

        screen.fillScreen(GC9A01A_BLACK);

        return true;
    }


    void beginFrame() override {

        outputRow = 0;

        screen.startWrite();

        screen.setAddrWindow(0, 0, 240, 240);
    }


    void writeRow(int x, int y,
                  const uint16_t* rgb565,
                  int count) override {

        if (x != 0 || count != 320)
            return;

        if (outputRow >= 240)
            return;

        for (int i = 0; i < 240; i++) {

            int sourceX = (i * 320) / 240;

            scaledRow[i] = rgb565[sourceX];
        }

        while (outputRow < 240 &&
               (outputRow * 200) / 240 == y) {

            screen.writePixels(scaledRow, 240);

            outputRow++;
        }
    }


    void endFrame() override {

        screen.endWrite();
    }


    int width() const override {

        return 240;
    }


    int height() const override {

        return 240;
    }
};