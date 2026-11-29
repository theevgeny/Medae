#pragma once

#include "Common/interface/RefCntAutoPtr.hpp"
#if USE_VULKAN

#include <memory>
#include <cstdint>

#include "Graphics/RendererFacade.hpp"
#include "EngineFactoryVk.h"

namespace Medae::Graphics {

class VulkanRenderer : public RendererFacade
{
	VulkanRenderer(const uint8_t rendererOptions, std::shared_ptr<WindowFacade> window) noexcept;

	void SetFrameOptions(const RenderFrameOptions options) noexcept;
	void SetRendererOptions(const RendererOptions options, const WindowFacade& window) noexcept;
	void SetRendererBackend(const RendererBackend backend) noexcept;
	void RenderFrame(RenderFunction) noexcept;
	void SwapFrame() noexcept;
	void UsePSO() noexcept;
	void CreatePSO() noexcept;
	
	private:
	Diligent::RefCntAutoPtr<Diligent::IEngineFactoryVk> m_pFactory;
	Diligent::RefCntAutoPtr<Diligent::IRenderDevice> m_pDevice;
	Diligent::RefCntAutoPtr<Diligent::IDeviceContext> m_pDeviceContext;
	Diligent::RefCntAutoPtr<Diligent::ISwapChain> m_pSwapChain;
};
} // namespace Medae::Graphics

#endif