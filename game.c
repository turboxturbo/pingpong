#include <stdio.h>
#include <unistd.h> 
#include <ncurses.h>

void draw(int * c1, int *c2, int *ballx, int * bally, int * rocket1, int * rocket2){
    clear();
    for(int i = 0; i < 80; i++) 
    {
        mvprintw(0, i, "-");
    }
    printf("\n");
    // for (int i = 0; i < 25; i++){
    //     for (int j = 0; j < 80; j++){
    //         if ((j == 10) && (i == *rocket1 || i == *rocket1+1 || i == *rocket1+2) || (j == 70) && (i == *rocket2 || i == *rocket2+1 || i == *rocket2+2)){
    //             printf("|");
    //         }
    //         else if (i == *bally && j == *ballx){
    //             printf("o");
    //         }
    //         else if (j == 38 && i == 2 ){
    //             printf("%d", *c1);
    //         }
    //         else if (j == 41 && i == 2){
    //             printf("%d", *c2);
    //         }
    //         else {
    //             printf(" ");
    //         }
    //     }
    //     printf("\n");
    // }
    mvprintw(2, 38, "%d", c1);
    mvprintw(2, 41, "%d", c2);
    attron(COLOR_PAIR(1));
    for(int k = 0; k < 3; k++) {
        mvprintw(rocket1+k, 10, "|");
        mvprintw(rocket2+k, 70, "|");
    }
    attroff(COLOR_PAIR(1));
    attron(COLOR_PAIR(2));
    mvprintw(bally, ballx, "o");
    attroff(COLOR_PAIR(2));
    
    refresh();
}

void start1(int * ballx, int * bally, int * rocket1, int * rocket2, int * dx, int * dy){
    *dx = 1;
    *dy = 1;
    *ballx = 40;
    *bally = 12;
    *rocket1 = 12;
    *rocket2 = 12;
}

void start2(int * ballx, int * bally, int * rocket1, int * rocket2, int * dx, int * dy){
    *dx = -1;
    *dy = -1;
    *ballx = 40;
    *bally = 12;
    *rocket1 = 12;
    *rocket2 = 12;
}

void moveball(int * c1, int *c2, int * ballx, int * bally, int * rocket1, int * rocket2, int * dx, int * dy){
    *ballx += *dx;
    *bally += *dy;

    if (*ballx == 69 && (*bally == *rocket2 || *bally == *rocket2+1 || *bally == *rocket2+2)){
        *dx = -1; 
    }
    else if (*ballx == 11 && (*bally == *rocket1 || *bally == *rocket1+1 || *bally == *rocket1+2)){
        *dx = 1; 
    }


    if (*bally == 0){
        *dy = 1;
    }
    else if (*bally == 24){
        *dy = -1;
    }


    if (*ballx == 79){
        (*c1)++;
        start1(ballx, bally, rocket1, rocket2, dx, dy);
    }
    else if (*ballx == 0){
        (*c2)++;
        start2(ballx, bally, rocket1, rocket2, dx, dy);
    }

}

void moverocket(int * c1, int *c2, int * ballx, int * bally, int * rocket1, int * rocket2, int * dx, int * dy){
    char input = getchar();
    if (input == 'a' || input == 'A') {
        if (*rocket1 > 0) (*rocket1)--;
    } else if (input == 'z' || input == 'Z') {
        if (*rocket1 < 22) (*rocket1)++;
    } else if (input == 'k' || input == 'K') {
        if (*rocket2 > 0) (*rocket2)--;
    } else if (input == 'm' || input == 'M') {
        if (*rocket2 < 22) (*rocket2)++;
    }
}


int main(){
    int c1 = 4;
    int c2 = 4;
    int dx = 1;
    int dy = 1;
    int ballx = 40;
    int bally = 12;
    int rocket1 = 12;
    int rocket2 = 12;
    while (c1 != 5 && c2 != 5){
        system("clear");
        draw(&c1, &c2, &ballx, &bally, &rocket1, &rocket2);
        if (kbhit()){
            moverocket(&c1, &c2, &ballx, &bally, &rocket1, &rocket2, &dx, &dy);
        }
        moveball(&c1, &c2, &ballx, &bally, &rocket1, &rocket2, &dx, &dy);
        usleep(80000);
    }
    if (c1 == 5){
        printf("Win c1\n");
    }
    else if (c2 == 5){
        printf("Win c2\n");
    }
    
    return 0;
}
//gcc pong.c -o pong -lncurses
