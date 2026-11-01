#pragma once

#include "FileEntry.hpp"
#include "Store.hpp"

#include <cstddef>

namespace Rapid {

// Adds the file to the pool, unless the pool already has one with the same content
FileEntryT addPoolFile(StoreT & Store, void const * Data, std::size_t Size);

}
