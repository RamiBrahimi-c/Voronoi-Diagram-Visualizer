#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WINDOW_WIDTH 600 
#define WINDOW_HEIGHT 400 

#define IMAGE_WIDTH 600 
#define IMAGE_HEIGHT 400 

#define SEEDS_NUMBER 10 



typedef struct 
{
    int x ;
    int y ;
    int r;
    int g;
    int b;
    int a;
}Point;


typedef struct 
{
    int radius ;
    int centerX ;
    int centerY ;
    SDL_Color color ;
}Seed;


Point grid[IMAGE_HEIGHT][IMAGE_WIDTH] ; 




void drawFilledCircle(SDL_Renderer *renderer, int centerX, int centerY, int radius) {
    int x = radius;
    int y = 0;
    int err = 1 - x;

    while (x >= y) {
        SDL_RenderDrawLine(renderer, centerX - x, centerY + y, centerX + x, centerY + y);
        SDL_RenderDrawLine(renderer, centerX - y, centerY + x, centerX + y, centerY + x);
        SDL_RenderDrawLine(renderer, centerX - x, centerY - y, centerX + x, centerY - y);
        SDL_RenderDrawLine(renderer, centerX - y, centerY - x, centerX + y, centerY - x);

        y++;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            x--;
            err += 2 * (y - x) + 1;
        }
    }
}




void initSeeds(Seed seeds[] , Point points[], int length ) {
    for (size_t i = 0; i < length; i++)
    {
        seeds[i].color.a = 255 ;
         seeds[i].color.r= points[i].r ; seeds[i].color.g=points[i].g ; seeds[i].color.b=points[i].b ;
        seeds[i].centerX = points[i].x ; seeds[i].centerY = points[i].y ;
        seeds[i].radius = 2 ;
    }
}

void initPoints(Point points[] , int length ) {
    for (size_t i = 0; i < length; i++)
    {
        points[i].a = 255 ;
         points[i].r= rand() % 255 ; points[i].g=rand() % 255 ; points[i].b=rand() % 255 ;
        points[i].x = rand() % WINDOW_WIDTH ; points[i].y = rand() % WINDOW_HEIGHT ;
    }

}

void printPoints(Point points[] , int length ) {
    for (size_t i = 0; i < length; i++)
    {
        printf("pos[%ld].x = %d pos[%ld].y = %d \n " , i , points[i].x , i , points[i].y ) ;
    }
}
void printPointsColors(Point points[] , int length ) {
    for (size_t i = 0; i < length; i++)
    {
        // printf("pos[%ld].x = %d pos[%ld].y = %d \n " , i , points[i].x , i , points[i].y ) ;
        printf("%x%x%x \n " , points[i].r , points[i].g , points[i].b ) ;
        
    }
}


float getDistance(Point point1 , Point point2) {
    return (pow( point2.x - point1.x, 2) + pow( point2.y - point1.y, 2)) ;
}


void renderSeeds(SDL_Renderer *renderer , Seed seeds[] , int length) {
   SDL_SetRenderDrawColor(renderer , 0 , 0 , 0 , 255) ;

    for (size_t i = 0; i < length; i++)
    {   
        drawFilledCircle(renderer , seeds[i].centerX , seeds[i].centerY , seeds[i].radius ) ;   
    }
 

}

void renderPoints(SDL_Renderer *renderer , Point points[] , int length) {
    SDL_SetRenderDrawColor(renderer , 0 , 0 , 0 , 255) ;

    for (size_t i = 0; i < length; i++)
    {   
        SDL_Rect rect   ;
        rect.x = points[i].x ;
        rect.y = points[i].y ;
        rect.w = 1 ;
        rect.h = 1 ;

        SDL_RenderFillRect(renderer , &rect) ;
    }
    
}

void renderVoronoi(SDL_Renderer *renderer , Point seeds[]  , int length) {


     for (size_t i = 0; i < WINDOW_WIDTH; i++)
     {
        for (size_t j = 0; j < WINDOW_HEIGHT; j++)
        {
            Point point = {.x=i , .y=j } ;
            Point point2 = {.x=seeds[0].x , .y=seeds[0].y } ;

            float min_distance =getDistance(point , point2) ;
            int index = 0 ;
            
            for (size_t k = 1; k < length; k++)
            {
                point2.x = seeds[k].x ;
                point2.y = seeds[k].y ;
            
                if (getDistance(point , point2) < min_distance) {
                    min_distance = getDistance(point , point2) ;
                    index = k ;
                }
            
            }
            
            if (index != -1)
            {
                SDL_SetRenderDrawColor(renderer , seeds[index].r , seeds[index].g , seeds[index].b , seeds[index].a) ;
                SDL_RenderDrawPoint(renderer , i , j) ;
            } else {
                printf("em\n") ;
            }
            
            
        }
        
     }
     
}


void initGrid(Point grid[IMAGE_HEIGHT][IMAGE_WIDTH]) {

    for (size_t i = 0; i < IMAGE_HEIGHT; i++)
    {
        for (size_t j = 0; j < IMAGE_WIDTH; j++)
        {
            grid[i][j].x = i ;
            grid[i][j].y = j ;
            grid[i][j].r = 0 ;
            grid[i][j].g = 0 ;
            grid[i][j].b = 0 ;

        }
        
    }
    

}



void renderVoronoiInGrid( Point points[]  , int length , Point grid[IMAGE_HEIGHT][IMAGE_WIDTH]) {
     printf("starting rendering \n") ; 


     for (size_t i = 0; i < IMAGE_WIDTH; i++)
     {
        for (size_t j = 0; j < IMAGE_HEIGHT; j++)
        {
            Point point = {.x=j , .y=i } ;

            float min_distance =getDistance(grid[j][i] , points[0]) ;
            
            // finding close point O(n) approach
            int index = 0 ;
            for (size_t k = 1; k < length; k++)
            {
                float temp_distance = getDistance(grid[j][i] , points[k]) ; 

                if (temp_distance < min_distance) {
                    min_distance = temp_distance ;
                    index = k ;
                }
            }
                grid[j][i].r = points[index].r ;
                grid[j][i].g = points[index].g ;
                grid[j][i].b = points[index].b ;
            
            
        }
        
     }
     printf("done rendering \n") ; 
     
}


void renderPointsInGrid( Point points[]  , int length , Point grid[IMAGE_HEIGHT][IMAGE_WIDTH]) {
    printf("[INFO] : rendering points in grid \n") ;
    for (size_t i = 0; i < length; i++)
    {
        // if (points[i].x > 0 && points[i].x < IMAGE_HEIGHT && 
        // points[i].y > 0 && points[i].y < IMAGE_WIDTH
        // )
        // {
            // grid[points[i].x][points[i].y].r = 0 ;
            // grid[points[i].x][points[i].y].g = 0 ;
            // grid[points[i].x][points[i].y].b = 0 ;

        // }
    }
    printf("[INFO] : done rendering points in grid \n") ;
    
}




void generatePPM(char *filename  ,int length ,   Point points[]   ) {
    
    /*
        applying same approach when within the main loop to the grid which represents the image    
    */
    
    printf("[INFO]:generating ppm image ...\n") ; 
    
    int w = IMAGE_WIDTH ; 
    int h = IMAGE_HEIGHT ; 


    printf("[INFO]:init grid\n") ; 
    initGrid(grid) ; 
    printf("[INFO]:done init grid\n") ; 
    
    renderVoronoiInGrid(points , length , grid) ;


    printf("[INFO]:rendering points ... \n" ) ; 
    renderPointsInGrid(points , length   ,  grid) ;

    // flip horizontal -> turn left




    printf("[INFO]:Opening file %s ... \n" , filename) ; 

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


void generatePPMscreenshot(SDL_Renderer *renderer) {

    /*
        different approach just using this function SDL_RenderReadPixels(...)
        sdl2 just will give us array of pixels 
    */


    printf("[INFO]:starting generating ...\n");
    char *filename = "voronoi-diagram.ppm" ; 
    
    unsigned int *pixels = malloc(sizeof( int)  *  WINDOW_WIDTH  * WINDOW_HEIGHT) ; 
    if (!pixels)
    {
        printf("cant malloc oops\n") ; 
        return  ; 
    }
    
    SDL_RenderReadPixels(renderer , NULL  , SDL_PIXELFORMAT_RGBA32 ,pixels , 4 * WINDOW_WIDTH ) ;
    
    int count_p= 0 ; 
    int count_z= 0 ; 
    FILE *ptr = fopen(filename , "wb+") ;
    
    unsigned char p[3] = {0} ;
    // FIX 3: Write PPM header
    fprintf(ptr, "P6\n%d %d\n255\n", WINDOW_WIDTH, WINDOW_HEIGHT);    
    
    for (size_t i = 0; i < WINDOW_HEIGHT*WINDOW_WIDTH; i+=1)
    {
        if (pixels[i]==0)
            count_z++ ; 
        else
            count_p++  ; 
     
            p[0] = pixels[i] & 0x000000ff;
            p[1] = (pixels[i] >> 8) & 0x0000000ff;
            p[2] = (pixels[i] >> 16 ) & 0x0000000ff;
    
        fwrite(p, 1, 3, ptr);
    }
    
    
    
    // printf("[INFO]:well positive = %ld    zero = %ld  \n" , count_p , count_z) ;
    // printPointsColors(points , length) ; 
    free(pixels) ; 
    fclose(ptr) ; 
    
    printf("[INFO]:done saved to file : '%s'\n" , filename);
}



int main(int argc, char* argv[]) {

    srand(time(NULL)) ;

    // ummmmm so so bunch of custom points

    int length = SEEDS_NUMBER;
    Point points[length] ;
    Seed seeds[length] ;

    initPoints(points , length);

    initSeeds(seeds  , points, length) ;



    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }


    SDL_Window* window = SDL_CreateWindow("voronoi diagram", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH,WINDOW_HEIGHT , SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Renderer* renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED) ;
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    int seeds_mode = 0 ; 


    int running = 1 ;
    SDL_Event event ;


    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = 0 ;
                break;
            }
            else if(event.type == SDL_KEYDOWN)
            {
                switch (event.key.keysym.sym)
                {
                    case SDLK_ESCAPE:
                    running=0 ;
                        break;
                    case SDLK_a:
                    //debugging 
                        printPoints(points , length) ;
                        break;
                    case SDLK_r:
                        initPoints(points , length) ; 
                        initSeeds(seeds, points , length) ;
                        break;

                    case SDLK_n:

                    seeds_mode = (seeds_mode+1)%2 ; 
                    
                    break;
                    
                    case SDLK_s :
                    generatePPMscreenshot(renderer) ; 
                        break;

                    }
            }
        }

        SDL_SetRenderDrawColor(renderer , 0,0,0,255) ;
        SDL_RenderClear(renderer);
        
        // begin
            
            renderVoronoi(renderer , points , length) ;


        if (!seeds_mode)
        renderPoints(renderer , points , length) ;
        else
        renderSeeds(renderer , seeds , length ) ;
        

       // end

        SDL_RenderPresent(renderer) ;

        SDL_Delay(16) ;

    }


    SDL_DestroyRenderer(renderer) ;
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
