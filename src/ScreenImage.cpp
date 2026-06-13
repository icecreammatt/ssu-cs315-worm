#include "ScreenImage.hpp"

ScreenImage::ScreenImage(int rows, int cols, WormBody *worm) {
  this->rows = rows;
  this->cols = cols;

  // preload the grid with free spots
  freePoolIdx = 0;
  for (int y = 0; y < rows; y++) { // Corrected: Start at row 0 to include top row
    for (int x = 0; x < cols; x++) {
      if (y == 0 || y == rows - 1) { // Top and Bottom rows are walls
        screen[y][x] = -1;
        mvaddch(y, x, '#');
      } else if (x == 0 || x == cols - 1) { // Left and Right columns are walls
        screen[y][x] = -1;
        mvaddch(y, x, '#');
      } else {
        screen[y][x] = freePoolIdx; 
        Cell temp(y, x);
        freePool[freePoolIdx] = temp;

        freePoolIdx++;
      }
    }
  }
  refresh();

  // LOOK AT ME
  // adjust free pool for worm


  // LOOK AT worm array and and find all of the existing cells
  // then take these and create worm cells using the screen make worm cell class
  // that way the screen is up to date.
}

void ScreenImage::makeVacantCell(int row, int col) {
  screen[row][col] = freePoolIdx;
  freePoolIdx++;
}

bool ScreenImage::isAWallCell(int row, int col) {
  if (screen[row][col] == -1)
    return true;
  else
    return false;
}

bool ScreenImage::isAVacantCell(int row, int col) {
  if (screen[row][col] != -1)
    return true;
  else
    return false;
}

bool ScreenImage::isAWormCell(int row, int col) {
  if (screen[row][col] == -1)
    return true;
  else
    return false;
}

bool ScreenImage::makeWormCell(int row, int col) {

  // check for collisions here
  if (screen[row][col] == -1) {
    // std::cout << "gameOver";
    return false;
  }
  // if( isAMunchieCell( row, col ) ) // this needs to be fixed
  // std::cout << "increase length";

  int val = screen[row][col];
  screen[row][col] = -1; // update screen with worm location

  if (val < 2000) {
    // It was a vacant cell index. Remove it from the pool by swapping with last.
    freePool[val] = freePool[(freePoolIdx - 1)];
    freePoolIdx--;
  }

  return true;
}

bool ScreenImage::makeWormCell(Cell &cell) {
  int row = cell.getRow();
  int col = cell.getColumn();
  // std::cout << "makeWormCell r:" << row << "makeWormCell c:" << col <<
  // std::endl;
  return makeWormCell(row, col);
}

bool ScreenImage::isAMunchieCell(Cell &head)
// bool ScreenImage::isAMunchieCell( int row, int col )
{
  if (head.getRow() == munchie.getRow() &&
      head.getColumn() == munchie.getColumn())
    return true;
  else
    return false;
}

bool ScreenImage::isAMunchieCell(int row, int col) {
  if (munchie.getRow() == row && munchie.getColumn() == col)
    return true;
  else
    return false;
}

// this returns a type cell what do i use it for?
void ScreenImage::makeMunchieCell() {

  // srand( getpid() );
  srand(time(NULL));
  int random = rand() % freePoolIdx;

  for (int attempt = 0; attempt < 10; ++attempt) { // Retry loop to find valid spot
    Cell randCell = freePool[random];
    int row = randCell.getRow();
    int col = randCell.getColumn();

    // Safety check: ensure we don't place a munchie on an existing wall or worm segment (-1)
    if (screen[row][col] != -1) {
      munchie = randCell;
      int randMunchie = (rand() % 9) + 1;

      // Use offset of 2000 to prevent data collision with freePool indices
      screen[row][col] = 2000 + randMunchie; 
      mvprintw(row, col, "%i", randMunchie);
      return; // Success!
    }
    random = rand() % freePoolIdx; // Try another random index in the pool
  }

  // Fallback: if no safe spot found in 10 tries, pick any and move on
  Cell fallbackCell = freePool[rand() % freePoolIdx];
  munchie = fallbackCell;
  int row = munchie.getRow();
  int col = munchie.getColumn();
  if (screen[row][col] != -1) {
    int randMunchie = (rand() % 9) + 1;
    screen[row][col] = 2000 + randMunchie;
    mvprintw(row, col, "%i", randMunchie);
  }
}

int ScreenImage::getMunchieSize() {
  int row = munchie.getRow();
  int col = munchie.getColumn();

  // BUG FIX: Subtract offset to return correct size (1-9)
  return screen[row][col] - 2000;
}

bool ScreenImage::isUnused(int row, int col) { return false; }
void ScreenImage::makeWallCell(int row, int col) {}
/*
void ScreenImage::print()
{
  move( 0, 0);
  /*    for(int y = 0; y < rows; y++)
      for( int x = 0; x < cols; x++){
        mvaddch( y, x, '*');
      }

  refresh();
}
*/

void ScreenImage::printB() {
  std::cout << "freePoolIdx " << freePoolIdx << std::endl;
  std::cout << "cols: " << cols << " rows: " << rows << std::endl;

  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++) {
      std::cout << screen[y][x] << " ";
    }
    std::cout << '\n';
  }
  //  for( int i = 0; i < freePoolIdx; i++ )
  // freePool[i].print();
}
