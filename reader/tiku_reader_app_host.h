/*
 * Tiku Operating System v0.06
 * Simple. Persistent. Intelligent.
 * http://tiku-os.org
 *
 * Authors: Ambuj Varshney <ambuj@tiku-os.org>
 *
 * tiku_reader_app_host.h - Reader host interface
 *
 * Declares the callbacks used by the application descriptor to manage a viewer
 * window and dispatch file, menu and input events.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef TIKU_READER_APP_HOST_H_
#define TIKU_READER_APP_HOST_H_

/*---------------------------------------------------------------------------*/
/* INCLUDES                                                                  */
/*---------------------------------------------------------------------------*/

#include "tiku_app.h"
#include "tiku_reader_window.h"

/*---------------------------------------------------------------------------*/
/* FUNCTIONS                                                                 */
/*---------------------------------------------------------------------------*/

/**
 * @brief Start the viewer with its window, menus and Help page.
 * @param profile NULL selects TikuReader. A Help request then opens the
 *        requested page or supplied HTML. Other requests open documents.
 *        A profile supplies an application name, icon, welcome page, Help
 *        page and bookmarks for the document window.
 * @return Zero on success or -1 if window creation fails.
 */
int tiku_reader_app_start(void **state, const tiku_app_services_t *services,
                          const tiku_reader_profile_t *profile);
/** @brief Destroy the window, collect finished jobs and free the state. */
void tiku_reader_app_stop(void *state);
/** @brief Collect finished jobs and send the frame when it changed. */
void tiku_reader_app_tick(void *state, int64_t now);
/** @brief Hand a desktop event to the window.
 *  @return nonzero once the window is gone, which ends the app. */
int tiku_reader_app_event(void *state, uint32_t id, const tiku_event_t *ev);
/** @brief Run a menu command.
 *  @return nonzero once the window is gone, which ends the app. */
int tiku_reader_app_pick(void *state, uint32_t id, int command);
/** @brief Open the file the picker chose; NULL, a cancelled pick, does
 *         nothing. */
void tiku_reader_app_picked(void *state, uint32_t id, const char *path);
/** @brief The desktop closed window @p id. */
void tiku_reader_app_closed(void *state, uint32_t id);
#endif
