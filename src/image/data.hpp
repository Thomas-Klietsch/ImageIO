// Copyright (c) 2026 Thomas Klietsch, all rights reserved.
//
// Licensed under the GNU Lesser General Public License, version 3.0 or later
//
// This program is free software: you can redistribute it and/or
// modify it under the terms of the GNU Lesser General Public License
// as published by the Free Software Foundation, either version 3 of
// the License, or ( at your option ) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General
// Public License along with this program.If not, see < https://www.gnu.org/licenses/>.

#pragma once

#include <cstdint>
#include <tuple>
#include <vector>
#include <type_traits>

#include "../journal.hpp"


namespace Image {

	// Container for various types of image data.
	// Supported data types, i.e. image channel bit depth
	//  8 bits: unsigned integer
	// 16 bits: unsigned integer

	template <typename T,
		// Supported (T) data types
		typename = typename std::enable_if <
		std::is_same<T, std::uint8_t>::value ||
		std::is_same<T, std::uint16_t>::value
		>
	>
	class Data final {

	private:

		std::uint16_t const image_width;
		std::uint16_t const image_height;

		std::uint8_t const image_channels;

		std::vector<T> data{};

	public:

		Data() = delete;

		~Data() {
			// Explicit memory clear, not really needed
			std::vector<T>().swap( data );
		};

		Data(
			std::uint16_t const image_width,
			std::uint16_t const image_height,
			std::uint8_t const image_channels
		)
			: image_width( image_width )
			, image_height( image_height )
			, image_channels( image_channels )
		{
			data = std::vector<T>( image_width * image_height * image_channels );
		};

		bool set_data(
			std::vector<T> const& a_data
		) {
			if ( a_data.size() == ( image_width * image_height * image_channels ) ) {
				data = a_data;
				return true;
			}
			return false;
		};

		std::vector<T> const& get_data() {
			return data;
		};

		// Bits, integer/real
		std::tuple<std::uint8_t, bool> datatype() const {
			if ( std::is_same_v<T, std::uint8_t> )
				return { 8, true };
			if ( std::is_same_v<T, std::uint16_t> )
				return { 16, true };
			// Unknown/unsupported format
			// Should never happen, check template enable_if
			return { 0, true };
		};

		std::tuple<std::uint16_t, std::uint16_t> resolution() const { return { image_width, image_height }; };

		std::uint8_t channels() const { return image_channels; };

		bool is_valid() const {
			if ( image_width == 0 || image_height == 0 || image_channels == 0 )
				return false;

			if ( data.size() ) {
				auto const [bits, f_integer] = datatype();
				if ( !bits )
					return false;
			}

			return data.size() == ( image_width * image_height * image_channels );
		};

	};

};
