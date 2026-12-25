#pragma once

#include <cstdint>
#include <optional>

namespace PrefixCode {

	class Polymorphic {

	public:

		Polymorphic() {};

		// Decode a symbol from a bitstream
		virtual std::optional<std::uint16_t> decode() = 0;

		// Encode a symbol to a bitstream
		// TODO virtual void encode( std::uint16_t const symbol ) = 0;

		virtual bool is_valid() const = 0;

	};

};
