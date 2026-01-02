#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef struct {
  int width;
  int height;
  int endx;
  int endy;
} Grid;
typedef struct {
  int pos_x;
  int pos_y;
  int **path;
  int num_of_steps;
} Walker;

void draw_grid(Grid * grid , Walker * w) {
  clear();

  mvprintw(0, 10, "Nahodna pchodzka (q = koniec)");
  mvprintw(2, 11, "Pocet krokov : %d" ,w->num_of_steps );
  for (int i = 0; i < grid->height; i++) {
    for (int j = 0; j < grid->width; j++) {
      mvprintw(3, 20, "pos_x = %d , pos_y = %d",w->pos_x , w->pos_y);
      if (i == w->pos_x && j == w->pos_y) {
        mvaddch(j,i,'@');
      } else if (w->path[i][j] == 1) {
        mvaddch(j, i,'*');
      }else if (grid->endx == i && grid->endy == j) {
        mvaddch(j, i, 'O');
      } 
      else {
        mvaddch(j,i, '.');
      }
    }
  }
  
  if (grid->endx == w->pos_x && grid->endy == w->pos_y) {
    mvprintw(1, 20, "pochodka bola splnena na %d krokov" , w->num_of_steps);
  }

  refresh();
}

int update_position(Walker * w , Grid * g ){
  int pos_x = w->pos_x;
  int pos_y = w->pos_y;

  w->num_of_steps += 1;
  w->path[w->pos_x][w->pos_y] = 1 ;
  
  // 0 - x + 1
  // 1 - y + 1
  // 2 - x - 1
  // 3 - y - 1
  int r = rand() %4;

  if (pos_x == 0) {
    while (r == 2) {
     r = rand() % 4;
    }  
  }
  if (pos_y == 0) {
    while (r == 3) {
     r = rand() %4;
    }
  }
  if (pos_x == g->width-1) {
    while (r == 0) {
      r = rand() %4;
    }
  }
  if (pos_y == g->height-1) {
    while (r == 1) {
      r =rand()%4;
    }
  }
  if (pos_y == 0 && pos_x == 0){
    while (r == 2 || r == 3) {
      r = rand()%4;
    }
  }
   if (pos_y == 0 && pos_x == g->width-1){
    while (r == 0 || r == 3) {
      r = rand()%4;
    }
  }
   if (pos_y == g->height-1 && pos_x == 0){
    while (r == 2 || r == 1) {
      r = rand()%4;
    }
  }
 if (pos_y == g->height-1 && pos_x == g->width-1){
    while (r == 0 || r == 1) {
      r = rand()%4;
    }
  }
  if ( r == 0) {
    pos_x += 1;
  }
  if (r == 1) {
    pos_y += 1;
  }
  if( r == 2) {
    pos_x -= 1;
  }
  if (r == 3) {
    pos_y -= 1;
  }

  w->pos_y = pos_y;
  w->pos_x = pos_x;
  
  if (pos_y == g->endy &&pos_x == g->endx) {
    return 1;

  }

  return 0;
}



int main(void) {
  initscr();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);
  
  srand(time(NULL));

  Grid g;
  g.width = 10;
  g.height = 10;

  Walker w;
  w.pos_x = 2;
  w.pos_y = 2;
  w.path = malloc(g.height * sizeof(int *));
  for (int i = 0; i < g.height; i++) {
   w.path[i] = malloc(g.width * sizeof(int));
  }

  int ch;
  while ((ch = getch())!='q') {
    draw_grid(&g, &w);
    usleep(100000);
    if (ch == 'w') {
      update_position(&w , &g);
    }
  }
  endwin();

  for (int i = 0 ; i < g.height ; i++) {
    free(w.path[i]);
  }
  free(w.path);

  return 0;
}

