#pragma once

#include <cstdint>
#include <optional>

#include "../prefix_code/polymorphic.hpp"
#include "../utility/bit_stream.hpp"

namespace PrefixCode {

	class Huffman final : public Polymorphic {

	private:

		// Flat/sequential binary tree
		// Parent p; child left=p*2, child right=p*2+1
		std::vector<std::uint32_t> tree{};
		std::uint64_t n_data{ 0 };

		std::uint8_t const max_bit_length = 15;

		Utility::Bitstream::Read& bit_stream;

	public:

		Huffman() = delete;

		Huffman(
			std::vector<std::uint32_t> const& symbol_frequency,
			Utility::Bitstream::Read& bit_stream
		) : bit_stream( bit_stream )
		{
			std::uint32_t const n_codes = symbol_frequency.size();

			std::vector<std::uint32_t> code_tree( n_codes );

			// Set all entries to "unused"
			tree.resize( n_codes * 2, UINT32_MAX );

			// Count the occurrence of each symbol bit length
			std::vector<std::uint32_t> bit_length_count( max_bit_length + 1, 0 );
			for ( std::uint32_t i{ 0 }; i < n_codes; ++i )
				++bit_length_count[symbol_frequency[i]];

			std::vector<std::uint32_t> next_code( max_bit_length + 1, 0 );
			for ( std::uint8_t i{ 0 }; i < max_bit_length; ++i )
				next_code[i + 1] = ( next_code[i] + bit_length_count[i] ) * 2;

			// Generate the codes
			for ( std::uint32_t i{ 0 }; i < n_codes; ++i )
				if ( symbol_frequency[i] > 0 )
					code_tree[i] = next_code[symbol_frequency[i]]++;

			// Generate the Huffman tree
			std::uint32_t index_tree{ 0 };
			std::uint32_t node_filled{ 0 };
			for ( std::uint32_t n{ 0 }; n < n_codes; ++n )
				for ( std::uint32_t i{ 0 }; i < symbol_frequency[n]; ++i ) {
					if ( index_tree + 2 > n_codes ) {
						journal.error( "Huffman tree is invalid." );
						return;
					}

					std::uint8_t const bit = ( code_tree[n] >> ( symbol_frequency[n] - i - 1 ) ) & 1;

					if ( tree[index_tree * 2 + bit] == UINT32_MAX )
						if ( i + 1 == symbol_frequency[n] ) {
							tree[index_tree * 2 + bit] = n;
							index_tree = 0;
						}
						else {
							tree[index_tree * 2 + bit] = ++node_filled + n_codes;
							index_tree = node_filled;
						}
					else
						index_tree = tree[index_tree * 2 + bit] - n_codes;
				}

			n_data = tree.size() >> 1;
		};

		// Decode a symbol from a bitstream
		std::optional<std::uint16_t> decode() override {
			std::uint32_t tree_index{ 0 };
			while ( tree_index < n_data ) {
				std::uint32_t value = tree[tree_index * 2 + bit_stream.bits( 1 )];
				if ( value < n_data )
					return value;
				tree_index = value - n_data;
			}
			return std::nullopt;
		};

		bool is_valid() const override { return n_data > 0; };

	};

	// Create a Huffman with fixed length symbol frequency
	[[maybe_unused]] static Huffman HuffmanLength(
		Utility::Bitstream::Read& bit_stream
	) {
		std::vector<std::uint32_t> length_codes( 288, 8 ); // size 288, filled with 8

		for ( std::uint16_t i{ 144 }; i < 256; ++i )
			length_codes[i] = 9;
		for ( std::uint16_t i{ 256 }; i < 280; ++i )
			length_codes[i] = 7;

		return Huffman( length_codes, bit_stream );
	};

	// Create a Huffman with fixed distance symbol frequency
	[[maybe_unused]] static Huffman HuffmanDistance(
		Utility::Bitstream::Read& bit_stream
	) {
		std::vector<std::uint32_t> distance_codes( 32, 5 );
		return Huffman( distance_codes, bit_stream );
	};

};
