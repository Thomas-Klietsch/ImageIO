#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace Utility::Checksum {

	// Returns a valid value if checksum can be calculated.
	std::optional<std::uint32_t> Adler32(
		std::vector<std::uint8_t> const& data,
		std::uint64_t const start,
		std::uint64_t const length
	) {
		// start + length > data.size(), this might overflow
		if ( start >= data.size() || length > data.size() || length > data.size() - start )
			return std::nullopt;

		// Largest prime number smaller than 2^16
		constexpr std::uint32_t MOD_ADLER = 65521;

		std::uint32_t sum1{ 1 };
		std::uint32_t sum2{ 0 };

		for ( std::uint64_t index{ 0 }; index < length; ++index ) {
			sum1 = ( sum1 + data[start + index] ) % MOD_ADLER;
			sum2 = ( sum1 + sum2 ) % MOD_ADLER;
		}

		return ( sum2 << 16 ) | sum1;
	};

	// Returns a valid value if checksum can be calculated.
	std::optional<std::uint32_t> CRC32(
		std::vector<std::uint8_t> const& data,
		std::uint64_t const start,
		std::uint64_t const length
	) {
		// start + length > data.size(), this might overflow
		if ( start >= data.size() || length > data.size() || length > data.size() - start )
			return std::nullopt;

		std::uint32_t result{ 0xffffffff };

		// CRC32 with no lookup table.
		for ( std::uint64_t index{ 0 }; index < length; ++index ) {
			std::uint32_t temp = ( result ^ data[index + start] ) & 0xff;
			for ( std::uint8_t i{ 0 }; i < 8; ++i )
				temp = temp & 1 ? ( temp >> 1 ) ^ 0xedB88320 : temp >> 1;
			result = temp ^ ( result >> 8 );
		}
		return result ^ 0xffffffff;
	};

	// Calculate CRC32 for the whole vector
	std::uint32_t CRC32(
		std::vector<std::uint8_t> const& data
	) {
		std::uint32_t result{ 0xffffffff };

		for ( std::uint32_t i{ 0 }; i < data.size(); ++i ) {
			std::uint32_t temp = ( result ^ data[i] ) & 0xff;
			for ( std::uint8_t k{ 0 }; k < 8; ++k )
				temp = temp & 1 ? ( temp >> 1 ) ^ 0xedB88320 : temp >> 1;
			result = temp ^ ( result >> 8 );
		}

		return result ^ 0xffffffff;
	};

};
