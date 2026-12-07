#ifndef _cSongArray_HG_
#define _cSongArray_HG_

/*
Ari Rrafshi
November 18th, 2026
INFO - 3135
*/

#include "cSong.h"

class cSongArray {
private:
	// ATTRIBUTES
	cSong* m_pSongs;
	unsigned int m_size;
	unsigned int m_capacity;

	// FUNCTIONS
	bool resize(unsigned int newCapacity);
public:

	// CONSTRUCTOR / DESTRUCTOR
	cSongArray();
	~cSongArray();


	// OPERATIONS
	bool add(const cSong& newSong);
	bool remove(unsigned int index);


	// GETTERS / SETTERS
	bool getSong(unsigned int index, cSong& song) const;
	bool setSong(unsigned int index, const cSong& song);

	unsigned int getSize() const;

};//end class
#endif