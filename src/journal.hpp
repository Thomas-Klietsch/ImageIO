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
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>

// *** Define class (inheritance disabled)

// A basic, and thread safe, text logger.
class Journal final {

public:

	// Log level
	// As a class to prevent boolean combinations of values
	enum class Level : std::uint8_t {
		System = 0,
		Error = 1,
		Warning = 2,
		Info = 3,
		Debug = 4
	};

private:

	// File handling
	std::ofstream file;
	bool f_open_file{ false };

	// File output if set to true, and f_open_file is true
	bool f_log_file{ false };
	// Terminal output if set to true
	bool f_log_terminal{ false };

	// Log level, with default log level set to error
	Journal::Level level{ Journal::Level::Error };

	// Log line prefix text
	std::string const prefix[5]{
		// Always available if output is enabled
		"system",
		"error",
		"warning",
		"info",
		"debug" };

	// Thread safety
	std::mutex mutex;

public:

	// Create singleton
	static Journal& get_instance() {
		static Journal instance;
		return instance;
	};

	// Log, with optional level (default is info/3)
	void operator () (
		std::string const& text,
		Journal::Level const a_level = Level::Info )
	{
		// Huzzah, a chance to do nothing
		if ( a_level > level )
			return;

		// This is a thread safe construction, creating it now
		// reduces the time the lock is in used.
		std::string const line = '['
			+ prefix[static_cast<std::uint8_t>( a_level )]
			+ "] " + text + '\n';

		// Lock to a single thread, unlocks at end of scope
		std::lock_guard<std::mutex> lock( mutex );
		if ( f_log_file )
			file << line;
		if ( f_log_terminal )
			std::cout << line;
	}; // End of scope

	// Log level 0
	void system( std::string const& text ) { operator()( text, Level::System ); };

	// Log level 1
	void error( std::string const& text ) { operator()( text, Level::Error ); };

	// Log level 2
	void warning( std::string const& text ) { operator()( text, Level::Warning ); };

	// Log level 3
	void info( std::string const& text ) { operator()( text, Level::Info ); };

	// Log level 4
	void debug( std::string const& text ) { operator()( text, Level::Debug ); };

	// Set the logging level,
	// will log at and below level selected.
	// System = 0,
	// Error = 1,
	// Warning = 2,
	// Info = 3,
	// Debug = 4
	void set_level(
		Journal::Level const a_level
	) {
		// Thread safe construction
		std::string const line = "[system] Log level set to "
			+ prefix[static_cast<std::uint8_t>( a_level )]
			+ '\n';

		std::lock_guard<std::mutex> lock( mutex );

		level = a_level;
		if ( f_log_file )
			file << line;
		if ( f_log_terminal )
			std::cout << line;
	};

	// Enable/disable file log output
	void set_log_file(
		bool const f_set
	) {
		// Can not enable file logging without an open file
		if ( !f_open_file && f_set ) {
			if ( f_log_terminal ) {
				std::lock_guard<std::mutex> lock( mutex );

				std::cout << "[system] Could not open \"journal.txt\". Log to file is disabled.\n";
			} // End of scope
			return;
		}

		// Only log on state change
		if ( f_log_file != f_set ) {
			std::string const line = "[system] File log output is "
				+ ( f_set ? std::string( "enabled.\n" ) : std::string( "disabled.\n" ) );

			std::lock_guard<std::mutex> lock( mutex );

			f_log_file = f_set;
			file << line;
			if ( f_log_terminal )
				std::cout << line;
		}
	};

	// Enable/disable terminal log output
	void set_log_terminal(
		bool const f_set
	) {
		// Only log on state change
		if ( f_log_terminal != f_set ) {
			std::string const line = "[system] Terminal log output is "
				+ ( f_set ? std::string( "enabled.\n" ) : std::string( "disabled.\n" ) );

			std::lock_guard<std::mutex> lock( mutex );

			f_log_terminal = f_set;
			if ( f_log_file )
				file << line;
			std::cout << line;
		}
	};

protected:

	// Hide all constructors and deconstructor from outside access,
	// to facilitate the singleton method.

	Journal() {
		file.open( "journal.txt", std::ios::trunc );

		if ( !file.is_open() )
			std::cout << "Could not open \"journal.txt\". Log to file is disabled.\n" << std::flush;
		else {
			f_open_file = true;
			// Enabled only if file is open
			f_log_file = true;
		}

		f_log_terminal = true;
	};

	~Journal() {
		// Treated as an interrupt, so locked instantly
		std::lock_guard<std::mutex> lock( mutex );
		std::string const line = "[system] Journal logging is terminated.\n";
		if ( f_log_file )
			file << line;
		if ( f_log_terminal )
			std::cout << line;

		level = Level::System;
		f_log_terminal = false;
		if ( f_open_file ) {
			f_open_file = false;
			file.close();
		}
	};

	// Delete copy and move constructors, and assign operators
	Journal( Journal const& ) = delete; // Copy construct
	Journal( Journal&& ) = delete; // Move construct
	Journal& operator = ( Journal const& ) = delete; // Copy assign
	Journal& operator = ( Journal&& ) = delete; // Move assign

};

// *** Create singleton journal (for global use)

// Log text to file and/or terminal
Journal& journal = Journal::get_instance();
