

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Game constants
const int SNAKE_MAX_LENGTH = 100;
const int GRID_WIDTH = 32;
const int GRID_HEIGHT = 16;
const int CELL_SIZE = 4;

// Button pins
const int UP_BUTTON = 2;
const int DOWN_BUTTON = 3;
const int LEFT_BUTTON = 4;
const int RIGHT_BUTTON = 5;

// Game variables
int snakeX[SNAKE_MAX_LENGTH];
int snakeY[SNAKE_MAX_LENGTH];
int snakeLength;
int foodX, foodY;
int direction; // 0: up, 1: right, 2: down, 3: left

void setup() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  pinMode(UP_BUTTON, INPUT_PULLUP);
  pinMode(DOWN_BUTTON, INPUT_PULLUP);
  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);
  
  resetGame();
}

void loop() {
  handleInput_S();
  updateGame_S();
  drawGame_S();
  display.display();
  delay(150); // Adjust for game speed
}

void resetGame() {
  snakeLength = 1;
  snakeX[0] = GRID_WIDTH / 2;
  snakeY[0] = GRID_HEIGHT / 2;
  direction = 1; // Start moving right
  spawnFood();
}

void handleInput_S() {
  if (digitalRead(UP_BUTTON) == LOW && direction != 2) direction = 0;
  if (digitalRead(RIGHT_BUTTON) == LOW && direction != 3) direction = 1;
  if (digitalRead(DOWN_BUTTON) == LOW && direction != 0) direction = 2;
  if (digitalRead(LEFT_BUTTON) == LOW && direction != 1) direction = 3;
}

void updateGame_S() {
  // Move snake body
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i-1];
    snakeY[i] = snakeY[i-1];
  }
  
  // Move snake head
  switch (direction) {
    case 0: snakeY[0]--; break; // Up
    case 1: snakeX[0]++; break; // Right
    case 2: snakeY[0]++; break; // Down
    case 3: snakeX[0]--; break; // Left
  }
  
  // Check for wall collision
  if (snakeX[0] < 0 || snakeX[0] >= GRID_WIDTH || snakeY[0] < 0 || snakeY[0] >= GRID_HEIGHT) {
    gameOver();
    return;
  }
  
  // Check for self collision
  for (int i = 1; i < snakeLength; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      gameOver();
      return;
    }
  }
  
  // Check for food collision
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    snakeLength++;
    spawnFood();
  }
}

void drawGame_S() {
  display.clearDisplay();
  
  // Draw snake
  for (int i = 0; i < snakeLength; i++) {
    display.fillRect(snakeX[i] * CELL_SIZE, snakeY[i] * CELL_SIZE, CELL_SIZE, CELL_SIZE, SSD1306_WHITE);
  }
  
  // Draw food
  display.fillRect(foodX * CELL_SIZE, foodY * CELL_SIZE, CELL_SIZE, CELL_SIZE, SSD1306_WHITE);
  
  // Draw score
  display.setCursor(0, 0);
  display.print("Score: ");
  display.print(snakeLength - 1);
}

void spawnFood() {
  bool validSpawn;
  do {
    validSpawn = true;
    foodX = random(GRID_WIDTH);
    foodY = random(GRID_HEIGHT);
    for (int i = 0; i < snakeLength; i++) {
      if (foodX == snakeX[i] && foodY == snakeY[i]) {
        validSpawn = false;
        break;
      }
    }
  } while (!validSpawn);
}

void gameOver() {
  display.clearDisplay();
  display.setCursor(30, 30);
  display.print("Game Over!");
  display.setCursor(20, 40);
  display.print("Score: ");
  display.print(snakeLength - 1);
  display.display();
  delay(2000);
  resetGame();
}