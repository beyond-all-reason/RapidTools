#include "PoolFile.hpp"

#include "Crc32.hpp"
#include "Md5.hpp"
#include "TempFile.hpp"

namespace Rapid {

FileEntryT addPoolFile(StoreT & Store, void const * Data, std::size_t Size)
{
	Md5T Md5;
	Md5.update(Data, Size);
	Crc32T Crc;
	Crc.update(Data, Size);

	FileEntryT Entry;
	Entry.Digest = Md5.final();
	Entry.Checksum = Crc.final();
	Entry.Size = Size;

	// Pool files are content addressed, so an existing one is already identical
	if (Store.hasPoolFile(Entry.Digest)) return Entry;

	TempFileT TempFile{Store, Store.getPoolCompressionLevel()};
	TempFile.getOut().write(Data, Size);
	TempFile.commit(Store.getPoolPath(Entry.Digest));
	return Entry;
}

}
