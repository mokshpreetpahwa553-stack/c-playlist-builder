/* basically i can make a function function 
that takes input from user*/
#include<stdio.h>
#include<string.h> 
#include<stdbool.h>

typedef struct artist{ //it will hold artist name with their respective songs
	char artist_name[20];
	char artist_song[3][10]; //2-D char array, max of 3 songs and maximum length of each song_name is 10
	int songs_count; //to keep tracks of number of songs of each singer
}artist;

//function to take input from user 
void input(artist collection[],int *size);

//fucntion to print 
void print(artist collection[],int *size);

//fucntion to sort artists only
void sort_artists(artist collection[],int *size);

//function to sort artists' songs
void sort_songs(char songs_name[][20],int num_of_songs); //as number of songs vary according to artist so used another argument to get correct number of song to iterate over

//function to make shuffled playlist
void shuffling(artist collection[],int *size);


//main function
int main(void)
{
	 srand(time(NULL)); 

	int size;
	artist collection[4]; //max of 4 artists can be taken as input

	//calling function to take input 
	input(collection,&size);

	printf("\n\n");

	//calling function to sort artists
	sort_artists(collection,&size);
	
	//calling function to print in console
	print(collection,&size);

	//calling function to print shuffled playlist
	shuffling(collection,&size);
}


void input(artist collection[],int *size)
{
	int artist_count=0; //to keep track of number of artist 

	while(artist_count<4)
	{

		printf("Insert an artist/group name: \n");
		int len=strlen(fgets(collection[artist_count].artist_name,20,stdin)); 

		/*after we click enter, newline character get in string before null character 
		so if we just click enter then it would be /n/0, so there is no way 
		i could think of to break loop so we can just remove newline character by null character
		and then check, moreover it also helps to break loop if only one character is entered
		for example if character a is only entered then string would be a/n/0 so after newline removal string
		would be a/0 so we can check index 1 of string and if so jsut break the loop */

		collection[artist_count].artist_name[len-1]='\0'; 
		if(collection[artist_count].artist_name[0]=='\0' || collection[artist_count].artist_name[1]=='\0') 
		{
			collection[artist_count].artist_name[0]=='\0'; //this will make single character string empty
			break;
		}
		
		 collection[artist_count].songs_count=0;  //to keep track of number of songs of each artist

		 bool song_added=false;

		 //after we write artist name code will ask to write songs of the artist
		while(collection[artist_count].songs_count<3 || !song_added ) 
		{       
			printf("Insert song %d for %s\n",collection[artist_count].songs_count+1,collection[artist_count].artist_name);
		
			/*same logic as above here but here we chech for first or second index 
			of ongoing number of song as i use 2-D char array to enter songs */

			int s_idx=collection[artist_count].songs_count; //had to initial because we cant access array without initialising, tried to do directly with songs_count but showed undeclared error
			int length=strlen(fgets(collection[artist_count].artist_song[s_idx],10,stdin));

			if(length>2)
			{
				song_added=true;
			}

			collection[artist_count].artist_song[s_idx][length-1]='\0';
			if((collection[artist_count].artist_song[s_idx][0]=='\0' || collection[artist_count].artist_song[s_idx][1]=='\0') && song_added)
			{
				collection[artist_count].artist_song[s_idx][0]=='\0'; //this will make single character string empty
				break;
			}

				if(song_added)
				{
				collection[artist_count].songs_count++;
				}
		}

		artist_count++;  
	}
	*size=artist_count;
}

void print(artist collection[],int *size)
{
	int i;
	for(i=0;i<*size;i++)
	{
		printf("Name of artist: %s\n",&collection[i].artist_name);
		for(int j=0;j<collection[i].songs_count;j++)
		{
			printf("Song name: %s\n",collection[i].artist_song[j]);
		}
	}
}

void sort_artists(artist collection[],int *size)
{
	int i;
	int first_index;

	/*In list of all singers idea is to iterate first singer name to whole list and finding the first
	name according to alphabateical order, so iterating first time i will get alphabetically
	first string so will fix its sopt at i(0 in first iteration), then continuing like this
	we will get artists name for other positions too */

	for(i=0;i<*size-1;i++)
	{
		first_index=i; //we initialised first_index to i 
		for(int j=i+1;j<*size;j++)
		{

		if(strcasecmp(collection[first_index].artist_name,collection[j].artist_name)>0)
		/* used strcasecmp instead of strcmp because i donot want to put artists name in
			lexicographic ordering, i just want alphabetical ordering so case senstivity
			doesnot matter*/
		{
			first_index=j;
		}
	}
		if(first_index!=i)
		{
			artist temp=collection[i];
			collection[i]=collection[first_index];
			collection[first_index]=temp;
		}
		
	}
}
	
void sort_songs(char songs_name[][20],int num_of_songs)
{
	int i=0;
	int first_index;
	for(i=0;i<num_of_songs-1;i++)
	{
		first_index=i;

		for(int j=i+1;j<num_of_songs;j++)
		{
			if(strcasecmp(songs_name[first_index] , songs_name[j])>0)
			{
				first_index=j;
			}
		}
		if(first_index!=i)
		{
		char temp[20];

		/*we used strcpy here instead of sirect initialisation to temp because C doesnot allow
		 to copy individuals strings using =, so we used strcpy; but in sort_artists used 
		 struct datatype that automatically handles all this, so i used = in struct*/
		strcpy(temp,songs_name[i]);
		strcpy(songs_name[i],songs_name[first_index]);
		strcpy(songs_name[first_index],temp);
		}
	}

}

void shuffling(artist collection[],int *size)
{	
	printf("Shuffled Playlist:\n");
	char *arname_song[15];
	/* i goes only to n-2 because the last element at index n-1 is fixed automatically;
	 an extra step with i = n-1 would just swap a[n-1] with itself */
	int k=0;
	for(int i=0;i<*size;i++)
	{
		for(int j=0;j<collection[i].songs_count;j++)
		{
		

		arname_song[k]=collection[i].artist_song[j];
		k++;
		}
	}

	int total_shuffle=0;    //every song should come twice so we will shuffle 2 times

		//now printing shuffled playlist
	while(total_shuffle<=1)
	{
		for(int i=0;i<=k-2;i++)
		{
			int j = (rand() % (k - i)) + i;  //random number 
			char *temp=arname_song[i];
			arname_song[i]=arname_song[j];
			arname_song[j]=temp;
		}

		//printing the shuffled playlist
		for(int i=0;i<k;i++)
		{
			printf("%s",arname_song[i]);
			printf("\n");
		}
		total_shuffle++;
	}

}




	
