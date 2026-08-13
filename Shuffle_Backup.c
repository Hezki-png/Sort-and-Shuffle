#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include "Shuf_lib.h"

int main(void)
{
  int order = 0, count, j, k, songFreq;
  int TotalSongs = 0; // number of all songs
  //The array containing artists names
  char artists[4][80];
  //The array containing the sorted artists
  char sortedArtists[4][80];
  //Songs for Artist 1
  char songsArtist1[3][80];
  //Songs for Artist 2
  char songsArtist2[3][80];
  //Songs for Artist 3
  char songsArtist3[3][80];
  //Songs for Artist 4
  char songsArtist4[3][80];
  //The total number of artists (Note it can be less than 4)
  int numOfArtists = 0;
  //The total number of songs for each artist (Note that less than 3 songs can be provided for each artist)
  int numSongsPerArtist[4] = {0};
  char songs[12][80]; // An array with all artist songs

  printf("Write down the artist names: (Max 4) (enter nothing to exit)\n");
  do
  {
    printf("Insert an artist/group name: \n");
    fgets(artists[numOfArtists], 80, stdin);
    numOfArtists++;
    if (strcasecmp(artists[numOfArtists - 1], "\n") == 0) // If the user types "Enters" it will exit the loop
    {
      --numOfArtists; //If the last thing in the array is 'stop' then make sure the numOfArtists is adjusted to be -1
      break; //exit loop
    } 
    
    switch (numOfArtists)
    {
    case 1:
      do
      {
         printf("Insert song %d for %s", ++numSongsPerArtist[0] , artists[numOfArtists - 1]);
         fgets(songsArtist1[numSongsPerArtist[0] - 1], 80, stdin);
         if (numSongsPerArtist[0] - 1 == 0 && strcmp (songsArtist1[numSongsPerArtist[0] - 1], "\n") == 0) //Minimum 1 song is inputed
         {
          --numSongsPerArtist[0];
         }
         else if (strcmp (songsArtist1[numSongsPerArtist[0] - 1], "\n") != 0)
         {
          sprintf(songs[TotalSongs++], 80, "%s - %s", artists[numOfArtists - 1], songsArtist1[numSongsPerArtist[0] - 1]);
          strcpy(songs[TotalSongs++], songsArtist1[numSongsPerArtist[0] - 1]);
         }
      } while ((numSongsPerArtist[0] - 1) < 2 && strcmp (songsArtist1[numSongsPerArtist[0] - 1], "\n") != 0); // 3 songs for artist 
       break;

     case 2:
      do
      {
         printf("Insert song %d for %s", ++numSongsPerArtist[1] , artists[numOfArtists - 1]);
         fgets(songsArtist2[numSongsPerArtist[1] - 1], 80, stdin);
        if (numSongsPerArtist[1] - 1 == 0 && strcmp (songsArtist2[numSongsPerArtist[1] - 1], "\n") == 0)//Minimum 1 song is inputed
         {
          --numSongsPerArtist[1];
         }
        else if (strcmp (songsArtist2[numSongsPerArtist[1] - 1], "\n") != 0)
         {
          strcpy(songs[TotalSongs++], songsArtist2[numSongsPerArtist[1] - 1]);
         }
      } while ((numSongsPerArtist[1] - 1) < 2 && strcmp (songsArtist2[numSongsPerArtist[1] - 1], "\n") != 0); // 3 songs for artist 
       break;
    
     case 3:
      do
      {
        printf("Insert song %d for %s", ++numSongsPerArtist[2] , artists[numOfArtists - 1]);
        fgets(songsArtist3[numSongsPerArtist[2] - 1], 80, stdin);
        if (numSongsPerArtist[2] - 1 == 0 && strcmp (songsArtist3[numSongsPerArtist[2] - 1], "\n") == 0) //Minimum 1 song is inputed
        {
          --numSongsPerArtist[2];
        }
        else if (strcmp (songsArtist3[numSongsPerArtist[2] - 1], "\n") != 0)
        {
          strcpy(songs[TotalSongs++], songsArtist3[numSongsPerArtist[2] - 1]);
        }
      } while ((numSongsPerArtist[2] - 1) < 2 && strcmp (songsArtist3[numSongsPerArtist[2] - 1], "\n") != 0); // 3 songs for artist 
       break;

     case 4:
      do
      {
        printf("Insert song %d for %s", ++numSongsPerArtist[3] , artists[numOfArtists - 1]);
        fgets(songsArtist4[numSongsPerArtist[3] - 1], 80, stdin);
        if (numSongsPerArtist[3] - 1 == 0 && strcmp (songsArtist4[numSongsPerArtist[3] - 1], "\n") == 0)  //Minimum 1 song is inputed
        {
         --numSongsPerArtist[3];
        }
        else if (strcmp (songsArtist4[numSongsPerArtist[3] - 1], "\n") != 0)
        {
         strcpy(songs[TotalSongs++], songsArtist4[numSongsPerArtist[3] - 1]);
        }
      } while ((numSongsPerArtist[3] - 1) < 2 && strcmp (songsArtist4[numSongsPerArtist[3] - 1], "\n") != 0); // 3 songs for artist 
       break;
    default:
      printf("Error");
      break;
    }
  } while(numOfArtists < 4); // i < 4 too loop 4 times, then strcmp so if the user types stop the program will exit

  /*
  * Use here the function sortArtists to sort the array of the artists and sortSongs to sort the songs of each artist
  * Print each artist (alphabetically) and for each of them print the list of songs sorted alphabetically
  */
  for (count = 0; count < numOfArtists; count++)
  {
    strcpy(sortedArtists[count], artists[count]); //No need for a newline because fgets reads newlines
  }

  sortArtists(sortedArtists, numOfArtists);
  printf("Sorted list of songs:\n" );
  for (count = 0; count < numOfArtists; count++)
  {
      printf("%s", sortedArtists[count]); //No need for a newline because fgets reads newlines
      switch (count)
    {
      case 0:
      if (strcasecmp(songsArtist1[numSongsPerArtist[count] - 1], "stop\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
      {
        --numSongsPerArtist[count]; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
      }
      songFreq = numSongsPerArtist[count];
      sortSongs(songsArtist1, songFreq);
      printSongs(songsArtist1, songFreq);
      break;

      case 1:
      if (strcasecmp(songsArtist2[numSongsPerArtist[count] - 1], "stop\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
      {
        --numSongsPerArtist[count]; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
      }
      songFreq = numSongsPerArtist[count];
      sortSongs(songsArtist2, songFreq);
      printSongs(songsArtist2, songFreq);
      break;
      
      case 2:
      if (strcasecmp(songsArtist3[numSongsPerArtist[count] - 1], "stop\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
      {
        --numSongsPerArtist[count]; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
      }
      songFreq = numSongsPerArtist[count];
      sortSongs(songsArtist3, songFreq);
      printSongs(songsArtist3, songFreq);
      break;

      case 3:
      if (strcasecmp(songsArtist4[numSongsPerArtist[count] - 1], "\n") == 0) // If the user types "stop" exit the loop, the \n is cuz fgets read the newline when you enter
      {
        --numSongsPerArtist[count]; //If the last thing in the array is 'stop' then make sure the numSongsPerArtist is adjusted to be -1
      }
      songFreq = numSongsPerArtist[count];
      sortSongs(songsArtist4, songFreq);
      printSongs(songsArtist4, songFreq);
      break;
       
    }
  }
  /* Putting all the songs into one long array*/

  for (int i = 0; i < TotalSongs; i++)
  {
    printf("%s", songs[i]);
  }
  


    printf("Hello world");
 
 /* Use here the function shuffleSongs to shuffle all the songs */

 
 /* Print the list of shuffled song*/




  return 0;
}

void shuffleSongs(char songsToBeShuffled[][80], int numOfSongs){
    srand(time(NULL));
    int randomNum;
    for (int i = 0; i < (numOfSongs * 2); i++)
    {
        randomNum = rand() % numOfSongs;
    }
    

}

char temp[80];

    for (int i = 0; i < numSongs * 2; i++) {

        for (int j = i + 1; j < numSongs * 2 && j <= i + 5; j++) {

            if (strcmp(songs[i], songs[j]) == 0) {

                // Find a song further away to swap with
                for (int k = j + 1; k < numSongs; k++) {

                    int valid = 1;

                    // Check if swapping creates new violations
                    for (int d = 1; d <= 5 && k - d >= 0; d++) {
                        if (strcmp(songs[k], songs[k - d]) == 0) {
                            valid = 0;
                            break;
                        }
                    }

                    if (valid) {
                        strcpy(temp, songs[j]);
                        strcpy(songs[j], songs[k]);
                        strcpy(songs[k], temp);
                        break;
                    }
                }
            }
        }
    }