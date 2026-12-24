#pragma once

#include <cstdint>
#include <vector>

namespace Utility::Convert {

	// Converts 4 sequential bytes in memory to 32 bits
	std::uint32_t ToUint32(
		std::vector<uint8_t> const& data,
		std::uint64_t const start = 0,
		bool const f_big_endian = true
	) {
		std::uint32_t result{ 0 };

		std::uint64_t const n_data = data.size();
		for ( std::uint8_t i{ 0 }; i < 4; ++i ) {
			std::uint64_t const index = start + i;
			std::uint32_t temp = index < n_data ? data[index] : 0;
			if ( f_big_endian )
				result |= temp << ( 3 - i ) * 8;
			else
				result |= temp << i * 8;
		}

		return result;
	};

};