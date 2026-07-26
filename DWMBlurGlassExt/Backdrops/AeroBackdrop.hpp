#pragma once
#include "BlurBackdrop.hpp"

namespace MDWMBlurGlassExt::AeroBackdrop
{
	wuc::CompositionBrush CreateBrush(
		const wuc::Compositor& compositor,
		const wu::Color& color,
		const wu::Color& afterglowColor,
		float colorBalance,
		float afterglowBalance,
		float blurBalance,
		float blurAmount
	)
	{
		const auto colorWeight
		{
			std::clamp(colorBalance, 0.f, 1.f) * static_cast<float>(color.A) / 255.f
		};
		const auto afterglowWeight
		{
			std::clamp(afterglowBalance * (1.f - blurBalance), 0.f, 1.f) *
			static_cast<float>(afterglowColor.A) / 255.f
		};
		const auto totalWeight{ colorWeight + afterglowWeight };
		const auto tintOpacity{ std::clamp(totalWeight, 0.f, 1.f) };

		auto blendChannel = [&](UCHAR main, UCHAR afterglow)
		{
			return totalWeight == 0.f ? main : static_cast<UCHAR>(
				(static_cast<float>(main) * colorWeight + static_cast<float>(afterglow) * afterglowWeight) /
				totalWeight
			);
		};
		wu::Color tintColor
		{
			255,
			blendChannel(color.R, afterglowColor.R),
			blendChannel(color.G, afterglowColor.G),
			blendChannel(color.B, afterglowColor.B),
		};

		return BlurBackdrop::CreateBrush(compositor, tintColor, tintOpacity, blurAmount);
	}
}
