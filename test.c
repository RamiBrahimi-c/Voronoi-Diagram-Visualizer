#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WINDOW_WIDTH 600 
#define WINDOW_HEIGHT 400 




typedef struct 
{
    int x ;
    int y ;
    int r;
    int g;
    int b;
    int a;
}Point;


void initPoints(Point points[] , int length ) {
    for (size_t i = 0; i < length; i++)
    {
        points[i].a = 255 ;
        points[i].r = rand() % 255 ; points[i].g=rand() % 255 ; points[i].b=rand() % 255 ;
        points[i].x = rand() % WINDOW_HEIGHT ; points[i].y = rand() % WINDOW_WIDTH ;
    }

}

float getDistance(Point point1 , Point point2) {
    return (pow( point2.x - point1.x, 2) + pow( point2.y - point1.y, 2)) ;
}

void initGrid( Point grid[WINDOW_HEIGHT][WINDOW_WIDTH]) {

    for (size_t i = 0; i < WINDOW_HEIGHT; i++)
    {
        for (size_t j = 0; j < WINDOW_WIDTH; j++)
        {
            grid[i][j].x = i ;
            grid[i][j].y = j ;
            grid[i][j].r = 0 ;
            grid[i][j].g = 0 ;
            grid[i][j].b = 0 ;

        }
        
    }
    

}




void renderVoronoi( Point points[]  , int length , Point grid[WINDOW_HEIGHT][WINDOW_WIDTH]) {
     printf("starting rendering \n") ; 


     for (size_t i = 0; i < WINDOW_HEIGHT; i++)
     {
        for (size_t j = 0; j < WINDOW_WIDTH; j++)
        {
            Point point = {.x=i , .y=j } ;

            float min_distance =getDistance(grid[i][j] , points[0]) ;
            
            // finding close point O(n) approach
            int index = 0 ;
            for (size_t k = 1; k < length; k++)
            {
                float temp_distance = getDistance(grid[i][j] , points[k]) ; 

                if (temp_distance < min_distance) {
                    min_distance = temp_distance ;
                    index = k ;
                }
            }
                grid[i][j].r = points[index].r ;
                grid[i][j].g = points[index].g ;
                grid[i][j].b = points[index].b ;
            
            
        }
        
     }
     printf("done rendering \n") ; 
     
}


void renderPoints( Point points[]  , int length , Point grid[WINDOW_HEIGHT][WINDOW_WIDTH]) {
    for (size_t i = 0; i < length; i++)
    {
        grid[points[i].x][points[i].y].r = 0 ;
        grid[points[i].x][points[i].y].g = 0 ;
        grid[points[i].x][points[i].y].b = 0 ;
    }
    
}



void generatePPM(char *filename  , int w , int h, Point grid[h][w]) {
    FILE *ptr = fopen(filename , "w+") ;
    fprintf(ptr , "P3\n%d %d\n255\n"  , w , h ) ;


    unsigned char pixel[3] = {0 , 0, 0};
    for (size_t i = 0; i < h; i++)
    {
        for (size_t j = 0; j < w; j++)
        {
            pixel[0] = grid[i][j].r ;
            pixel[1] = grid[i][j].g ;
            pixel[2] = grid[i][j].b ;

            fprintf(ptr , "%d %d %d \n" , pixel[0] , pixel[1] , pixel[2]) ;
        }
        
    }
    
}
void generatePPMbinary(char *filename  , int w , int h, Point grid[h][w]) {
    FILE *ptr = fopen(filename , "wb") ;
    char string[30]  ;  
    sprintf(string , "P3\n%d %d\n255\n"  , w , h ) ;

    fwrite( string,sizeof(string)  ,1 , ptr) ; 

    unsigned char pixel[3] = {0 , 0, 0};
    char space = ' ' ;
    char nline = 0x0a ;
    for (size_t i = 0; i < h; i++)
    {
        for (size_t j = 0; j < w; j++)
        {
            pixel[0] = grid[i][j].r ;
            pixel[1] = grid[i][j].g ;
            pixel[2] = grid[i][j].b ;

            // fprintf(ptr , "%d %d %d \n" , pixel[0] , pixel[1] , pixel[2]) ;
            fwrite(&pixel , sizeof(pixel) , 1 , ptr) ;
            
        }
        
    }
    
}

int main()  {

    srand(time(NULL)) ;

    // ummmmm so so bunch of custom points

    int length = 10 ;
    Point points[length] ;
    int row = WINDOW_HEIGHT ;
    int col = WINDOW_WIDTH ;
    Point grid[row][col] ;

    initPoints(points , length);
    initGrid(grid) ;
    

    renderVoronoi(points , length , grid) ;
    renderPoints(points , length   ,  grid) ;

    generatePPM("test.ppm" , col , row , grid) ;
    generatePPM("test_b.ppm" , col , row , grid) ;


    unsigned char idk ; 

    // printf("size=%ld\n" , sizeof(idk)) ;



    return 0 ;
}