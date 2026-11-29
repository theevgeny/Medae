#include "NativeWindowFactory.hpp"

#include <spdlog/spdlog.h>

#include "Graphics/Window/LinuxWindow.hpp"
#include "Platforms/Linux/interface/LinuxNativeWindow.h"
#include "Utils/LoggingMacros.hpp"

#if PLATFORM_DEC == 0x01 // LINUX
#include <X11/Xlib.h>
#endif

using namespace Medae::Graphics;

Diligent::NativeWindow createNativeWindow(std::shared_ptr<WindowFacade> window)
{
#if PLATFORM_DEC == 0x01 // LINUX
	Diligent::LinuxNativeWindow nw;

	void** rawPtrs = static_cast<void**>(window->getRaw());
	Display* display = static_cast<Display*>(rawPtrs[0]);
	Window x11Window = static_cast<Window>(reinterpret_cast<uintptr_t>(rawPtrs[1]));

	if (!display || !x11Window) {
		SPD_ERROR("Cannot get native descriptors of window");
	}

	nw.pDisplay = display;
	nw.WindowId = static_cast<Diligent::Uint32>(x11Window);
	return nw;
#else
#error "Unsupported platform for create NativeWindow"
#endif
}