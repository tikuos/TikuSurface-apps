/*
 * Tiku Operating System v0.06
 * Simple. Persistent. Intelligent.
 * http://tiku-os.org
 *
 * Authors: Ambuj Varshney <ambuj@tiku-os.org>
 *
 * vfs_explorer.h - VFS Explorer application descriptor
 *
 * Declares the desktop entry for browsing the virtual file system and editing
 * writable nodes.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef SURFACE_VFS_EXPLORER_H
#define SURFACE_VFS_EXPLORER_H

/*---------------------------------------------------------------------------*/
/* INCLUDES                                                                  */
/*---------------------------------------------------------------------------*/

#include "tiku_app.h"

/** @brief Embedded VFS Explorer application descriptor. */
extern const tiku_app_descriptor_t surface_vfs_explorer_app;

#endif
