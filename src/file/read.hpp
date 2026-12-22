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

#include <string>
#include <fstream>
#include <filesystem>
#include <optional>
#include <vector>
#include <cstdint>

#include "../journal.hpp"

namespace File {

	// TODO dump open file into separate function
	namespace Read {

		// Copy file, as uint8_t/byte, into memory.
		std::optional<std::vector<std::uint8_t>> Byte(
			std::string const& file_name
		) {
			bool f_valid{ false };

			// Test if filename exists on storage device
			try {
				f_valid = std::filesystem::exists( file_name );
			}
			catch ( std::filesystem::filesystem_error& file_error ) {
				journal.error( "Non-existing file: " + file_name );
				journal.error( file_error.what() );
				return std::nullopt;
			}
			if ( !f_valid ) {// TODO
				journal.warning( "Could not find the file: " + file_name );
				return std::nullopt;
			}

			// Test if it really is a file
			try {
				f_valid = std::filesystem::is_regular_file( file_name );
			}
			catch ( std::filesystem::filesystem_error& file_error ) {
				journal.error( "Not a file: " + file_name );
				journal.error( file_error.what() );
				return std::nullopt;
			}
			if ( !f_valid ) {
				journal.error( "Not a file: " + file_name );
				return std::nullopt;
			}

			// Open file for reading
			std::ifstream file;
			file.open( file_name, std::ios::binary );

			if ( !file.is_open() ) {
				journal.error( "Could not open the file: " + file_name );
				return std::nullopt;
			}

			std::size_t file_size;
			try {
				file_size = std::filesystem::file_size( file_name );
			}
			catch ( std::filesystem::filesystem_error& file_error ) {
				journal.error( "Could not get the size of: " + file_name );
				journal.error( file_error.what() );
				return std::nullopt;
			}

			if ( file_size == 0 ) {// TODO
				journal.error( "File size is zero (0): " + file_name );
				return std::nullopt;
			}

			// Reserve memory
			std::vector<std::uint8_t> data( file_size );
			if ( data.size() != file_size ) {
				journal.error( "Could not reserve memory for the file: " + file_name );
				if ( file.is_open() )
					file.close();
				return std::nullopt;
			}

			// Read data to memory
			try {
				file.read( reinterpret_cast<char*>( &data[0] ), file_size );
			}
			catch ( ... ) {
				journal.error( "Could not load the file: " + file_name );
				if ( file.is_open() )
					file.close();
				return std::nullopt;
			}

			if ( file.is_open() )
				file.close();

			return data;
		};

	};

};
