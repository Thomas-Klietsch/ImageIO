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

#include "../../archive/deflate.hpp"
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

		// Validate signature/header
		if ( bytestream.get_4bytes() != 0x89504e47 ) { // 0x89 PNG
			journal.error( "PNG: Header (mime) error" );
			return false;
		}
		if ( bytestream.get_4bytes() != 0x0d0a1a0a ) {
			journal.error( "PNG: Header error" );
			return false;
		}

		// First chunk _must_ be IHDR

		// Check chunk size
		// TODO check if it is fixed at 0x0d
		if ( bytestream.get_4bytes() != 0x0d ) {
			journal.error( "PNG: Invalid IHDR size" );
			return false;
		}

		// Get chunk type
		std::vector<std::uint8_t> chunk_type = bytestream.bytes( 4 );
		// Check chunk type
		if ( Utility::Convert::ToUint32( chunk_type, 0, true ) != ChunkType::IHDR ) {
			journal.error( "PNG: Invalid IHDR type" );
			return false;
		}
		// Get chunk data
		std::vector<std::uint8_t> ihdr_data = bytestream.bytes( 0x0d );
		// Get chunk CRC32
		std::uint32_t const chunk_crc = bytestream.get_4bytes();
		// CRC32 is calculated from chunk type + chunk data
		std::vector<std::uint8_t> crc_data = chunk_type;
		crc_data.insert( crc_data.end(), ihdr_data.begin(), ihdr_data.end() );
		// Validate CRC32 checksum
		if ( Utility::Checksum::CRC32( crc_data ) != chunk_crc ) {
			journal.error( "PNG: Invalid IHDR CRC32 checksum" );
			return false;
		}

		std::uint32_t const image_width = Utility::Convert::ToUint32( ihdr_data, 0 );
		std::uint32_t const image_height = Utility::Convert::ToUint32( ihdr_data, 4 );
		if ( image_width == 0 || image_height == 0 ) {
			journal.error( "PNG: Invalid image size" );
			return false;
		}

		std::uint8_t const bit_depth = ihdr_data[8];
		// Check if bit depth is a power of 2
		if ( !( ihdr_data[8] && !( bit_depth & ( bit_depth - 1 ) ) ) ) {
			journal.error( "PNG: Invalid bit depth" );
			return false;
		}

		std::uint8_t const colour_type = ihdr_data[9];
		if ( colour_type == 1 || colour_type > 6 ) {
			journal.error( "PNG: Invalid colour type" );
			return false;
		}
		// enum ColourType : std::uint8_t
		// {
		// 	GreyScale = 0, // 1,2,4,8,16
		// 	TrueColour = 2, // 8,16
		// 	Indexed = 3, // 1,2,4,8, PLTE chunk required
		// 	GreyScaleAlpha = 4, // 8,16
		// 	TrueColourAlpha = 6, // 8,16
		// };

		// Check compression method
		if ( ihdr_data[10] != 0 ) {
			journal.error( "PNG: Unknown compression method" );
			return false;
		}

		// Check for (standard) PNG filters
		if ( ihdr_data[11] != 0 ) {
			journal.error( "PNG: Unknown filter method" );
			return false;
		}

		// Check for interlace, and method: 0 none, 1 Adam7
		if ( ihdr_data[12] > 1 ) {
			journal.error( "PNG: Unknown interlace method" );
			return false;
		}
		[[maybe_unused]] bool const f_interlace = ihdr_data[12] > 0; // TODO

		// Always used, as such size is always non-zero
		std::vector<std::uint8_t> compressed_data;

		// // Indexed image
		// struct RGB
		// {
		// 	std::uint8_t red{ 0 };
		// 	std::uint8_t green{ 0 };
		// 	std::uint8_t blue{ 0 };
		// };
		// std::vector<RGB> palette;

		// Process remaining chunks
		while ( !bytestream.end() ) {
			// Grab a PNG chunk
			std::uint32_t const chunk_length = Utility::Convert::ToUint32( bytestream.bytes( 4 ) );
			if ( chunk_length > 32768 ) {
				journal.error( "PNG chunk length too large" );
				return false;
			}
			std::vector<std::uint8_t> const chunk_type = bytestream.bytes( 4 );
			std::vector<std::uint8_t> const chunk_data = bytestream.bytes( chunk_length );
			std::uint32_t const chunk_crc = Utility::Convert::ToUint32( bytestream.bytes( 4 ) );
			// CRC32 is calculated from chunk type + chunk data
			std::vector<std::uint8_t> crc_data = chunk_type;
			crc_data.insert( crc_data.end(), chunk_data.begin(), chunk_data.end() );
			if ( Utility::Checksum::CRC32( crc_data ) != chunk_crc ) {
				journal.error( "PNG has invalid CRC32 checksum" );
				return false;
			}

			if ( Utility::Convert::ToUint32( chunk_type ) == ChunkType::IEND )
				break; // TODO check if it is at the end of file

			switch ( Utility::Convert::ToUint32( chunk_type ) ) {
				case ChunkType::IHDR: {
					journal.error( "PNG: More than one IHDR chunk" );
					return false;
				}
				case ChunkType::IDAT: {
					compressed_data.insert( compressed_data.end(), chunk_data.begin(), chunk_data.end() );
					break;
				}
				case ChunkType::PLTE: {
					std::uint32_t const palette_entries = chunk_length / 3;
					if ( ( chunk_length % 3 > 0 ) || ( palette_entries > 256 ) ) {
						journal.error( "PNG has invalid palette size" );
						return false;
					}

					// for ( std::uint32_t i{ 0 }; i < palette_entries; ++i )
					// 	palette.push_back( RGB( chunk_data[i * 3], chunk_data[i * 3 + 1], chunk_data[i * 3 + 2] ) );

					break;
				}
				default: {
					// TODO support more chunk types
					break;
				}
			};

		}

		if ( compressed_data.size() < 5 ) { // TODO magic constant
			journal.error( "No PNG/IDAT data" );
			return false;
		}

		std::vector< std::uint8_t > decompressed_data
			= Archive::Deflate::Decompress( compressed_data, compressed_data.size() * 8, true );
		if ( !decompressed_data.size() ) {
			journal.error( "Invalid PNG data from deflate" );
			return false;
		}

		// Data is no longer needed, clear it
		std::vector<std::uint8_t>().swap( compressed_data );

		// ***************************************

		// DEV
		return false;
	};

};
