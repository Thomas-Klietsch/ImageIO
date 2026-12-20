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
#include <vector>

namespace Utility::Bitstream {

	class Read final {

	private:

		std::vector<std::uint8_t> const data;
		// std::uint64_t const n_data_bits;

		std::uint32_t const n_byte;
		std::uint32_t byte_index{ 0 };

		std::uint64_t buffer{ 0 }; // Must have more bits than output data
		std::uint8_t c_buffer_bits{ 0 };

	public:

		Read(
			std::vector<std::uint8_t> const& a_data//,
			// std::uint64_t const n_data_bits
		)
			: data( a_data )
			// , n_data_bits( n_data_bits )
			, n_byte( data.size() )
		{};

		// Returns zeroes if accessing outside scope
		std::uint32_t bits(
			std::uint8_t const a_bits
		) {
			// No data, or invalid data
			if ( a_bits == 0 || a_bits > 32 )
				return 0;

			while ( c_buffer_bits < a_bits ) {
				// Add shifted byte, then increment byte_index
				buffer |= static_cast<std::uint64_t>( byte_index < n_byte ? data[byte_index++] : 0 ) << c_buffer_bits;
				c_buffer_bits += 8;
				// BUG missing read bits overflow check
				if ( byte_index >= n_byte )
					break;
			}

			// Copy buffer and set unused bit(s) to zero
			std::uint64_t const value = buffer & ~( UINT64_MAX << a_bits ); // Zeroes are shifted in, then bit mask is inverted

			// Update buffer
			// BUG if break above, this could underflow
			c_buffer_bits -= a_bits;
			buffer >>= a_bits;

			return static_cast<std::uint32_t>( value );
		};

	};

	class Write final {

	private:

		// 8bits is used as it is most convinet to convert to other formats and endian.
		// Initial data is empty
		std::vector<std::uint8_t> data{};
		// Total number of bits in data
		std::uint64_t n_data_bits{ 0 };

		// Working data and size.
		// If buffer is not empty (c_buffer_bits>0),
		//   last element of the data vector is equal to the buffer
		std::uint64_t buffer{ 0 }; // Must have more bits than input data
		std::uint8_t c_buffer_bits{ 0 };

		// True if new data have to add (push_back) an entry to the data.
		// This is done to avoid adding a potentially unused data entry (of zero)
		bool f_empty_buffer{ true };

	public:

		Write() {};

		// Add bits to the stream
		void bits(
			std::uint32_t const a_data,
			std::uint8_t const a_bits
		) {
			// No data, or invalid data
			if ( a_bits == 0 || a_bits > 32 )
				return;

			// Convert to 64bit, otherwise data can be lost when shifting.
			// Add the (shifted) new data to the left side of the active bits in the buffer,
			//   since all unused buffer bits are zero, just add using bitwise OR,
			//   after unused MSBs of the input have been set to zero (it might contain ones)
			buffer |= ( static_cast<std::uint64_t>( a_data ) & ~( UINT64_MAX << a_bits ) ) << c_buffer_bits;
			c_buffer_bits += a_bits;

			// If buffer is empty, it is not associated with a data vector entry,
			//   create that connection
			if ( f_empty_buffer ) {
				f_empty_buffer = false;
				data.push_back( 0 );
			}

			if ( c_buffer_bits <= 8 ) {
				// Update data entry with partial or full (8bit) buffer
				data.back() = buffer & 0xff;
				if ( c_buffer_bits == 8 ) {
					// Buffer is fully set above (8bits)
					c_buffer_bits = 0;
					f_empty_buffer = true;
				}
			}
			else {
				// Update data entry full (8bit) buffer
				data.back() = buffer & 0xff;
				buffer = buffer >> 8;
				c_buffer_bits -= 8;
				// Add additional (8bit) data entries
				while ( c_buffer_bits >= 8 ) {
					std::uint8_t const value = buffer & 0xff;
					data.push_back( value );
					buffer = buffer >> 8;
					c_buffer_bits -= 8;
				}

				if ( c_buffer_bits ) {
					// 1-7 bits in buffer
					std::uint8_t const value = buffer & 0xff;
					// Add the partial buffer to data
					data.push_back( value );
					f_empty_buffer = false;
				}
				else {
					// 0 bits in buffer
					f_empty_buffer = true;
				}
			}
		};

		// Reference access to data.
		std::vector<std::uint8_t> const& data_access() {
			return data;
		};

		// Returns the data size in bits.
		// In bytes this is equal to std::ceil(size/8).
		// If size%8 is zero, all bits in the last data entry is used,
		//   otherwise bits used is equal to size%8
		std::uint64_t data_size() {
			return n_data_bits;
		};

	};

};
