#pragma once

#include <cstdint>
#include <vector>

namespace Utility::Bitstream {

	// class Read final {

	// private:

	// 	std::vector<std::uint8_t> const data;
	// 	std::uint64_t const n_data_bits;

	// public:

	// 	Read(
	// 		std::vector<std::uint8_t> const& data,
	// 		std::uint64_t const n_data_bits
	// 	)
	// 		: data( std::move( data ) )
	// 		, n_data_bits( n_data_bits )
	// 	{};

	// 	// Returns zeroes if accessing outside scope
	// 	std::uint32_t bits(
	// 		std::uint8_t const n_bits
	// 	) {};

	// };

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
			// Add the (shifted) new data to the end of the buffer,
			//   since all unused buffer bits are zero, just add using bitwise OR
			buffer |= static_cast<std::uint64_t>( a_data ) << c_buffer_bits;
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
					// Add the partial buffer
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
