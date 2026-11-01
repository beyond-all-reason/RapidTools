#pragma once

#include "Md5.hpp"

#include <mutex>
#include <random>

namespace Rapid {

class StoreT
{
	private:
	std::string mRoot;
	std::mutex mMutex;
	std::default_random_engine mEngine;
	std::uniform_int_distribution<unsigned char> mDistribution;
	int mPoolCompressionLevel;

	public:
	StoreT(std::string const & Root);

	void init();
	int getPoolCompressionLevel() const;
	std::string getTempPath();
	std::string getSdpPath(DigestT const & Digest) const;
	std::string getPoolPath(DigestT const & Digest) const;
	bool hasPoolFile(DigestT const & Digest) const;
	std::string getVersionsPath() const;
	std::string getLastPath(std::string const & Prefix) const;
	std::string getLastGitPath(std::string const & Prefix) const;
	std::string getBuildPath(std::string const & Prefix, std::string Version) const;
};

}
