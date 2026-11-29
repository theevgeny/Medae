#include <cstdint>

#include "Graphics/Window/WindowFacade.hpp"

namespace Medae::Graphics {

class RendererFacade;
using RenderFunction = void(const RendererFacade& render);

enum class RendererOptions : uint8_t
{
	NONE = 0,
	ENABLE_VALIDATION = 1 << 0,
	ENABLE_GPU_DEBUG_MARKERS = 1 << 1,
	VSYNC = 1 << 2,
	MSAA_4X = 1 << 3,
	MSAA_8X = 1 << 4,
	HDR_SWAPCHAIN = 1 << 5,
	PREFER_DISCRETE_GPU = 1 << 6,
	ENABLE_RAY_TRACING = 1 << 7
};
enum class RenderFrameOptions : uint8_t
{
	NONE = 0,
	WIREFRAME_MODE = 1 << 0,
	FRUSTUM_CULLING = 1 << 1,
	OCCLUSION_CULLING = 1 << 2,
	SORT_BY_PIPELINE = 1 << 3,
	SORT_FRONT_TO_BACK = 1 << 4,
	SORT_BACK_TO_FRONT = 1 << 5,
	ENABLE_SHADOWS = 1 << 6,
	ENABLE_POST_PROCESS = 1 << 7
};
enum class RendererBackend : uint8_t
{
	OPENGL,
	VULKAN,
	D3D11,
	D3D12,
	METAL,
	GLES,
	WEBGPU,
	WEBGL
};

class RendererFacade
{
public:
	RendererFacade() = default;
	~RendererFacade() = default;
	RendererFacade(const uint8_t rendererOptions, const RendererBackend backend, const WindowFacade& window) noexcept;

	virtual void SetFrameOptions(const RenderFrameOptions options) noexcept = 0;
	virtual void SetRendererOptions(const RendererOptions options, const WindowFacade& window) noexcept = 0;
	virtual void SetRendererBackend(const RendererBackend backend) noexcept = 0;
	virtual void RenderFrame(RenderFunction) noexcept = 0;
	virtual void SwapFrame() noexcept = 0;
	virtual void UsePSO() noexcept = 0;
	virtual void CreatePSO() noexcept = 0;
};
} // namespace Medae::Graphics