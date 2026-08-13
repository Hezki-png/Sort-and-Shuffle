#define max_size 100

void sortArtists(char sortedArtists[][80], int numOfArtists);

void sortSongs(char songsOfAnArtist[][80], int numSongsPerArtist);

void shuffleSongs(char songsToBeShuffled[][80], int numOfSongs);

void printSongs(char songsOfAnArtist[][80], int numSongsPerArtist);

bool ConditionChecker(char songs[][80], int numOfSongs, int CurrentSong);
