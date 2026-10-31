#include "Md5.hpp"

#include <stdexcept>

#include <openssl/evp.h>

namespace Rapid {

Md5T::Md5T()
:
	mContext{EVP_MD_CTX_new()}
{
	if (mContext == nullptr || EVP_DigestInit_ex(mContext, EVP_md5(), nullptr) != 1)
	{
		EVP_MD_CTX_free(mContext);
		throw std::runtime_error{"Error initializing MD5"};
	}
}

Md5T::~Md5T()
{
	EVP_MD_CTX_free(mContext);
}

void Md5T::update(void const * Buffer, std::size_t Length)
{
	if (EVP_DigestUpdate(mContext, Buffer, Length) != 1) throw std::runtime_error{"Error updating MD5"};
}

DigestT Md5T::final()
{
	DigestT Digest;
	if (EVP_DigestFinal_ex(mContext, Digest.Buffer, nullptr) != 1) throw std::runtime_error{"Error finalizing MD5"};
	return Digest;
}

}
