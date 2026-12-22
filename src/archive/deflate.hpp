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

#include "../utility/bit_stream.hpp"
#include "../utility/checksum.hpp"

// https://www.ietf.org/rfc/rfc1951.txt
// https://www.rfc-editor.org/rfc/rfc1952

namespace Archive {

	namespace Deflate {

		bool Decompress(
			[[maybe_unused]] std::vector<std::uint8_t>& compressed_data,
			[[maybe_unused]] std::uint64_t const n_data_bits,
			[[maybe_unused]] bool const f_adler,
			[[maybe_unused]] std::vector<std::uint8_t>& out_data
		) {
			Utility::Bitstream::Read bitstream( compressed_data, n_data_bits );

			std::uint8_t const byte0 = bitstream.byte();
			std::uint8_t const byte1 = bitstream.byte();
			// Check if header is valid. Must be a multiple of 31
			if ( ( ( ( static_cast<std::uint16_t>( byte0 ) << 8 ) + byte1 ) % 31 ) != 0 ) {
				journal.error( "LZ77 header is not valid for PNG/Deflate." );
				return false;
			}

			// DEV
			return false;
		};

	};

};
