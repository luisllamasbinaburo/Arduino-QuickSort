//Copyright (c) 2016 Luis Llamas 
//www.luisllamas.es
//
//This library is free software: you can redistribute it and/or modify
//it under the terms of the GNU General Public License as published by
//the Free Software Foundation, either version 3 of the License, or
//(at your option) any later version.
//
//This library is distributed in the hope that it will be useful,
//but WITHOUT ANY WARRANTY; without even the implied warranty of
//MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//GNU General Public License for more details.
//
//You should have received a copy of the GNU General Public License
//along this library. If not, see <http://www.gnu.org/licenses/>.

#ifndef _QuickSortLib_h
#define _QuickSortLib_h

#include <stddef.h>

template <typename T>
class QuickSort
{
public:
	static void SortAscending(T* arr, const size_t left, const size_t right);
	static void SortDescending(T* arr, const size_t left, const size_t right);
	// Retained for compatibility with existing sketches.
	static void SortDescencing(T* arr, const size_t left, const size_t right);

private:
	static void Sort(T* data, size_t left, size_t right, bool ascending);
};


template <typename T>
void QuickSort<T>::SortAscending(T* data, const size_t left, const size_t right)
{
	Sort(data, left, right, true);
}

template <typename T>
void QuickSort<T>::SortDescending(T* data, const size_t left, const size_t right)
{
	Sort(data, left, right, false);
}

template <typename T>
void QuickSort<T>::SortDescencing(T* data, const size_t left, const size_t right)
{
	SortDescending(data, left, right);
}

template <typename T>
void QuickSort<T>::Sort(T* data, size_t left, size_t right, bool ascending)
{
	if (data == NULL) return;
	while (left < right)
	{
		size_t i = left;
		size_t j = right;
		const T pivot = data[left + (right - left) / 2];
		bool leftExhausted = false;
		for (;;)
		{
			// The pivot acts as a sentinel for both scans.
			while (ascending ? data[i] < pivot : pivot < data[i]) ++i;
			while (ascending ? pivot < data[j] : data[j] < pivot) --j;
			if (i > j) break;
			const T temporary = data[i];
			data[i] = data[j];
			data[j] = temporary;
			++i;
			// Do not decrement an unsigned index below the current range.
			if (j == left)
			{
				leftExhausted = true;
				break;
			}
			--j;
			if (i > j) break;
		}

		const size_t leftSize = leftExhausted ? 0 : j - left + 1;
		const size_t rightSize = i <= right ? right - i + 1 : 0;
		// Recurse into the smaller partition; iterate over the larger one.
		// This bounds stack depth even when partition sizes are unbalanced.
		if (leftSize < rightSize)
		{
			if (leftSize > 1) Sort(data, left, j, ascending);
			left = i;
		}
		else
		{
			if (rightSize > 1) Sort(data, i, right, ascending);
			if (leftExhausted) return;
			right = j;
		}
	}
}
#endif
