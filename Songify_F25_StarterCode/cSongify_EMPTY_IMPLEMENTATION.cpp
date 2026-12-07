#include "cSongify.h"
#include <new>

// Michael Feeney, 2025
// mfeeney (at) fanshawec.ca
//


/*
Ari Rrafshi
November 18th, 2026
INFO - 3135
*/


// CONSTRUCTOR
cSongify::cSongify() {
	//initialize
	this->m_pUserHead = nullptr;
	this->m_pUserTail = nullptr;
}


// DESTRUCTOR
cSongify::~cSongify() {
	//start at beginning of linked list
	sUserNode* pCurrentUser = this->m_pUserHead;

	//loop through each node, deleting song library and then user node
	while (pCurrentUser != nullptr) {
		sUserNode* pNextUser = pCurrentUser->pNext;

		//delete song library for this user
		sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

		while (pCurrentSong != nullptr) {
			sSongLibraryNode* pSongNext = pCurrentSong->pNext;
			delete pCurrentSong;
			pCurrentSong = pSongNext;
		}//end inner while loop

		//delete user node
		delete pCurrentUser;
		pCurrentUser = pNextUser;

	}//end while loop
	
	//delete linked list pointers 
	this->m_pUserHead = nullptr;
	this->m_pUserTail = nullptr;
}//end destructor



bool cSongify::AddUser(cPerson newPerson, std::string& errorString) {
	//start at begining of list
	sUserNode* pCurrentUser = this->m_pUserHead;

	//check if user already exists
	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == newPerson.getSongifyUniqueUserID()) {
			errorString = "User already exists.";
			return false;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//create a new user node
	sUserNode* pNewUser = new sUserNode{
		newPerson,	//person
		nullptr,	//pSongLibraryHead
		nullptr,	//pSongLibraryTail
		nullptr,	//pNext
		this->m_pUserTail	//pPrev
	};

	//add new user to linked list
	if (this->m_pUserTail != nullptr) {
		this->m_pUserTail->pNext = pNewUser;
	}
	else {
		this->m_pUserHead = pNewUser;
	}

	this->m_pUserTail = pNewUser;

	return true;
}

// Returns false if not found
bool cSongify::FindUser(unsigned int SongifyID, cPerson& foundPerson) {
	// search user by finding  user by SongifyID
	return this->FindUserBySongifyID(SongifyID, foundPerson);
}//end FindUser


// Returns false if not found OR there's more than one user (which shouldn't happen, anyway...)
bool cSongify::FindUserBySIN(unsigned int SIN, cPerson& foundPerson) {

	//start at begining of list
	sUserNode* pCurrentUser = this->m_pUserHead;
	sUserNode* pFoundUser = nullptr;

	//search through linked list
	while (pCurrentUser != nullptr) {
		//check if SIN matches
		if (pCurrentUser->person.SIN == SIN) {

			//if we already found a user, then there is more than one user with this SIN
			if (pFoundUser != nullptr) 
				return false;
		
			pFoundUser = pCurrentUser;
		}

		//move to next node
		pCurrentUser = pCurrentUser->pNext;

	}//end while loop

	//check if matching user was found
	if (pFoundUser == nullptr)
		return false;

	//copy info
	foundPerson = pFoundUser->person;

	return true;
}//end FindUserBySIN



bool cSongify::FindUserBySongifyID(unsigned int SongifyID, cPerson& foundPerson) {
	//start at beginging of list
	sUserNode* pCurrentUser = this->m_pUserHead;

	//search list
	while (pCurrentUser != nullptr) {

		//check if ID matches
		if (pCurrentUser->person.getSongifyUniqueUserID() == SongifyID) {
			foundPerson = pCurrentUser->person;
			return true;
		}

		//if no match, move to next node
		pCurrentUser = pCurrentUser->pNext;

	}//end while loop

	return false;
}//end FindUserBySongifyID


// This will ++OVERWRITE++ the data contained in user 
// 
// The idea is that you'd call "FindUser" then change just what needs to be
//	changed, then call this method - thereby updating what got 
// 
// NOTE: It "finds" the user by matching BOTH the "unique Songify ID" AND the "SIN" 
//        (Social Insurance Number)
// So if either of these DON'T match (or aren't found) then it reutrns false. 



// Returns false if it can't find the person
bool cSongify::UpdateUser(cPerson& thePerson, std::string& errorString) {
	//start at beginning of list
	sUserNode* pCurrentUser = this->m_pUserHead;

	//search through linked list
	while (pCurrentUser != nullptr) {

		//check if both songify id & sin match
		if (pCurrentUser->person.getSongifyUniqueUserID() == thePerson.getSongifyUniqueUserID() && pCurrentUser->person.SIN == thePerson.SIN) {
			//update users information
			pCurrentUser->person = thePerson;

			return true;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while loop
		
	//user wasn't found at this point / no matching info
	errorString = "User was not found or information does not match.";

	return false;
}//emd UpdateUser



// Returns false if it can't find the person
bool cSongify::DeleteUser(unsigned int SongifyUserID, std::string& errorString) {

	//start at beginning of user linked list
	sUserNode* pCurrentUser = this->m_pUserHead;

	//search through linked list
	while (pCurrentUser != nullptr) {

		//check if user ID matches
		if (pCurrentUser->person.getSongifyUniqueUserID() == SongifyUserID) {

			//delete users personal song library
			sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

			while (pCurrentSong != nullptr) {
				sSongLibraryNode* pNextSong = pCurrentSong->pNext;

				delete pCurrentSong;

				pCurrentSong = pNextSong;
			}//end inner while loop

			//connect previous user to next user
			if (pCurrentUser->pPrev != nullptr) {
				pCurrentUser->pPrev->pNext = pCurrentUser->pNext;
			}
			else {
				this->m_pUserHead = pCurrentUser->pNext;
			}

			//connect next user to previous user
			if (pCurrentUser->pNext != nullptr) {
				pCurrentUser->pNext->pPrev = pCurrentUser->pPrev;
			}
			else {
				this->m_pUserTail = pCurrentUser->pPrev;
			}

			//delete  user node
			delete pCurrentUser;

			return true;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;

	}//end while loop

	//user was not found
	errorString = "User not found.";

	return false;
}//end DeleteUser


// Returns false if these don't work
// 
// ---------------------------------------------------------------------
// This returns a ++COPY++ of the users library. 
// The CALLER will delete this data when done using it.
// i.e. you will have to allocate and copy the library into this array 
// ---------------------------------------------------------------------
// 
// See the cSongify.cpp file for more infomration on how this is supposed to work
// 
// It will return false if it can't find that user
// This returns a COPY of the users library, in the form of a regular dynamic array.
bool cSongify::GetUsersSongLibrary(unsigned int songifyUserID, cSong*& pLibraryArray, unsigned int& sizeOfLibary) {
	//initialize output variables
	pLibraryArray = nullptr;
	sizeOfLibary = 0;

	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == songifyUserID) {
			break;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		return false;
	}

	//count songs in users library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		sizeOfLibary++;
		pCurrentSong = pCurrentSong->pNext;
	}//end while

	//return if library is empty
	if (sizeOfLibary == 0) {
		return true;
	}

	//allocate array for library copies
	pLibraryArray = new cSong[sizeOfLibary];

	//copy songs into array
	pCurrentSong = pCurrentUser->pSongLibraryHead;

	for (unsigned int i = 0; i < sizeOfLibary; i++) {
		//find song in global catalogue
		if (!this->FindSong(pCurrentSong->songID, pLibraryArray[i])) {
			delete[] pLibraryArray;
			pLibraryArray = nullptr;
			sizeOfLibary = 0;
			return false;
		}

		//copy users song statistics
		pLibraryArray[i].rating = pCurrentSong->rating;
		pLibraryArray[i].numberOfTimesPlayed = pCurrentSong->numOfPlays;

		//move to next song
		pCurrentSong = pCurrentSong->pNext;
	}//end floop

	return true;
}//end GetUsersSongLibrary




// Song array is sorted by this user's rating, from HIGHEST to lowest
bool cSongify::GetUsersSongLibraryAscendingBySongRating(unsigned int songifyUserID, cSong*& pLibraryArray, unsigned int& sizeOfLibary) {
	//retrieve users library
	if (!this->GetUsersSongLibrary(songifyUserID, pLibraryArray, sizeOfLibary)) {
		return false;
	}

	//sort from highest rating to lowest
	for (unsigned int i = 0; i < sizeOfLibary; i++) {
		unsigned int highestIndex = i;

		for (unsigned int j = i + 1; j < sizeOfLibary; j++) {
			if (pLibraryArray[j].rating > pLibraryArray[highestIndex].rating) {
				highestIndex = j;
			}
		}//end floop

		//swap songs if needed
		if (highestIndex != i) {
			cSong temp = pLibraryArray[i];
			pLibraryArray[i] = pLibraryArray[highestIndex];
			pLibraryArray[highestIndex] = temp;
		}
	}//end floop

	return true;
}//end GetUsersSongLibraryAscendingBySongRating



// Song array is sorted by HIGHEST number of plays to lowest
bool cSongify::GetUsersSongLibraryAscendingByNumberOfPlays(unsigned int songifyUserID, cSong*& pLibraryArray, unsigned int& sizeOfLibary) {
	//retrieve users library
	if (!this->GetUsersSongLibrary(songifyUserID, pLibraryArray, sizeOfLibary)) {
		return false;
	}

	//sort from highest plays to lowest
	for (unsigned int i = 0; i < sizeOfLibary; i++) {
		unsigned int highestIndex = i;

		for (unsigned int j = i + 1; j < sizeOfLibary; j++) {
			if (pLibraryArray[j].numberOfTimesPlayed > pLibraryArray[highestIndex].numberOfTimesPlayed) {
				highestIndex = j;
			}
		}//end floop

		//swap songs if needed
		if (highestIndex != i) {
			cSong temp = pLibraryArray[i];
			pLibraryArray[i] = pLibraryArray[highestIndex];
			pLibraryArray[highestIndex] = temp;
		}
	}//end floop

	return true;
}//end GetUsersSongLibraryAscendingByNumberOfPlays



// If sortAscending = true, then returns ascending sort by LAST then FIRST names
// (false returns descending)
bool cSongify::GetUsers(cPerson*& pAllTheUsers, unsigned int& sizeOfUserArray, bool sortAscending) {
	//initialize output variables
	pAllTheUsers = nullptr;
	sizeOfUserArray = 0;

	//count users
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		sizeOfUserArray++;
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//return if there are no users
	if (sizeOfUserArray == 0) {
		return true;
	}

	//allocate array for users
	pAllTheUsers = new cPerson[sizeOfUserArray];

	//copy users into array
	pCurrentUser = this->m_pUserHead;

	unsigned int i = 0;

	for (i = 0; i < sizeOfUserArray && pCurrentUser != nullptr; i++) {
		pAllTheUsers[i] = pCurrentUser->person;
		pCurrentUser = pCurrentUser->pNext;
	}//end floop

	//check if all users were copied
	if (i != sizeOfUserArray) {
		delete[] pAllTheUsers;
		pAllTheUsers = nullptr;
		sizeOfUserArray = 0;
		return false;
	}

	//sort users by last name and then first name
	for (unsigned int i = 0; i < sizeOfUserArray; i++) {
		unsigned int selectedIndex = i;

		for (unsigned int j = i + 1; j < sizeOfUserArray; j++) {
			bool comesBefore = false;

			if (sortAscending) {
				if (pAllTheUsers[j].last < pAllTheUsers[selectedIndex].last ||
					(pAllTheUsers[j].last == pAllTheUsers[selectedIndex].last &&
						pAllTheUsers[j].first < pAllTheUsers[selectedIndex].first)) {
					comesBefore = true;
				}
			}
			else {
				if (pAllTheUsers[j].last > pAllTheUsers[selectedIndex].last ||
					(pAllTheUsers[j].last == pAllTheUsers[selectedIndex].last &&
						pAllTheUsers[j].first > pAllTheUsers[selectedIndex].first)) {
					comesBefore = true;
				}
			}

			if (comesBefore) {
				selectedIndex = j;
			}
		}//end floop

		//swap users if needed
		if (selectedIndex != i) {
			cPerson temp = pAllTheUsers[i];
			pAllTheUsers[i] = pAllTheUsers[selectedIndex];
			pAllTheUsers[selectedIndex] = temp;
		}
	}//end floop

	return true;
}//end GetUsers



// Sorded ASCENDING by Songify ID
bool cSongify::GetUsersByID(cPerson*& pAllTheUsers, unsigned int& sizeOfUserArray) {
	//initialize output variables
	pAllTheUsers = nullptr;
	sizeOfUserArray = 0;

	//count users
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		sizeOfUserArray++;
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//return if there are no users
	if (sizeOfUserArray == 0) {
		return true;
	}

	//allocate array for users
	pAllTheUsers = new cPerson[sizeOfUserArray];

	//copy users into array
	pCurrentUser = this->m_pUserHead;

	for (unsigned int i = 0; i < sizeOfUserArray; i++) {
		pAllTheUsers[i] = pCurrentUser->person;
		pCurrentUser = pCurrentUser->pNext;
	}//end floop

	//sort users by Songify ID
	for (unsigned int i = 0; i < sizeOfUserArray; i++) {
		unsigned int lowestIndex = i;

		for (unsigned int j = i + 1; j < sizeOfUserArray; j++) {
			if (pAllTheUsers[j].getSongifyUniqueUserID() < pAllTheUsers[lowestIndex].getSongifyUniqueUserID()) {
				lowestIndex = j;
			}
		}//end floop

		//swap users if needed
		if (lowestIndex != i) {
			cPerson temp = pAllTheUsers[i];
			pAllTheUsers[i] = pAllTheUsers[lowestIndex];
			pAllTheUsers[lowestIndex] = temp;
		}
	}//end floop

	return true;
}//end GetUsersByID


// If an identical song is added, it's ignored.
bool cSongify::AddSong(cSong newSong, std::string& errorString) {
	cSong foundSong;

	//check if song already exists, checks artist, title & ID
	if (this->FindSong(newSong.name, newSong.artist, foundSong)
		|| this->FindSong(newSong.getUniqueID(), foundSong)) {
		return true;
	}

	//add song to global catalogue
	if (!this->m_songCatalogue.add(newSong)) {
		errorString = "Unable to add song to catalogue.";
		return false;
	}

	return true;
}//end AddSong



// This finds a match, based on the "unique ID", and overwrites the data. 
bool cSongify::UpdateSong(cSong theSong, std::string& errorString) {
	//get number of songs in catalogue
	unsigned int songCount = this->m_songCatalogue.getSize();

	//search song catalogue
	for (unsigned int i = 0; i < songCount; i++) {
		cSong currentSong;

		//get song at current index
		if (this->m_songCatalogue.getSong(i, currentSong)) {

			//check if unique ID matches
			if (currentSong.getUniqueID() == theSong.getUniqueID()) {

				//replace existing song information
				theSong.rating = 0;
				theSong.numberOfTimesPlayed = 0;

				this->m_songCatalogue.setSong(i, theSong);

				return true;
			}
		}
	}//end floop

	//song was not found
	errorString = "Song not found.";

	return false;
}//end UpdateSong

// ************************************************************************
// NOTE: Deleting the song deletes it from ALL users that have this song!!!
// ************************************************************************
bool cSongify::DeleteSong(unsigned int UniqueSongID, std::string& errorString) {
	unsigned int songIndex = 0;
	bool songFound = false;

	//find song in global catalogue
	for (unsigned int i = 0; i < this->m_songCatalogue.getSize(); i++) {
		cSong currentSong;

		if (this->m_songCatalogue.getSong(i, currentSong)) {
			if (currentSong.getUniqueID() == UniqueSongID) {
				songIndex = i;
				songFound = true;
				break;
			}
		}
	}//end floop

	//check if song exists
	if (!songFound) {
		errorString = "Song not found.";
		return false;
	}

	//remove song from global catalogue
	this->m_songCatalogue.remove(songIndex);

	//search through all users
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {

		//search users personal library
		sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

		while (pCurrentSong != nullptr) {

			//save current node and next node
			sSongLibraryNode* pSongToDelete = pCurrentSong;
			sSongLibraryNode* pNextSong = pSongToDelete->pNext;

			//move to next song before deleting current node
			pCurrentSong = pNextSong;

			//check if song ID matches
			if (pSongToDelete->songID == UniqueSongID) {

				//save previous song
				sSongLibraryNode* pPrevSong = pSongToDelete->pPrev;

				//connect previous song to next song
				if (pPrevSong != nullptr) {
					pPrevSong->pNext = pNextSong;
				}
				else {
					pCurrentUser->pSongLibraryHead = pNextSong;
				}

				//connect next song to previous song
				if (pNextSong != nullptr) {
					pNextSong->pPrev = pPrevSong;
				}
				else {
					pCurrentUser->pSongLibraryTail = pPrevSong;
				}

				//delete song library node
				delete pSongToDelete;
			}//end if

		}//end inner while loop

		//move to next user
		pCurrentUser = pCurrentUser->pNext;

	}//end outer while loop

	return true;
}//end DeleteSong



// This associates a particular song with a particular user. 
// (Note: returns true if the song is already there)
bool cSongify::AddSongToUserLibrary(unsigned int songifyUserID, unsigned int UniqueSongID, std::string& errorString) {
	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == songifyUserID) {
			break;
		}

		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		errorString = "User not found.";
		return false;
	}


	//check if song exists in global catalogue
	cSong foundSong;

	if (!this->FindSong(UniqueSongID, foundSong)) {
		errorString = "Song not found.";
		return false;
	}

	//check if song is already in users library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		if (pCurrentSong->songID == UniqueSongID) {
			return true;
		}

		pCurrentSong = pCurrentSong->pNext;
	}//end while

	//create new song library node
	sSongLibraryNode* pNewSong = new sSongLibraryNode;

	//initialize new node
	pNewSong->songID = UniqueSongID;
	pNewSong->rating = 0;
	pNewSong->numOfPlays = 0;
	pNewSong->pNext = nullptr;
	pNewSong->pPrev = pCurrentUser->pSongLibraryTail;

	//add song to end of users library
	if (pCurrentUser->pSongLibraryTail != nullptr) {
		pCurrentUser->pSongLibraryTail->pNext = pNewSong;
	}
	else {
		pCurrentUser->pSongLibraryHead = pNewSong;
	}

	//update library tail
	pCurrentUser->pSongLibraryTail = pNewSong;

	return true;
}//end AddSongToUserLibrary



// REMOVE SONG FROM USER LIBRARY
bool cSongify::RemoveSongFromUserLibrary(unsigned int songifyUserID, unsigned int SongifySongID, std::string& errorString) {
	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == songifyUserID) {
			break;
		}

		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		errorString = "User not found.";
		return false;
	}

	//search through users song library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {

		//check if song ID match
		if (pCurrentSong->songID == SongifySongID) {

			//connect previous song to next song
			if (pCurrentSong->pPrev != nullptr) {
				pCurrentSong->pPrev->pNext = pCurrentSong->pNext;
			}
			else {
				pCurrentUser->pSongLibraryHead = pCurrentSong->pNext;
			}

			//connect next song to previous song
			if (pCurrentSong->pNext != nullptr) {
				pCurrentSong->pNext->pPrev = pCurrentSong->pPrev;
			}
			else {
				pCurrentUser->pSongLibraryTail = pCurrentSong->pPrev;
			}

			//delete song library node
			delete pCurrentSong;

			return true;
		}

		//move to next song
		pCurrentSong = pCurrentSong->pNext;

	}//end while

	//song not found in users library
	errorString = "Song not found in user's library.";

	return false;
}//end RemoveSongFromUserLibrary



// Note: this is unique TO THE USER, not the entire Songify system.
// i.e. each user has a different rating for each song.
bool cSongify::UpdateRatingOnSong(unsigned int SongifyUserID, unsigned int songUniqueID, unsigned int newRating) {
	//check if rating is valid
	if (newRating > 5) {
		return false;
	}

	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == SongifyUserID) {
			break;
		}

		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		return false;
	}

	//search through users song library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		if (pCurrentSong->songID == songUniqueID) {

			//update users song rating
			pCurrentSong->rating = newRating;

			return true;
		}

		pCurrentSong = pCurrentSong->pNext;
	}//end while

	return false;
}//end UpdateRatingOnSong




// Returns false if it can't find the song.
// (Can return optional information on errorString)
// 
// ****************************************************************************
// NOTE: This updates the "numberOfTimesPlayed" in THIS USER'S playlist-library
// ****************************************************************************
bool cSongify::GetSongToPlay(unsigned int SongifyUserID, unsigned int songUniqueID, cSong& foundSong, std::string& errorString) {
	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == SongifyUserID) {
			break;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		errorString = "User not found.";
		return false;
	}

	//search through users library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		if (pCurrentSong->songID == songUniqueID) {
			break;
		}

		//move to next song
		pCurrentSong = pCurrentSong->pNext;
	}//end while

	//check if song exists in users library
	if (pCurrentSong == nullptr) {
		errorString = "Song not found in users library.";
		return false;
	}

	//find song in global catalogue
	if (!this->FindSong(songUniqueID, foundSong)) {
		errorString = "Song not found in catalogue.";
		return false;
	}

	//update users play count
	pCurrentSong->numOfPlays++;

	//update returned song statistics
	foundSong.rating = pCurrentSong->rating;
	foundSong.numberOfTimesPlayed = pCurrentSong->numOfPlays;

	return true;
}//end GetSongToPlay
	



// Note that the songRating is "returned" by reference. 
// If it can't find a match (i.e. returns false), then the rating isn't valid. 
bool cSongify::GetCurrentSongRating(unsigned int songifyUserID, unsigned int songUniqueID, unsigned int &songRating) {
	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == songifyUserID) {
			break;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		return false;
	}

	//search through users library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		if (pCurrentSong->songID == songUniqueID) {

			//return users rating
			songRating = pCurrentSong->rating;

			return true;
		}

		//move to next song
		pCurrentSong = pCurrentSong->pNext;
	}//end while

	return false;
}//end GetCurrentSongRating



bool cSongify::GetCurrentSongNumberOfPlays(unsigned int songifyUserID, unsigned int songUniqueID, unsigned int &numberOfPlays) {
	//find user
	sUserNode* pCurrentUser = this->m_pUserHead;

	while (pCurrentUser != nullptr) {
		if (pCurrentUser->person.getSongifyUniqueUserID() == songifyUserID) {
			break;
		}

		//move to next user
		pCurrentUser = pCurrentUser->pNext;
	}//end while

	//check if user exists
	if (pCurrentUser == nullptr) {
		return false;
	}

	//search through users library
	sSongLibraryNode* pCurrentSong = pCurrentUser->pSongLibraryHead;

	while (pCurrentSong != nullptr) {
		if (pCurrentSong->songID == songUniqueID) {

			//return users play count
			numberOfPlays = static_cast<unsigned int>(pCurrentSong->numOfPlays);

			return true;
		}

		//move to next song
		pCurrentSong = pCurrentSong->pNext;
	}//end while

	return false;
}//end GetCurrentSongNumberOfPlays



// This isn't tied to a particular user, so doesn't update any stats
// (You can also assume that with duplicates, it will return the 1st one it finds. I don't care which.)
bool cSongify::FindSong(std::string title, std::string artist, cSong& foundSong) {
	//get number of songs in catalogue
	unsigned int songCount = this->m_songCatalogue.getSize();

	//search song catalogue
	for (unsigned int i = 0; i < songCount; i++) {
		cSong currentSong;

		//get song at current index
		if (this->m_songCatalogue.getSong(i, currentSong)) {

			//check if both title and artist match
			if (currentSong.name == title && currentSong.artist == artist) {
				foundSong = currentSong;
				return true;
			}
		}
	}//end floop

	return false;
}//end FindSong



bool cSongify::FindSong(unsigned int uniqueID, cSong& foundSong) {
	//get number of songs in catalogue
	unsigned int songCount = this->m_songCatalogue.getSize();

	//search song catalogue
	for (unsigned int i = 0; i < songCount; i++) {
		cSong currentSong;

		//get song at current index
		if (this->m_songCatalogue.getSong(i, currentSong)) {

			//check if unique ID matches
			if (currentSong.getUniqueID() == uniqueID) {
				foundSong = currentSong;
				return true;
			}
		}
	}//end floop

	return false;
}//end FindSong