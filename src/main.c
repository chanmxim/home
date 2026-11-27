#include <stdbool.h>
#include <stdio.h>

#define MAP_WIDTH 25
#define MAP_HEIGHT 25

typedef struct Point {
  int x;
  int y;
} Point;

typedef struct Player {
  char name[50];
  char icon;
} Player;

typedef struct House {
  char icon;
} House;

typedef struct Grass {
  char icon;
} Grass;

typedef struct World_Boundary {
  char icon;
} Boundary;

/**
 * enum TileType - Values describing data type for &Tile.data
 * @TILE_GRASS: Walkable ground tile
 * @TILE_HOUSE: Static structure tile
 * @TILE_BOUNDARY: Impassable map boundary
 * @TILE_PLAYER: Active player entity
 */
typedef enum { TILE_GRASS, TILE_HOUSE, TILE_BOUNDARY, TILE_PLAYER } TileType;

/**
 * struct Tile - Single cell in the world grid
 * @type: Data type of &Tile.data
 * @data: Union holding tile-specific payload
 */
typedef struct {
  TileType type;
  union tile_object {
    House house;
    Grass grass;
    Boundary border;
    Player player;
  } data;
} Tile;

typedef struct World {
  Tile map[MAP_HEIGHT][MAP_WIDTH];
  Point player_pos;
} World;

/* Default tile objects used for world initialization */
const Player player = {"Max", '*'};
const Grass grass = {'#'};
const House house = {'@'};
const Boundary boundary = {'$'};

void init_world(World *w);
void print_world(const World *w);
bool validate_move(const World *w, Point point);
void move_player(World *w, int input);

/**
 * init_world() - Populate the world grid with default tiles
 * @w: Pointer to uninitialized World struct
 */
void init_world(World *w) {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
        w->map[y][x].type = TILE_BOUNDARY;
        w->map[y][x].data.border = boundary;
      } else {
        w->map[y][x].type = TILE_GRASS;
        w->map[y][x].data.grass = grass;
      }
    }
  }

  /* Place starting entities at fixed coordinates */
  w->map[12][12].type = TILE_HOUSE;
  w->map[12][12].data.house = house;

  w->map[5][5].type = TILE_PLAYER;
  w->map[5][5].data.player = player;
  w->player_pos = (Point){5, 5};
}

/**
 * print_world() - Display the world grid to stdout
 * @w: Pointer to initialized World struct
 *
 * Aborts rendering and prints error if unrecognized TileType is encountered.
 */
void print_world(const World *w) {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      const Tile *t = &w->map[y][x];
      switch (t->type) {
      case TILE_GRASS:
        putchar(t->data.grass.icon);
        break;
      case TILE_BOUNDARY:
        putchar(t->data.border.icon);
        break;
      case TILE_HOUSE:
        putchar(t->data.house.icon);
        break;
      case TILE_PLAYER:
        putchar(t->data.player.icon);
        break;
      default:
        goto invalid_tile;
      }
    }

    putchar('\n');
  }

  putchar('\n');

  return;

invalid_tile:
  fprintf(stderr, "\nError: invalid tile type.\n");
}

/**
 * validate_move() - Check if moving player to the pointed cell is legal
 * @w: Pointer to initialized World struct
 * @point: Coordinates of the cell the player wants to move to
 *
 * Return: true if @point is within bounds and contains walkable tile(grass),
 * false otherwise.
 */
bool validate_move(const World *w, Point point) {
  if ((point.x >= 0 && point.x < MAP_WIDTH) &&
      (point.y >= 0 && point.y < MAP_HEIGHT)) {
    const Tile *t = &w->map[point.y][point.x];
    if (t->type == TILE_GRASS) {
      return true;
    }
  }

  return false;
}

/**
 * move_player() - Place player on the cell if the move is legal
 * @w: Pointer to initialized World struct
 * @input: User input to move a player on the grid
 */
void move_player(World *w, int input) {
  Point next_move = {w->player_pos.x, w->player_pos.y};
  switch (input) {
  case 'w':
    next_move.y--;
    break;
  case 's':
    next_move.y++;
    break;
  case 'd':
    next_move.x++;
    break;
  case 'a':
    next_move.x--;
    break;
  default:
    return;
  }

  if (!validate_move(w, next_move)) {
    return;
  }

  w->map[w->player_pos.y][w->player_pos.x].type = TILE_GRASS;
  w->map[w->player_pos.y][w->player_pos.x].data.grass = grass;

  w->map[next_move.y][next_move.x].type = TILE_PLAYER;
  w->map[next_move.y][next_move.x].data.player = player;

  w->player_pos = next_move;
}

int main(void) {
  World world;
  init_world(&world);
  print_world(&world);

  int input;
  while ((input = getchar()) != EOF) {
    if (input == '\n')
      continue;
    move_player(&world, input);
    print_world(&world);
  }

  return 0;
}
