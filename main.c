#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "playlist.h"

int main (void){
    Playlist pl; 
    playlist_init(&pl); 
    char line[128]; 
    int doing = 1; 
    char choice[10];
    
    playlist_load(&pl, "playlist.txt"); 

    do{
        fgets(line, sizeof(line), stdin); 
        //if line was empty and choice has nothing in it, redo the loop
        if(sscanf(line, "%s", choice) != 1) continue; 


        if(strcmp(choice, "p") == 0){ //print
            playlist_print(&pl);

        } else if (strcmp(choice, "r") == 0){ //reverse print 
            playlist_print_reverse(&pl);

        } else if (strcmp(choice, "t") == 0){ //total duration 
            int total = playlist_total_duration(&pl);
            if(total >= 3600){
                int seconds = total%60; 
                int left = total/60; 
                int minutes = left%60; 
                int hours = left/60; 
                printf("Total: %d:%02d:%02d\n", hours, minutes, seconds); 
            } else {
                int minutes = total/60; 
                int seconds = total%60; 
                printf("Total: %2d:%02d\n", minutes, seconds); 
            }

        } else if (strcmp(choice, "a") == 0){ //append song "a title|artist|seconds"
            char title[63]; 
            char artist[63];
            int seconds; 

            sscanf(line, "a %99[^|]|%99[^|]|%d", title, artist, &seconds);
            playlist_append(&pl, title, artist, seconds);
        } else if (strcmp(choice, "pre") == 0){ //prepend a song "pre title|artist|seconds"
            char title[63];
            char artist[63]; 
            int seconds; 
            sscanf(line, "pre %99[^|]|%99[^|]|%d", title, artist, &seconds);
            playlist_prepend(&pl, title, artist, seconds);
        } else if (strcmp(choice, "ins") == 0){ //instert after given title "ins after_song|title|artist|seconds"
            char after_song[63]; 
            char title[63];
            char artist[63]; 
            int seconds;        
        
            sscanf(line, "ins %99[^|]|%99[^|]|%99[^|]|%d", after_song, title, artist, &seconds);
            int success = playlist_insert_after(&pl, after_song, title, artist, seconds);         
            if(success == -1){
                printf("Not found: %s\n", after_song);
            }
        
        } else if (strcmp(choice, "del") == 0){ //deletet song by title "del title"
            char title[63];
            sscanf(line, "del %63[^\n]", title); 

            int success = playlist_remove(&pl, title); 
            if(success == -1){
                printf("Not found: %s\n", title); 
            }
            
        } else if (strcmp(choice, "up") == 0){ //move song position up "up title"
            char title[63];
            sscanf(line, "up %63[^\n]", title);
            
            int success = playlist_move_up(&pl, title); 
            if(success == -1){
                printf("Not found: %s\n", title); 
            }

        } else if (strcmp(choice, "q") == 0){ //quit
            playlist_save(&pl, "playlist.txt"); 

            doing = 9; 
            break; 
        } else{
            printf("Unknown command. Type 'p' to print.\n");
        }

    }while (doing == 1);

    playlist_free(&pl); 
    
    return 0; 
}