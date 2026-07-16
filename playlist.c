#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "playlist.h"



/* --- Lifecycle --- */
void playlist_init(Playlist *pl){
    pl->head = NULL;
    pl->tail = NULL; 
    pl->count= 0; 
}

void playlist_free(Playlist *pl){
    Song *temp; 
    if(pl->head == NULL) return; //if empty playlist
    //while head.next exists: 
    while(pl->head->next != NULL){
        temp = pl->head;
        pl->head = pl->head->next; 
        free(temp); 
    }
    free(pl->head);

    //set's back to null and count = 0; 
    playlist_init(pl);
}

/* --- Mutation --- */
/* Append song to back. 0 = ok. */
int playlist_append(Playlist *pl, const char *title, const char *artist, int duration_sec){
    Song *temp = malloc(sizeof(Song)); 
    if(!temp){
        fprintf(stderr, "Out of memory\n");
        return -1; 
    } 
    temp->next = NULL;  
    temp->prev = NULL; 
    strcpy(temp->title, title);
    strcpy(temp->artist, artist); 
    temp->duration_sec = duration_sec; 

    //if empty playlist: 
    if(pl->head == NULL){
        pl->head = temp; 
        pl->tail = temp; 
    } else { //if Head exists: 
        pl->tail->next = temp; 
        temp->prev = pl->tail;
        pl->tail = temp; 
    }
    pl->count++; 
    return 0;
}

/* Prepend song to front. 0 = ok. */
int playlist_prepend(Playlist   *pl, const char *title, const char *artist, int duration_sec){
        Song *temp = malloc(sizeof(Song));
        if(!temp){
            fprintf(stderr, "Out of memory\n");
            return -1; 
        }

        strcpy(temp->title, title); 
        strcpy(temp->artist, artist); 
        temp->duration_sec = duration_sec;
        temp->next = NULL;  
        temp->prev = NULL; 

        if(pl->head == NULL){//if playlist is empty
            pl->head = temp; 
            pl->tail = temp;
        }else{//if playlist has somethign in it at least
            temp->next = pl->head; 
            pl->head->prev = temp; 
            pl->head = temp; 
        }
        pl->count++; 
        return 0; 
}

/* Insert after song with matching
   title. Returns 0 on success,
   -1 if title not found. */ //returning 1 on stderr
int playlist_insert_after(Playlist *pl, const char *after_title, const char *title, const char *artist, int duration_sec){
    Song *search = pl->head; 

    if(pl->head == NULL) return -1; 

    for(int i = 0; i < pl->count; i++){
        if(strcmp(search->title, after_title) == 0){
            Song *temp = malloc(sizeof(Song)); 
            if(!temp){
                fprintf(stderr, "Out of memory\n");
                return 1;
            }

            strcpy(temp->title, title); 
            strcpy(temp->artist, artist); 
            temp->duration_sec = duration_sec;
            temp->next = NULL;
            temp->prev = NULL; 

            if (search->next == NULL){//if the searched song is last in the playlist: 
                search->next = temp; 
                temp->prev = search; 
                temp->next = NULL; 
                pl->tail = temp; 
            }else{ //if it's in the middle: 
                temp->next = search->next;
                temp->prev = search; 
                search->next->prev = temp; 
                search->next = temp; 
            }
            pl->count++; 
            return 0; 
        }
        search = search->next; 
    }
    return -1; 
}


/* Remove first song matching
   title. Returns 0 or -1. */
int playlist_remove(Playlist   *pl, const char *title){
    if(pl->head == NULL) return -1; 

    //if the title is at the begining:
    if(strcmp(pl->head->title, title)==0){
        Song *temp = pl->head; 
        if(pl->head->next == NULL){
            pl->head = NULL; 
            pl->tail = NULL; 
            pl->count = 0; 
            free(temp); 
            return 0;
        }
        pl->head = pl->head->next; 
        pl->head->prev = NULL; 
        free(temp); 
        pl->count--; 
        return 0; 
    } else if (strcmp(pl->tail->title, title) == 0){//if the title is at the end of the playlist
        Song *temp = pl->tail;
        pl->tail = pl->tail->prev; 
        pl->tail->next = NULL; 
        free(temp);
        pl->count--;
        return 0;
    } else {
        return -1; 
    }

    //search for it in the middle of the playlist: 
    Song *search = pl->head;
    for (int i = 0; i < pl->count; i++){
        if(strcmp(search->title, title)==0){
            search->prev->next = search->next; 
            search->next->prev = search->prev; 
            free(search); 
            pl->count--;
            return 0;
        }
        search = search->next; 
    }
    return -1; 
}


/* Move song one position toward
   front. No-op if already first.
   Returns 0 or -1 if not found. */
int playlist_move_up(Playlist   *pl, const char *title){
    //i relinked the nodes, i did not swap data


    //if playlist is empty 
    if(pl->head == NULL) return -1; 

    //if head is the song: return; 
    if(strcmp(pl->head->title, title) == 0) return 0; 

    if(pl->head->next == NULL)return -1;

    
    //if there is more than one song in pl: 
    if(pl->head->next != NULL) {
        //if the second song is picked: 
        if(strcmp(pl->head->next->title, title) == 0){
            //if the second song (which was picked) is also the tail: 
            if(pl->head->next->next == NULL){
                Song *s1 = pl->head;
                Song *s2 = pl->head->next;

                //make temps to store the addresses so we can't lose anything 
                //and then reasign directly to the song rather than depending
                //on changing search->next->next->prev and losing the path
                s1->prev = s2; 
                s1->next = NULL;
                s2->prev = NULL;
                s2->next = s1; 

                pl->head = s2; 
                pl->tail = s1; 
                return 0; 
            }
            //if the second song is picked and it is not the tail:
            Song *s1 = pl->head; 
            Song *s2 = pl->head->next; 
            Song *s3 = pl->head->next->next; 

            s1->prev = s2; 
            s1->next = s3; 
            s2->prev = NULL; 
            s2->next = s1; 
            s3->prev = s1; 
            
            pl->head = s2; 
            return 0; 
        }
    }

    /*if there are more than one song, 
    but the second song was not the song that moves up
    and there are no more than 2 songs: */
    if(pl->head->next->next == NULL) return -1; 

    //if the song if the tail but not the second song
    if(strcmp(pl->tail->title, title) == 0){
        Song *s1 = pl->tail->prev->prev; 
        Song *s2 = pl->tail->prev; 
        Song *s3 = pl->tail; 

        s1->next = s3; 

        s2->prev = s3; 
        s2->next = NULL; 

        s3->prev = s1; 
        s3->next = s2; 

        pl->tail = s2; 

        return 0; 
    }

    //search starts at song 3 because before we checked if it was s2
    Song *search = pl->head->next->next; 
    //searching otherwise: 
    while(search != NULL){
        if(strcmp(search->title, title) == 0){
            Song *s1 = search->prev->prev; 
            Song *s2 = search->prev; 
            Song *s3 = search; 
            Song *s4 = search->next; 

            s1->next = s3; 

            s2->prev = s1;
            s2->next = s4; 

            s3->prev = s1;
            s3->next = s2; 

            s4->prev = s3; 

            return 0; 
        }
        search = search->next; 
    }

    return -1; 
}

/* --- Query --- */
/* Print all songs, numbered */
void playlist_print(const Playlist *pl){
    printf("= Playlist (%d songs) =\n", pl->count); 
    if(pl->head == NULL) return; 
    
    int count = 1; 
    Song *step = pl->head; 
    while(step != NULL){
        int time_in_minutes = step->duration_sec/60; 
        int time_left_over = step->duration_sec%60; 
        printf("  %d. %s — %s [%d:%02d]\n", count++, step->title, step->artist, time_in_minutes, time_left_over);
        step = step->next; 
    }
}

/* Print in reverse order */
void playlist_print_reverse(const Playlist *pl){
    printf("= Playlist (%d songs) =\n", pl->count);
    if(pl->head == NULL) return; 

    int count = 1; 
    Song *step = pl->tail; 
    while(step != NULL){
        int time_in_minutes = step->duration_sec/60; 
        int time_left_over = step->duration_sec%60; 
        printf("  %d. %s — %s [%d:%02d]\n", count++, step->title, step->artist, time_in_minutes, time_left_over);
        step = step->prev; 
    }
}

/* Return total duration in sec */
int playlist_total_duration(const Playlist *pl){
    if(pl->head == NULL) return 0; 
    int total_seconds = 0;

    Song *temp = pl->head; 
    while(temp != NULL){
        total_seconds += temp->duration_sec; 
        temp = temp->next; 
    }
    return total_seconds;
}


/* --- File I/O (from week 7) --- */
/* Load from file. 0 or -1. */
int playlist_load(Playlist   *pl, const char *path){
    FILE *file = fopen(path, "r"); 
    if(file == NULL) return -1; 

    char line[128];
    while(fgets(line, sizeof(line), file) != NULL){
        char title[63]; 
        char artist[63]; 
        int seconds; 
        sscanf(line, "%99[^|]|%99[^|]|%d", title, artist, &seconds); 
        playlist_append(pl, title, artist, seconds); 
    }
    fclose(file); 
    return 0; 
}


/* Save to file. 0 or -1. */
int playlist_save(const Playlist *pl, const char *path){
    FILE *file = fopen(path, "w"); 

    if(file == NULL) return -1;
    Song *temp = pl->head; 
    while(temp != NULL){
        fprintf(file, "%s|%s|%d\n", temp->title, temp->artist, temp->duration_sec);
        temp = temp->next; 
    }
    fclose(file);
    return 0; 
}