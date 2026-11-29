#include "ModelAsset.hpp"

using namespace Medae::Assets;

AssetType ModelAsset::getType() noexcept
{
	return AssetType::MODEL;
}

ModelAsset::ModelAsset(const std::string id) noexcept
{
	(void)id;
}