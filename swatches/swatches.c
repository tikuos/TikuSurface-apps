/*
 * Tiku Operating System v0.06
 * Simple. Persistent. Intelligent.
 * http://tiku-os.org
 *
 * Authors: Ambuj Varshney <ambuj@tiku-os.org>
 *
 * swatches.c - Palette resource example
 *
 * Loads colour samples from the application package and displays them in a
 * window using the board SDK.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*---------------------------------------------------------------------------*/
/* INCLUDES                                                                  */
/*---------------------------------------------------------------------------*/

#include "tiku_app.h"
#include "tiku_app_asset.h"
#include "tiku_gfx.h"
#include "tiku_ui.h"

/*---------------------------------------------------------------------------*/
/* STATIC DATA                                                               */
/*---------------------------------------------------------------------------*/

static const char id[] = "org.tikuos.swatches";
static struct {
    const tiku_app_services_t *services;
    uint32_t window, color;
    tiku_surface_t *frame;   /**< Owned by the application on frame-based hosts */
    unsigned selected;
} view;

/*---------------------------------------------------------------------------*/
/* PALETTE AND DRAWING                                                       */
/*---------------------------------------------------------------------------*/

/** @brief Read the selected RGB triplet from the packaged palette. */
static int palette(void)
{
    uint8_t colors[6];
    size_t length;
    if (tiku_app_asset_read(id, "palette.rgb", colors, sizeof colors, &length) ||
        length != sizeof colors) return -1;
    const uint8_t *p = colors + 3 * view.selected;
    view.color = TIKU_RGB(p[0], p[1], p[2]);
    return 0;
}

/** @brief Fill the window with the selected colour and draw the button. */
static void paint(void *ctx, uint32_t window, tiku_surface_t *surface)
{
    (void)ctx;
    (void)window;
    tiku_fill(surface, (tiku_rect_t){0, 0, surface->w, surface->h}, view.color);
    tiku_ui_button(surface, (tiku_rect_t){8, 8, 110, 28}, "Next colour", 0);
}

/** @brief Request a host repaint or submit the locally painted frame. */
static int repaint(void)
{
    if (!view.frame) {
        view.services->redraw(view.services->ctx, view.window);
        return 0;
    }
    paint(&view, view.window, view.frame);
    return view.services->frame(view.services->ctx, view.window, view.frame->px,
                                view.frame->w, view.frame->h);
}

/*---------------------------------------------------------------------------*/
/* WINDOW LIFETIME AND INPUT                                                 */
/*---------------------------------------------------------------------------*/

/** @brief Release the frame allocated for hosts that accept pixel buffers. */
static void stop(void *state)
{
    (void)state;
    tiku_surface_free(view.frame);
    view.frame = NULL;
}

/** @brief Open the palette window and return its state on success. */
static int start(void **state, const tiku_app_services_t *services)
{
    if (palette()) return -1;
    view.services = services;
    const char *title = "Swatches";
    if (services->open_drawn && services->redraw) {
        view.window = services->open_drawn(services->ctx, title, 240, 150, paint, &view);
        if (!view.window) return -1;
    } else {
        if (!services->open || !services->frame) return -1;
        view.frame = tiku_surface_new(240, 150, 0);
        if (!view.frame) return -1;
        view.window = services->open(services->ctx, title, 240, 150);
        if (!view.window || repaint()) {
            stop(NULL);
            return -1;
        }
    }
    if (services->sizeable) services->sizeable(services->ctx, view.window);
    *state = &view;
    return 0;
}

/** @brief Select the next colour or handle a change to the window. */
static int event(void *state, const tiku_event_t *ev)
{
    (void)state;
    if (ev->type == TIKU_EVENT_CLOSE ||
        (ev->type == TIKU_EVENT_KEY_DOWN && (ev->modifiers & TIKU_MOD_CMD) &&
         (ev->key == 'w' || ev->key == 'q'))) return 1;
    if (view.frame && ev->type == TIKU_EVENT_RESIZE) {
        if (ev->width == view.frame->w && ev->height == view.frame->h) return 0;
        tiku_surface_t *next = tiku_surface_new(ev->width, ev->height, 0);
        if (!next) return 0;
        tiku_surface_free(view.frame);
        view.frame = next;
        (void)repaint();
    }
    if ((ev->type == TIKU_EVENT_POINTER_DOWN && ev->x >= 8 && ev->x < 118 &&
         ev->y >= 8 && ev->y < 36) || (ev->type == TIKU_EVENT_KEY_DOWN && ev->key == ' ')) {
        view.selected ^= 1;
        if (palette()) return 1;
        (void)repaint();
    }
    return 0;
}

/*---------------------------------------------------------------------------*/
/* APPLICATION DESCRIPTOR                                                    */
/*---------------------------------------------------------------------------*/

static const tiku_app_descriptor_t app = {.id=id, .name="Swatches", .start=start, .stop=stop, .event=event};
const tiku_app_export_t tiku_app_v1 = {TIKU_APP_ABI, sizeof app, &app};
