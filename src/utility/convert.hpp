#pragma once

#include <cstdint>
#include <vector>

namespace Utility::Convert {

	// Converts 4 sequential bytes in memory to 32 bits
	std::uint32_t ToUint32(
		std::vector<uint8_t> const& data,
		bool const f_big_endian
	) {
		std::uint8_t const n_data = std::min<std::uint8_t>( 4, data.size() );
		std::uint32_t result{ 0 };
		for ( std::uint8_t i{ 0 }; i < n_data; ++i )
			if ( f_big_endian )
				result |= static_cast<std::uint32_t>( data[i] ) << ( 3 - i ) * 8;
			else
				result |= static_cast<std::uint32_t>( data[i] ) << i * 8;

		return result;

		/*
		big endian
		memory  value   32bit integer
		0x00     a0      a0b1c2d3
		0x01     b1
		0x02     c2
		0x03     d3

		little endian
		memory  value   32bit integer
		0x00     d3      a0b1c2d3
		0x01     c2
		0x02     b1
		0x03     a0
		*/
		// if ( f_big_endian )
		// 	return
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 0 ] ) << 24 ) & 0xFF000000 ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 1 ] ) << 16 ) & 0x00FF0000 ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 2 ] ) << 8 ) & 0x0000FF00 ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 3 ] ) << 0 ) & 0x000000FF );

		// return
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 0 ] ) << 0 ) & 0x000000FF ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 1 ] ) << 8 ) & 0x0000FF00 ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 2 ] ) << 16 ) & 0x00FF0000 ) +
		// 	( ( static_cast<uint32_t>( ptr_data[ data_index + 3 ] ) << 24 ) & 0xFF000000 );
	};

};