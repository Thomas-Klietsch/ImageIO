#include <iostream>

#include "./journal.hpp"

#include "./image/data.hpp"

int main(
	[[maybe_unused]] int argc,
	[[maybe_unused]] char* argv[]
) {
	journal.set_log_file( true );
	journal.set_log_terminal( true );
	journal.set_level( Journal::Level::Debug );

	// Basic test of development code

	Image::Data<std::uint16_t> mem( 4, 2, 1 );

	{
		std::vector<std::uint16_t> image{ 1, 2, 3, 4, 5, 6, 7, 8 };
		mem.set_data( image );
	}

	auto const [bits, f_integer] = mem.datatype();
	std::cout << "Data format: " << bits + 0 << " : " << f_integer << '\n';

	auto copy = mem.get_data();

	std::cout << "Copy: " << copy.size() << '\n';

	std::cout << "Data[4]: " << copy[4] + 0 << '\n';

	return EXIT_SUCCESS;
};
