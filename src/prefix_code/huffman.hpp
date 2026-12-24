#pragma once

#include <cstdint>
#include <optional>

#include "../prefix_code/polymorphic.hpp"
#include "../utility/bit_stream.hpp"

namespace PrefixCode::Huffman {

	class Fixed final : public Polymorphic {

	private:

		Utility::Bitstream::Read& bit_stream;

	public:

		Fixed() = delete;

		Fixed(
			Utility::Bitstream::Read& bit_stream
		) :bit_stream( bit_stream )
		{};

		// Decode a symbol from a bitstream
		std::optional<std::uint16_t> decode() override {
			return std::nullopt; // DEV
		};

	};

};
