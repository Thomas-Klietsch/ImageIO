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

#include <cstdint>
#include <vector>

#include "../journal.hpp"

#include "../prefix_code/huffman.hpp"
#include "../utility/bit_stream.hpp"
#include "../utility/checksum.hpp"

// https://www.ietf.org/rfc/rfc1951.txt
// https://www.rfc-editor.org/rfc/rfc1952

namespace Archive {

	// TODO combine with LZ77?
	namespace Deflate {

		std::vector<std::uint8_t> Decompress(
			[[maybe_unused]] std::vector<std::uint8_t>& compressed_data,
			[[maybe_unused]] std::uint64_t const n_data_bits,
			[[maybe_unused]] bool const f_adler
		) {
			Utility::Bitstream::Read bitstream( compressed_data, n_data_bits );

			// Decompressed data
			std::vector<std::uint8_t> data{};

			std::uint8_t const byte0 = bitstream.byte();
			std::uint8_t const byte1 = bitstream.byte();
			// Check if header is valid. Must be a multiple of 31
			if ( ( ( ( static_cast<std::uint16_t>( byte0 ) << 8 ) + byte1 ) % 31 ) != 0 ) {
				journal.error( "Deflate header is not valid for PNG/Deflate." );
				return data;
			}

			// CMF
			// bits 0 to 3   CM      Compression method
			// bits 4 to 7   CINFO   Compression info
			std::uint8_t const CM = byte0 & 0x0f; // 8= "deflate" compression (PNG & gzip), with a window up to 32k, 0-7 are reserved
			std::uint8_t const CINFO = ( byte0 >> 4 ) & 0x0f; // CM=8 -> base2 log of window size, minus 8. 7->32k window size
			if ( CM != 8 || CINFO > 7 ) { // CINFO > 7 is not supported in specs
				journal.error( "Deflate CM+CINFO." );
				return data;
			}

			// FLG
			// bits 0 to 4   FCHECK( check bits for CMF and FLG )
			// bit    5      FDICT( preset dictionary )
			// bits 6 to 7   FLEVEL( compression level )

			// For PNG, FDICT is not set
			if ( ( byte1 & 0x20 ) != 0 ) {
				journal.error( "Deflate FDICT set." );
				return data;
			}

			// Create fixed Huffman (compression type 1)
			PrefixCode::Huffman fixed_length{ PrefixCode::HuffmanLength( bitstream ) };
			PrefixCode::Huffman fixed_dist{ PrefixCode::HuffmanDistance( bitstream ) };

			if ( !fixed_length.is_valid() || !fixed_dist.is_valid() ) {
				std::cout << "Deflate: Invalid fixed Huffman\n";
				return data;
			}

			journal.debug( "End of deflate." );

			return data;
		};

	};

};
