#pragma once

#include "ZipFile.hpp"

#include <cstddef>
#include <string>
#include <stdexcept>

#include <zip.h>

namespace Rapid {

class ZipT
{
	private:
	zip * mZip;

	public:
	ZipT(std::string const & Path, int Flags);
	~ZipT();

	std::size_t getNumEntries() const;

	// Calls Functor with the file at Index, directories are skipped
	template<typename FunctorT>
	void readFile(std::size_t Index, FunctorT Functor)
	{
		struct zip_stat Stat;
		auto Error = zip_stat_index(mZip, Index, 0, &Stat);
		if (Error != 0) throw std::runtime_error{"Error reading zip"};
		auto Length = std::char_traits<char>::length(Stat.name);
		if (Length == 0 || Stat.name[Length - 1] == '/') return;
		auto File = ZipFileT{Stat.name, zip_fopen_index(mZip, Index, 0)};
		Functor(File);
	}
};

}
