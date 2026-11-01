#include "Store.hpp"

#include "Hex.hpp"
#include "String.hpp"

#include <array>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include <sys/stat.h>
#include <sys/types.h>

namespace Rapid {

StoreT::StoreT(std::string const & Root)
:
	mRoot{Root},
	mPoolCompressionLevel{9}
{}

namespace {

void touchDirectory(std::string const & Path)
{
	struct stat Stats;
	auto Error = stat(Path.c_str(), &Stats);

	if (Error == -1)
	{
		if (errno == ENOENT)
		{
			Error = mkdir(Path.c_str(), 0755);
			if (Error != 0) throw std::runtime_error{"Error creating directory: " + Path};
			return;
		}
		else throw std::runtime_error{"Error creating directory: " + Path};
	}

	if (!S_ISDIR(Stats.st_mode)) throw std::runtime_error{"Error creating directory: is a file:" + Path};
}

}

// This only needs to be called if the library user want to do writing to the pool
void StoreT::init()
{
	// Gzip level for new pool files only, metadata files are tiny and keep their level
	auto Level = std::getenv("RAPIDTOOLS_COMPRESSION_LEVEL");
	if (Level != nullptr)
	{
		int Value = -1;
		try
		{
			Value = std::stoi(Level);
		}
		catch (std::logic_error const &) {}
		if (Value < 0 || Value > 9) throw std::runtime_error{std::string{"Invalid RAPIDTOOLS_COMPRESSION_LEVEL: '"} + Level + "' (expected 0-9)"};
		mPoolCompressionLevel = Value;
	}

	std::random_device Device;
	mEngine.seed(Device());

	std::string Scratch = mRoot;
	std::size_t RootSize = Scratch.size();

	touchDirectory(Scratch);
	touchDirectory(concatAt(Scratch, RootSize, "/temp"));
	touchDirectory(concatAt(Scratch, RootSize, "/pool"));
	touchDirectory(concatAt(Scratch, RootSize, "/packages"));
	touchDirectory(concatAt(Scratch, RootSize, "/last"));
	touchDirectory(concatAt(Scratch, RootSize, "/last-git"));
	touchDirectory(concatAt(Scratch, RootSize, "/builds"));

	concatAt(Scratch, RootSize, "/pool/  ");
	std::size_t PoolSize = Scratch.size();
	for (std::size_t I = 0; I < 16; ++I)
	{
		Scratch[PoolSize - 2] = Hex::EncodeTable[I];
		for (std::size_t J = 0; J < 16; ++J)
		{
			Scratch[PoolSize - 1] = Hex::EncodeTable[J];
			touchDirectory(Scratch);
		}
	}
}

int StoreT::getPoolCompressionLevel() const
{
	return mPoolCompressionLevel;
}

std::string StoreT::getTempPath()
{
	unsigned char Random[8];
	std::lock_guard<std::mutex> Lock{mMutex};
	for (std::size_t Index = 0; Index < 8; ++Index) Random[Index] = mDistribution(mEngine);
	std::array<char, 16> Hexed;
	Hex::encode(Hexed.data(), Random, 8);
	return concat(mRoot, "/temp/", Hexed);
}

std::string StoreT::getSdpPath(DigestT const & Digest) const
{
	std::array<char, 32> Hexed;
	Hex::encode(Hexed.data(), Digest.Buffer, 16);
	return concat(mRoot, "/packages/", Hexed, ".sdp");
}

std::string StoreT::getPoolPath(DigestT const & Digest) const
{
	std::array<char, 2> Prefix;
	std::array<char, 30> Hexed;
	Hex::encode(Prefix.data(), Digest.Buffer, 1);
	Hex::encode(Hexed.data(), Digest.Buffer + 1, 15);
	return concat(mRoot, "/pool/", Prefix, '/', Hexed, ".gz");
}

bool StoreT::hasPoolFile(DigestT const & Digest) const
{
	auto Path = getPoolPath(Digest);
	struct stat Stats;
	auto Error = stat(Path.c_str(), &Stats);
	if (Error == 0) return true;
	if (errno == ENOENT) return false;
	throw std::runtime_error{"Error checking pool file: " + Path};
}

std::string StoreT::getVersionsPath() const
{
	return concat(mRoot, "/versions.gz");
}

std::string StoreT::getLastPath(std::string const & Prefix) const
{
	return concat(mRoot, "/last/", Prefix, ".gz");
}

std::string StoreT::getLastGitPath(std::string const & Prefix) const
{
	return concat(mRoot, "/last-git/", Prefix, ".gz");
}

std::string StoreT::getBuildPath(std::string const & Prefix, std::string Version) const
{
	// Replace spaces with underscores
	for (auto & Char : Version)
	{
		if (Char == ' ') Char = '_';
	}

	return concat(mRoot, "/builds/", Prefix, '-', Version, ".sdz");
}

}
