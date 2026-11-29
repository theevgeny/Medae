#include "WindowFactory.hpp"

#include <spdlog/spdlog.h>

#include "Graphics/Window/LinuxWindow.hpp"

#if PLATFORM_DEC == 0x01 // LINUX
#include <X11/Xlib.h>
#endif

using namespace Medae::Graphics;

std::shared_ptr<WindowFacade> Medae::Graphics::createWindow(
	uint32_t width, uint32_t height, const char* name, uint16_t flags)
{
#if PLATFORM_DEC == 0x01 // LINUX
	return std::make_shared<LinuxWindow>(width, height, name, flags);
#else
#error "Unsupported platform for create NativeWindow"
#endif
}