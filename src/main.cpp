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
#include "./utility/bit_stream.hpp"

int main(
	[[maybe_unused]] int argc,
	[[maybe_unused]] char* argv[]
) {
	journal.set_log_file( true );
	journal.set_log_terminal( true );
	journal.set_level( Journal::Level::Debug );

	// Basic test of development code

	Utility::Bitstream::Write wbit;

	std::uint32_t const mask = ( 1 << 30 ) + 0b100 + 1;

	// Test correct handling of bitstream buffer with 32+ bit data
	for ( std::uint8_t i{ 0 }; i < 8; ++i )
		wbit.bits( mask, 31 );

	auto data = wbit.data_access();
	std::reverse( data.begin(), data.end() );

	for ( auto line : data )
		std::cout << std::bitset<8>( line ) << '\n';

	return EXIT_SUCCESS;
};
