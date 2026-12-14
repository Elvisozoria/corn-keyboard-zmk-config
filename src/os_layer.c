/*
 * Prende la capa Windows cuando el perfil Bluetooth activo es el de Windows (índice 1) y la apaga en los demás.
 * ZMK emite el evento al cambiar de perfil y cada vez que el perfil activo conecta o desconecta,
 * así que la capa vuelve sola después de dormir o reiniciar.
 * ponytail: perfil y capa fijos aquí; si algún día hay más sistemas, pasar a una tabla en el keymap.
 */

#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/keymap.h>

#define WINDOWS_PROFILE 1 /* 0 = Mac, 1 = Windows, 2 = iPad */
#define WINDOWS_LAYER 1   /* L_WIN en corne.keymap */

static int os_layer_listener(const zmk_event_t *eh) {
    const struct zmk_ble_active_profile_changed *ev = as_zmk_ble_active_profile_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }
    if (ev->index == WINDOWS_PROFILE) {
        zmk_keymap_layer_activate(WINDOWS_LAYER, false);
    } else {
        zmk_keymap_layer_deactivate(WINDOWS_LAYER, false);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(os_layer, os_layer_listener);
ZMK_SUBSCRIPTION(os_layer, zmk_ble_active_profile_changed);
