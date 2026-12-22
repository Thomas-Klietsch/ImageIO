#include <iostream>

#include "./journal.hpp"

// Finished code
// Added to compile for verification against possible changes
//   and namespace collisions
#include "./image/data.hpp"
#include "./utility/checksum.hpp"
#include "./utility/bit_stream.hpp"

// In development, with std support libraries
#include "./file/read.hpp"
#include "./image/format/png.hpp"

int main(
	[[maybe_unused]] int argc,
	[[maybe_unused]] char* argv[]
) {
	journal.set_log_file( true );
	journal.set_log_terminal( true );
	journal.set_level( Journal::Level::Debug );

	// Basic test of development code

	// // A short text, to test deflate decompression.
	// std::vector<std::uint8_t> data{
	// 	//0x1F, 0x8B, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	// 	0x73, 0x54, 0x28, 0xCE, 0xC8, 0x2F, 0x2A, 0x51,
	// 	0x28, 0x49, 0xAD, 0x28, 0xD1, 0x51, 0x28, 0xC9,
	// 	0x07, 0x32, 0x8A, 0x4B, 0x14, 0x52, 0x52, 0xD3,
	// 	0x72, 0x12, 0x4B, 0x52, 0x81, 0x74, 0x72, 0x7E,
	// 	0x6E, 0x41, 0x51, 0x6A, 0x71, 0x71, 0x66, 0x7E,
	// 	0x9E, 0x1E, 0x00
	// };
	// std::vector<std::uint8_t> data{};
	// std::vector<std::uint8_t> data{
	// 	0x08, 0x5D, 0xF5, 0x1F
	// };

	// std::uint64_t n_data_bits{ 0 };
	// bool f_adler_checksum{ true };

	// std::vector<std::uint8_t> out_data;

	// if ( Archive::Deflate::Decompress( data, n_data_bits, f_adler_checksum, out_data ) )
	// 	journal.debug( "Decompressed" );
	// else
	// 	journal.debug( "Failed to decompress" );

	auto data = File::Read::Byte( "test.png" );

	if ( !data.has_value() ) {
		journal.error( "Could not load \"test.png\"" );
		return EXIT_FAILURE;
	}

	if ( !Image::Format::PNG::Import( data.value() ) ) {
		journal.error( "Could not import PNG image \"test.png\"" );
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
};
