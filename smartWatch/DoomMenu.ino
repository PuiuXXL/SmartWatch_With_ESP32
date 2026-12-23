#include <doomkeys.h>

extern "C" {
    extern int key_menu_forward;
    extern int key_menu_confirm;
    extern int pagetic;

    void M_StartControlPanel(void);
}

void configureDoomMenu() {

    key_menu_forward = KEY_USE;
    key_menu_confirm = KEY_USE;

    M_StartControlPanel();
}

void preventDoomDemo() {
    pagetic = 2100;
}