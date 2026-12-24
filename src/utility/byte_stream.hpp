#pragma once

#include <cstdint>
#include <vector>

namespace Utility::Bytestream {

	class Read final {

	private:

		std::vector<std::uint8_t>const& data;
		std::size_t const n_data{ 0 };

		std::size_t index{ 0 };

	public:

		Read(
			std::vector<std::uint8_t> const& data
		)
			: data( data )
			, n_data( data.size() )
		{};

		bool end() const {
			return index >= n_data;
		};

		std::vector<std::uint8_t> bytes(
			std::uint32_t const a_bytes
		) {
			if ( index + a_bytes > n_data ) {
				index = n_data;
				return std::vector<std::uint8_t>( a_bytes, 0 ); // TODO
			}
			std::vector<std::uint8_t> result;
			result.assign( data.begin() + index, data.begin() + index + a_bytes );
			index += a_bytes;
			return result;
		};

		// Returns 4 bytes, in order data[index+0]...data[index+3]
		std::uint32_t get_4bytes(
			[[maybe_unused]] bool const f_big_endian = true // TODO
		) {
			if ( index + 4 > n_data ) {
				index = n_data;
				return 0; // TODO
			}

			index += 4;

			// Big endian
			return
				( ( static_cast<uint32_t>( data[index - 4] ) << 24 ) & 0xff000000 ) +
				( ( static_cast<uint32_t>( data[index - 3] ) << 16 ) & 0x00ff0000 ) +
				( ( static_cast<uint32_t>( data[index - 2] ) << 8 ) & 0x0000ff00 ) +
				( ( static_cast<uint32_t>( data[index - 1] ) ) & 0x000000ff );
		};

	};

};
