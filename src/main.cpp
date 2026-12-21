#include <iostream>

#include "./journal.hpp"

// Finished code
// Added to compile for verification against possible changes
//   and namespace collisions
#include "./image/data.hpp"
#include "./utility/checksum.hpp"

// In development, with std support libraries
#include <bitset>
#include <algorithm>
#include <string>
#include "./utility/bit_stream.hpp"

int main(
	[[maybe_unused]] int argc,
	[[maybe_unused]] char* argv[]
) {
	journal.set_log_file( true );
	journal.set_log_terminal( true );
	journal.set_level( Journal::Level::Debug );

	// Basic test of development code

	Utility::Bitstream::Write write_stream;

	std::uint32_t const mask = ( 1 << 30 ) + ( 1 << 23 ) + ( 1 << 15 ) + ( 1 << 7 ) + 0b100 + 1;

	std::uint8_t const test_size{ 31 };

	// Test correct handling of bitstream buffer with 32+ bit data
	for ( std::uint8_t i{ 0 }; i < 8; ++i )
		write_stream.bits( mask, test_size );

	// auto data = write_stream.data_access();
	// std::reverse( data.begin(), data.end() );
	// for ( auto line : data )
	// 	journal.debug( ( std::bitset<8>( line ) ).to_string() );

	Utility::Bitstream::Read read_stream;
	if ( !read_stream.set_data( write_stream.data_access(), write_stream.data_size() ) ) {
		journal.debug( "Could not create read stream" );
		return EXIT_FAILURE;
	}

	for ( std::uint8_t i{ 0 }; i < 8; ++i ) {
		auto read = read_stream.bits_32( test_size );
		std::bitset<test_size> bits( read );
		journal.debug( bits.to_string() );
	}

	return EXIT_SUCCESS;
};
