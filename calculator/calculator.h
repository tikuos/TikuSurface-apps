/*
 * Tiku Operating System v0.06
 * Simple. Persistent. Intelligent.
 * http://tiku-os.org
 *
 * Authors: Ambuj Varshney <ambuj@tiku-os.org>
 *
 * calculator.h - Calculator application descriptor
 *
 * Declares the entry that the desktop uses to open Calculator in its
 * workspace.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef SURFACE_DESKTOP_CALCULATOR_H_
#define SURFACE_DESKTOP_CALCULATOR_H_

/*---------------------------------------------------------------------------*/
/* INCLUDES                                                                  */
/*---------------------------------------------------------------------------*/

#include "tiku_app.h"

/** @brief Embedded Calculator descriptor (Basic and Scientific modes). */
extern const tiku_app_descriptor_t surface_calculator_app;

#endif
