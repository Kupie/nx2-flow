// SPDX-License-Identifier: GPL-2.0-or-later

// The menu drawn by the console's GPU (OpenGL ES through EGL, linked in: Mesa over OunceVK), on the console only. The backdrop,
// the covers and the cases are drawn by the GPU (ui_views.h's GpuSink); the canvas draws the rest (text, buttons, dialogs) as a
// see-through layer that is laid over them each frame. When the GPU can't be started the menu draws in software, as it always
// did (main_switch.cpp).
#pragma once

#include <string>

#include "ui_canvas.h"

namespace Gpu {

/// EGL and the shaders. False, with `why`, when the GPU can't be used: then nothing of it is left started.
bool Start(std::string& why);
/// A frame begins: the screen cleared. The canvas's own pixels are then a see-through layer.
void BeginFrame();
/// The canvas's layer laid over what the GPU drew, and the frame shown (at the screen's rate, 60 a second).
void EndFrame(SwitchFrontend::Ui::Canvas& layer);
void Stop();

} // namespace Gpu
