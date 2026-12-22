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

#include "../../utility/byte_stream.hpp"
#include "../../utility/checksum.hpp"
#include "../../utility/convert.hpp"

namespace Image::Format::PNG {

	// Chunk layout
	// Length: 4 bytes
	// Type: 4 bytes
	// Data: length bytes
	// CRC32: 4 bytes (calculated with Type and data)

	// File format
	// Signature (8 bytes)
	// IHDR chunk (12+ bytes)
	// ... various chunks and data ...
	// IEND chunk (12 bytes) // TODO check if size is always zero

	enum ChunkType : std::uint32_t
	{
		// First chuck (after first 8 bytes in file)
		IHDR = 0x49484452, // header
		// Before PLTE and IDAT
		cHRM = 0x6348524d, // 1931 CIE x,y chromaticities, sRGB and iCCP overrides this
		gAMA = 0x67414d41, // Image gamma
		iCCP = 0x69434350, // ICC profile, sRGB should not be present
		sBIT = 0x73424954, // significant bits
		sRGB = 0x73524742, // sRGB colour space, iCCP should not be present
		// Before IDAT
		PLTE = 0x504c5445, // colour palette
		pHYs = 0x70485973, // physical dimensions
		sPLT = 0x73504c54, // suggested palette. Multiple chunks possible.
		// Before IDAT, after PLTE
		bKGD = 0x624b4744, // background colour
		hIST = 0x68495354, // palette histogram
		tRNS = 0x74524e53, // transparency (not full alpha)
		// No constraints
		iTXt = 0x69545874, // textual information. Multiple chunks possible.
		tEXt = 0x74455874, // textual information. Multiple chunks possible.
		zTXt = 0x7a545874, // textual information, compressed. Multiple chunks possible.
		tIME = 0x74494d45, // last modification time
		// PNG data (Deflate format)
		IDAT = 0x49444154, // png data, in Deflate format. Multiple chunks possible, must be in sequence.
		// Last
		IEND = 0x49454e44, // last chunk in file
	};

	bool Import(
		[[maybe_unused]] std::vector<std::uint8_t>& data
	) {
		Utility::Bytestream::Read bytestream( data );

		// Validate header
		if ( bytestream.get_4bytes() != 0x89504e47 ) { // 0x89 PNG
			journal.error( "PNG: Header (mime) error" );
			return false;
		}
		if ( bytestream.get_4bytes() != 0x0d0a1a0a ) {
			journal.error( "PNG: Header error" );
			return false;
		}

		// First chunk must be IHDR
		if ( bytestream.get_4bytes() != 0x0d ) {
			journal.error( "PNG: Invalid IHDR size" );
			return false;
		}
		std::vector<std::uint8_t> chunk_type = bytestream.bytes( 4 );
		if ( Utility::Convert::ToUint32( chunk_type, true ) != ChunkType::IHDR ) {
			journal.error( "PNG: Invalid IHDR type" );
			return false;
		}
		std::vector<std::uint8_t> ihdr_data = bytestream.bytes( 0x0d );
		std::uint32_t const crc = bytestream.get_4bytes();
		std::vector<std::uint8_t> crc_data = chunk_type;
		crc_data.insert( crc_data.end(), ihdr_data.begin(), ihdr_data.end() );
		if ( Utility::Checksum::CRC32( crc_data ) != crc ) {
			journal.error( "PNG: Invalid IHDR CRC32 checksum" );
			return false;
		}

		// DEV
		return false;
	};

};
