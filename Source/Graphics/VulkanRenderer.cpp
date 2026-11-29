#include "Graphics/Window/NativeWindowFactory.hpp"
#if USE_VULKAN

#include "VulkanRenderer.hpp"

#include <cstdint>

#include "GraphicsTypes.h"
#include "Common/interface/RefCntAutoPtr.hpp"
#include "Utils/Macros.hpp"
#include "Utils/LoggingMacros.hpp"

#if PLATFORM_DEC == 0x01 // LINUX
#include <X11/Xlib.h>
#endif

using namespace Medae::Graphics;

VulkanRenderer::VulkanRenderer(const uint8_t rendererOptions, std::shared_ptr<WindowFacade> window) noexcept
{
	if (!window || !window->getRaw()) {
		SPD_CRITICAL("Window is not valid");
	}

	m_pFactory = Diligent::GetEngineFactoryVk();
	if (!m_pFactory) {
		SPD_CRITICAL("Cannot load Vulkan-factory Diligent Engine");
	}

	Diligent::EngineVkCreateInfo EngineCI;

	if (rendererOptions & static_cast<uint8_t>(RendererOptions::ENABLE_VALIDATION)) {
		EngineCI.EnableValidation = true;
	}

	m_pFactory->CreateDeviceAndContextsVk(EngineCI, &m_pDevice, &m_pDeviceContext);

	Diligent::SwapChainDesc SCDesc;
	SCDesc.Width = window->getWidth();
	SCDesc.Height = window->getHeight();
	SCDesc.ColorBufferFormat = Diligent::TEX_FORMAT_RGBA8_UNORM_SRGB;
	SCDesc.DepthBufferFormat = Diligent::TEX_FORMAT_D32_FLOAT;
	
	Diligent::NativeWindow nw = createNativeWindow(window);

	m_pFactory->CreateSwapChainVk(m_pDevice, m_pDeviceContext, SCDesc, nw, &m_pSwapChain);

	// m_PSOCreateInfo.PSODesc.Name = "Vulkan PSO";
	// m_PSOCreateInfo.PSODesc.PipelineType = Diligent::PIPELINE_TYPE_GRAPHICS;

	// m_PSOCreateInfo.GraphicsPipeline.NumRenderTargets = 1;
	// m_PSOCreateInfo.GraphicsPipeline.RTVFormats[0] = m_pSwapChain->GetDesc().ColorBufferFormat;
	// m_PSOCreateInfo.GraphicsPipeline.DSVFormat = m_pSwapChain->GetDesc().DepthBufferFormat;
	// m_PSOCreateInfo.GraphicsPipeline.PrimitiveTopology = Diligent::PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

	// m_PSOCreateInfo.GraphicsPipeline.RasterizerDesc.CullMode = Diligent::CULL_MODE_NONE;
	// m_PSOCreateInfo.GraphicsPipeline.DepthStencilDesc.DepthEnable = false;

	// m_shaderCI.SourceLanguage = Diligent::SHADER_SOURCE_LANGUAGE_HLSL;
	// m_shaderCI.Desc.UseCombinedTextureSamplers = true;

	// m_shaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_VERTEX;
	// m_shaderCI.EntryPoint = "main";
	// m_shaderCI.Desc.Name = "VERT_SHADER";
	// m_shaderCI.Source = VertSource;
	// m_pDevice->CreateShader(m_shaderCI, &m_pVS);

	// m_shaderCI.Desc.ShaderType = Diligent::SHADER_TYPE_PIXEL;
	// m_shaderCI.EntryPoint = "main";
	// m_shaderCI.Desc.Name = "FRAG_SHADER";
	// m_shaderCI.Source = FragSource;
	// m_pDevice->CreateShader(m_shaderCI, &m_pFS);

	// m_PSOCreateInfo.pVS = m_pVS;
	// m_PSOCreateInfo.pPS = m_pFS;

	// m_pDevice->CreateGraphicsPipelineState(m_PSOCreateInfo, &m_pPSO);
}

#endif