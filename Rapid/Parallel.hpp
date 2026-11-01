#pragma once

#include <cstddef>
#include <exception>

namespace Rapid {

// Runs Functor(Index) for every index on OpenMP threads, rethrows the first exception
template<typename FunctorT>
void parallelFor(std::size_t Count, FunctorT Functor)
{
	std::exception_ptr Error;

	#pragma omp parallel for schedule(dynamic)
	for (std::size_t Index = 0; Index < Count; ++Index)
	{
		// Exceptions must not leave an OpenMP region
		try
		{
			Functor(Index);
		}
		catch (...)
		{
			#pragma omp critical(RapidParallelForError)
			if (!Error) Error = std::current_exception();
		}
	}

	if (Error) std::rethrow_exception(Error);
}

}
