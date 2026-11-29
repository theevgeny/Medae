#pragma once

#include <memory>

#include "Platforms/interface/NativeWindow.h"

#include "Graphics/Window/WindowFacade.hpp"

namespace Medae::Graphics {

Diligent::NativeWindow createNativeWindow(std::shared_ptr<WindowFacade> window);

} // namespace Medae::Graphics
