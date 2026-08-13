#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include "Shuf_lib.h"

/*
* This method sorts the artists alphabetically. It takes as input:
* - sortedArtists: the array of artists that that should be sorted
* - numOfArtists: the total number of artists
*
*/
void sortArtists(char sortedArtists[][80], int numOfArtists){ //selection sort, the smallest one is always on the very left
  
	int i,j, minIndex;
    char swap[80];

	for (i = 0 ; i < (numOfArtists - 1); i++) // - 1, cuz in the second for loop i+ 1, so it doesnt spill out the array
	{
		minIndex = i;
		for (j = i+1; j < numOfArtists; j++) // Find the smallest one and put it in the left
		{
			if (strcasecmp(sortedArtists[minIndex], sortedArtists[j]) > 0) //left is bigger than right
            {
                minIndex = j;
            }
            
		}
		 /* swap functions */
        strcpy(swap, sortedArtists[minIndex]); //strcpy to copy strings
	    strcpy(sortedArtists[minIndex], sortedArtists[i]);
        strcpy(sortedArtists[i], swap);

	}
}  


/*    int position = 0; //rank sort, failed attempt
    bool duplicate = true;
    int count;

    for (count = 0; count < numOfArtists; count++)
    {
        position = 0; //reset the position counter
        for (int count2 = 0; count2 < numOfArtists; count2++) 
        {
            if (strcmp(artists[count2], artists[count]) < 0) // If its < 0, then it means the right bigger then the left
            {
                position++; //Increment its position in the array
            }
        
        }
        strcpy(sortedArtists[position], artists[count]); // copy contents of the right string, into the left string, in this case put the artist in its rightful position in the sorted array
    */
/*
* This method sorts the songs of a specific artist alphabetically. It takes as input:
* - songsOfAnArtist: the array of the songs of an artist that was provided from the standard input
* - numOfArtists: the number of artists provided from the standard input
*/
void sortSongs(char songsOfAnArtist[][80], int numSongsPerArtist){ //Insertion sort, starts from the very left, and if the number to the left of the current position is bigger swap places with it, until it reaches its correct position
int i,j;

if (strcasecmp(songsOfAnArtist[numSongsPerArtist - 1], "\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
{
  --numSongsPerArtist; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
}
char swap[80];
	  for (i = 1 ; i < numSongsPerArtist; i++) {
	    j= i;

	    while ( j > 0 && (strcasecmp(songsOfAnArtist[j], songsOfAnArtist[j - 1]) < 0)) { //right is bigger than left
	      strcpy(swap, songsOfAnArtist[j]);
	      strcpy(songsOfAnArtist[j], songsOfAnArtist[j-1]);
          strcpy(songsOfAnArtist[j-1], swap);

	      j--;
	    }
	  }

}
void printSongs(char songsOfAnArtist[][80], int numSongsPerArtist) //print songs
{
    if (strcasecmp(songsOfAnArtist[numSongsPerArtist - 1], "\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
    {
        --numSongsPerArtist; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
    }
    for (int i = 0; i < numSongsPerArtist; i++)
    {
        printf("\t- %s", songsOfAnArtist[i]);
    }
    
}

/*
* This method shuffles a set of songs. It takes as input:
* - songsToBeShuffled: the array of the songs that should be shuffled
* - numOfSongs: the number of songs to be shuffled
*/

//Condition Checker to make sure each song has a distance of 5 before showing up again
bool ConditionChecker(char songs[][80], int numOfSongs, int CurrentSong)
{  
    int count, distance = 5;

    for (count = 1; count <= distance; count++)
    {
        if (CurrentSong + count < numOfSongs) //Make sure it wont spill out the array
        {
            if (strcmp(songs[CurrentSong + count], songs[CurrentSong]) == 0) // If a song with the same name is within 5 songs ahead then return true and go back to the while loop
            {
                return true; 
            }
        }
        
        if (CurrentSong - count >= 0) //Make sure it wont spill out the array
        {
            if (strcmp(songs[CurrentSong - count], songs[CurrentSong]) == 0) // If a song with the same name is within 5 songs behinf then return true and go back to the while loop
            {
                return true; 
            }
        }
    }
    return false; //The condition is fine
    
}

void shuffleSongs(char songs[][80], int numOfSongs){
    srand(time(NULL));
    int randomNum, i, stop, shuffle = 5;
    char swap[80];

    for (i = numOfSongs - 1; i > 0; i--) //Randomize the list or shuffle
    {
        randomNum = rand() % (i + 1);
        strcpy(swap, songs[i]);
        strcpy(songs[i], songs[randomNum]);
        strcpy(songs[randomNum], swap);
    }
    if (numOfSongs <= 12) //If it is 12 or less songs, then the shuffle is basically predetermined because if the distance requirement
    {
        int distance = numOfSongs / 2; // because the distance has to be to the numOfSongs, like if it appears in index 0 then it should appear next in Index 5
        int duplicate_loc, CurrentSong = 0; //Currentsong is the Index of the song right being checked
        for (CurrentSong = 0; CurrentSong < (numOfSongs / 2); CurrentSong++) //numSong is divided by 2 because the list has double of each song, so the actual number of songs is the total / 2
        {
            for (i = 1; i <= numOfSongs; i++) //Find the position of the duplicate, i starts at 1 because if it is at 0 then the condition of the if statement will always be true
            {
                if(CurrentSong + i < numOfSongs) //Make sure it wont spill out the array, even though its impossible
                {
                    if (strcmp(songs[CurrentSong], songs[CurrentSong + i]) == 0)
                    {
                        duplicate_loc = CurrentSong + i; //The if condition can only be true if the index CurrentSong + 1, is the location of the duplicate song name
                        break;
                    } 
                }
            }
            strcpy(swap, songs[CurrentSong + distance]);             //swap the position of the duplicate to its predetermined index 
            strcpy(songs[CurrentSong + distance], songs[duplicate_loc]);
            strcpy(songs[duplicate_loc], swap);         
        }
    }
    else
    {
        //Find and fix and any violations
        for (i = 0; i < numOfSongs; i++)
        {
            {
                stop = 0;
                while (ConditionChecker(songs, numOfSongs, i) && stop <= 100) //This is also to check is the position of songs violate the distance requirement or not
                {
                    randomNum = rand() % numOfSongs;
                    strcpy(swap, songs[i]);
                    strcpy(songs[i], songs[randomNum]);
                    strcpy(songs[randomNum], swap);         //swap the current position with a new generated number
                    if (ConditionChecker(songs, numOfSongs, i) || ConditionChecker(songs, numOfSongs, randomNum)) //check if the new random number violates the rules or not
                    {    
                        strcpy(swap, songs[i]);
                        strcpy(songs[i], songs[randomNum]);
                        strcpy(songs[randomNum], swap);    //If it does swap back each other
                        stop++;
                    } 
                    else 
                    {
                        break; //both conditions are fulfilled
                    }
                }
            }
        }
    }
}

