#pragma once

#include <cstdlib>

#include <openssl/types.h>

namespace Rapid {

struct DigestT
{
	unsigned char Buffer[16];
};

class Md5T
{
	private:
	EVP_MD_CTX * mContext;

	public:
	Md5T();
	~Md5T();
	Md5T(Md5T const &) = delete;
	Md5T & operator =(Md5T const &) = delete;

	void update(void const * Buffer, std::size_t Length);
	DigestT final();
};

}
