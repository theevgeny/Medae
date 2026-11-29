#include "TextureAsset.hpp"

#include <cstddef>
#include <cstring>

#include "Utils/LoggingMacros.hpp"
#include "Assets/Types/Color4.hpp"

using namespace Medae::Assets;

AssetType TextureAsset::getType() noexcept
{
	return AssetType::TEXTURE;
}

uint32_t TextureAsset::getWidth() noexcept
{
	return m_width;
}

uint32_t TextureAsset::getHeight() noexcept
{
	return m_height;
}

uint32_t TextureAsset::getMipLevels() noexcept
{
	return m_mipLevels;
}

const std::vector<Color4>& TextureAsset::getTexture() noexcept
{
	return m_pixels;
}

TextureAsset::TextureAsset(const std::string id) noexcept
{
	(void)id;
}

TextureAsset::TextureAsset(uint32_t width, uint32_t height, Color4 pixel) noexcept
{
	m_height = height;
	m_width = width;
	m_pixels = std::vector<Color4>(m_width * m_height, pixel);
}

TextureAsset::TextureAsset(uint32_t width, uint32_t height, std::vector<Color4>&& pixels) noexcept
{
	size_t pixelCount = width * height;
	if (pixels.size() != pixelCount) {
		SPD_ERRORM("TextureAsset::TextureAsset: expected {} pixels, got {} pixels", width * height, pixels.size());
		return;
	}
	m_height = height;
	m_width = width;
	m_pixels.swap(pixels);
}