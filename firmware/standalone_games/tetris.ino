#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int BLOCK_SIZE = 3;
const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;
const int BOARD_TOP = 4;
const int BOARD_LEFT = 34;

const int LEFT_BUTTON = 2;
const int RIGHT_BUTTON = 3;
const int ROTATE_BUTTON = 4;

byte board[BOARD_HEIGHT][BOARD_WIDTH] = {0};

const byte SHAPES[7][4] = {
  {0x4640, 0x0E40, 0x4C40, 0x4E00}, // 'T'
  {0x8C40, 0x6C00, 0x8C40, 0x6C00}, // 'S'
  {0x4C80, 0xC600, 0x4C80, 0xC600}, // 'Z'
  {0x4444, 0x0F00, 0x4444, 0x0F00}, // 'I'
  {0x44C0, 0x8E00, 0xC880, 0xE200}, // 'L'
  {0x88C0, 0xE800, 0xC440, 0x2E00}, // 'J'
  {0xCC00, 0xCC00, 0xCC00, 0xCC00}  // 'O'
};

int currentPiece, currentRotation, pieceX, pieceY;
unsigned long lastFall = 0;
int fallInterval = 1000;

// New variable for block speed
int blockSpeed = 3; // Blocks per second

void setup() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;);
  }
  display.clearDisplay();
  display.display();

  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);
  pinMode(ROTATE_BUTTON, INPUT_PULLUP);

  randomSeed(analogRead(0));
  newPiece();
  updateFallInterval();
}

void loop() {
  handleInput();
  
  if (millis() - lastFall > fallInterval) {
    if (canMove(pieceX, pieceY + 1, currentRotation)) {
      pieceY++;
    } else {
      placePiece();
      clearLines();
      newPiece();
    }
    lastFall = millis();
  }
  
  drawGame();
}

void newPiece() {
  currentPiece = random(7);
  currentRotation = 0;
  pieceX = BOARD_WIDTH / 2 - 2;
  pieceY = 0;
}

void updateFallInterval() {
  fallInterval = 1000 / blockSpeed;
}

boolean canMove(int x, int y, int rotation) {
  uint16_t piece = SHAPES[currentPiece][rotation];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if ((piece & (0x8000 >> (i * 4 + j))) && (x + j < 0 || x + j >= BOARD_WIDTH || y + i >= BOARD_HEIGHT || board[y + i][x + j])) {
        return false;
      }
    }
  }
  return true;
}

void placePiece() {
  uint16_t piece = SHAPES[currentPiece][currentRotation];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (piece & (0x8000 >> (i * 4 + j))) {
        board[pieceY + i][pieceX + j] = 1;
      }
    }
  }
}

void clearLines() {
  for (int i = BOARD_HEIGHT - 1; i >= 0; i--) {
    bool fullLine = true;
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (!board[i][j]) {
        fullLine = false;
        break;
      }
    }
    if (fullLine) {
      for (int k = i; k > 0; k--) {
        memcpy(board[k], board[k-1], BOARD_WIDTH);
      }
      memset(board[0], 0, BOARD_WIDTH);
      i++;  // Check the same line again
    }
  }
}

void handleInput() {
  if (digitalRead(LEFT_BUTTON) == LOW && canMove(pieceX - 1, pieceY, currentRotation)) {
    pieceX--;
  }
  if (digitalRead(RIGHT_BUTTON) == LOW && canMove(pieceX + 1, pieceY, currentRotation)) {
    pieceX++;
  }
  if (digitalRead(ROTATE_BUTTON) == LOW) {
    int newRotation = (currentRotation + 1) % 4;
    if (canMove(pieceX, pieceY, newRotation)) {
      currentRotation = newRotation;
    }
  }
}

void drawGame() {
  display.clearDisplay();

  // Draw board
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j]) {
        display.fillRect(BOARD_LEFT + j * BLOCK_SIZE, BOARD_TOP + i * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, SSD1306_WHITE);
      }
    }
  }

  // Draw current piece
  uint16_t piece = SHAPES[currentPiece][currentRotation];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (piece & (0x8000 >> (i * 4 + j))) {
        display.fillRect(BOARD_LEFT + (pieceX + j) * BLOCK_SIZE, BOARD_TOP + (pieceY + i) * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, SSD1306_WHITE);
      }
    }
  }

  // Draw board border
  display.drawRect(BOARD_LEFT - 1, BOARD_TOP - 1, BOARD_WIDTH * BLOCK_SIZE + 2, BOARD_HEIGHT * BLOCK_SIZE + 2, SSD1306_WHITE);

  display.display();
}