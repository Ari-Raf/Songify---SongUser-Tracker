/*
Ari Rrafshi
November 18th, 2026
INFO - 3135
*/

#include "cSongArray.h"
#include <new>
#include <climits>

// CONSTRUCTOR
cSongArray::cSongArray() {
	//initialize the attributes
	this->m_pSongs = nullptr;
	this->m_size = 0;
	this->m_capacity = 0;
}//end constructor


// DESTRUCTOR
cSongArray::~cSongArray() {
	//delete the array of songs
	delete[] this->m_pSongs;
}//end destructor


// RESIZE
bool cSongArray::resize(unsigned int newCapacity) {
	//if the new capacity is less than or equal to the current capacity, return false
	if (newCapacity <= this->m_capacity) {
		return false;
	}

	//create a new array of songs with the new capacity
	cSong* pNewSongs = new (std::nothrow)cSong[newCapacity];

	//check for memory allocation failure
	if (pNewSongs == nullptr) {
		return false;
	}

	//copy the existing songs to the new array
	for (unsigned int i = 0; i < this->m_size; i++) {
		pNewSongs[i] = this->m_pSongs[i];
	}//end floop

	//delete the old array of songs
	delete[] this->m_pSongs;

	//update the attributes
	this->m_pSongs = pNewSongs;
	this->m_capacity = newCapacity;

	return true;
}//end resize


// ADD
bool cSongArray::add(const cSong& newSong) {
	//if the array is full, resize it
	if (this->m_size >= this->m_capacity) {
		unsigned int newCapacity = 10;

		//check if the capacity would overflow
		if (this->m_capacity > UINT_MAX / 2) {
			return false;
		}

		//double capacity if the array isn't 0.
		if (this->m_capacity > 0) {
			newCapacity = this->m_capacity * 2;
		}

		if (!this->resize(newCapacity)) {
			return false;
		}
	}
	//add the new song to the array & update the num of songs
	this->m_pSongs[this->m_size] = newSong;
	this->m_size++;
	return true;
}//end add


// REMOVE
bool cSongArray::remove(unsigned int index) {
	//if the index is out of bounds, return false
	if (index >= this->m_size) {
		return false;
	}
	//shift the songs down to fill the gap
	for (unsigned int i = index; i < this->m_size - 1; i++) {
		this->m_pSongs[i] = this->m_pSongs[i + 1];
	}//end for loop

	//decrement the size
	this->m_size--;
	return true;
}//end remove


// GET SONG
bool cSongArray::getSong(unsigned int index, cSong& song) const {
	//if the index is out of bounds, return false
	if (index >= this->m_size) {
		return false;
	}

	//copy the song at the index to the output parameter
	song = this->m_pSongs[index];
	return true;
}//end getSong

// SET SONG
bool cSongArray::setSong(unsigned int index, const cSong& song) {
	//if the index is out of bounds, return false
	if (index >= this->m_size) {
		return false;
	}
	//copy the song to the array at the index
	this->m_pSongs[index] = song;
	return true;
}//end setSong

// GET SIZE
unsigned int cSongArray::getSize() const {
	return this->m_size;
}//end getSize