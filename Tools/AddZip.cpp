#include "Rapid/Parallel.hpp"
#include "Rapid/PoolArchive.hpp"
#include "Rapid/PoolFile.hpp"
#include "Rapid/Store.hpp"
#include "Rapid/Versions.hpp"
#include "Rapid/Zip.hpp"
#include "Rapid/ZipFile.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <omp.h>

#include <sys/types.h>
#include <sys/stat.h>

namespace {

using namespace Rapid;

void addZip(
	std::string StorePath,
	std::string ZipPath,
	char const * const * Tags, std::size_t NumTags)
{
	StoreT Store{StorePath};
	Store.init();

	PoolArchiveT Archive{Store};

	// Add all files in parallel, libzip archives must not be shared between threads
	std::vector<std::unique_ptr<ZipT>> Zips(omp_get_max_threads());
	Zips[0] = std::make_unique<ZipT>(ZipPath, 0);
	std::vector<std::optional<std::pair<std::string, FileEntryT>>> Files(Zips[0]->getNumEntries());
	parallelFor(Files.size(), [&](std::size_t I)
	{
		auto & Zip = Zips[omp_get_thread_num()];
		if (!Zip) Zip = std::make_unique<ZipT>(ZipPath, 0);
		Zip->readFile(I, [&](ZipFileT const & File)
		{
			std::string Data;
			File.cat([&](char const * Buffer, std::size_t Length)
			{
				Data.append(Buffer, Length);
			});
			Files[I].emplace(File.getName(), addPoolFile(Store, Data.data(), Data.size()));
		});
	});
	for (auto const & File : Files)
	{
		if (File) Archive.add(File->first, File->second);
	}

	// Save archive and tag it
	VersionsT Versions{Store};
	Versions.load();
	auto Entry = Archive.save();
	for (std::size_t I = 0; I != NumTags; ++I) Versions.add(Tags[I], Entry);
	Versions.save();
}

}

int main(int argc, char const * const * argv, char const * const * env)
{
	umask(0002);

	if (argc < 3)
	{
		std::cerr << "Usage: " << argv[0] << " <Store Path> <Zip Path> [Tag1] ...\n\n";
		std::cerr << "- RAPIDTOOLS_COMPRESSION_LEVEL environment variable sets the gzip level (0-9) of new pool files, 9 by default\n";
		std::cerr << "- OMP_NUM_THREADS environment variable sets the number of threads, one per CPU by default\n";
		return 1;
	}

	try
	{
		addZip(argv[1], argv[2], argv + 3, argc - 3);
	}
	catch (std::exception const & Exception)
	{
		std::cerr << Exception.what() << "\n";
		return 1;
	}
}
