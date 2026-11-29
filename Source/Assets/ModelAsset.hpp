#pragma once

#include "Asset.hpp"
#include "Assets/Types/Mesh.hpp"
#include "Assets/Types/MeshNode.hpp"
#include <string>
#include <vector>

namespace Medae::Graphics {
class RendererFacade;
}

namespace Medae::Assets {
class ModelAsset : public Asset
{
public:
	AssetType getType() noexcept override;

	std::vector<Mesh> meshs;
	std::vector<MeshNode> nodes;

	ModelAsset() noexcept = default;
	~ModelAsset() noexcept = default;
	ModelAsset(const std::string id) noexcept;
	void dropFromMemory() noexcept;
	ModelAsset(const ModelAsset&) noexcept = delete;
	ModelAsset& operator=(const ModelAsset&) noexcept = delete;
	ModelAsset(ModelAsset&&) noexcept = default;
	ModelAsset& operator=(ModelAsset&&) noexcept = default;
};
} // namespace Medae::Assets