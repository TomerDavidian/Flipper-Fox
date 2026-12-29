#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

char board[3][3] = {
  {' ', ' ', ' '},
  {' ', ' ', ' '},
  {' ', ' ', ' '}
};

int currentPlayer = 1;
int cursorX = 0;
int cursorY = 0;

const int buttonPinUp = 2;
const int buttonPinDown = 3;
const int buttonPinLeft = 4;
const int buttonPinRight = 5;
const int buttonPinSelect = 6;

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  pinMode(buttonPinUp, INPUT_PULLUP);
  pinMode(buttonPinDown, INPUT_PULLUP);
  pinMode(buttonPinLeft, INPUT_PULLUP);
  pinMode(buttonPinRight, INPUT_PULLUP);
  pinMode(buttonPinSelect, INPUT_PULLUP);
  
  drawBoard();
}

void loop() {
  handleInput();
  drawBoard();
  checkWin();
}

void handleInput() {
  if (digitalRead(buttonPinUp) == LOW) {
    cursorY = (cursorY - 1 + 3) % 3;
    delay(200);
  }
  if (digitalRead(buttonPinDown) == LOW) {
    cursorY = (cursorY + 1) % 3;
    delay(200);
  }
  if (digitalRead(buttonPinLeft) == LOW) {
    cursorX = (cursorX - 1 + 3) % 3;
    delay(200);
  }
  if (digitalRead(buttonPinRight) == LOW) {
    cursorX = (cursorX + 1) % 3;
    delay(200);
  }
  if (digitalRead(buttonPinSelect) == LOW) {
    if (board[cursorY][cursorX] == ' ') {
      board[cursorY][cursorX] = (currentPlayer == 1) ? 'X' : 'O';
      currentPlayer = 3 - currentPlayer;  // Switch player (1 -> 2, 2 -> 1)
    }
    delay(200);
  }
}

void drawBoard() {
  display.clearDisplay();
  
  // Draw grid
  display.drawLine(42, 0, 42, 64, SSD1306_WHITE);
  display.drawLine(84, 0, 84, 64, SSD1306_WHITE);
  display.drawLine(0, 21, 128, 21, SSD1306_WHITE);
  display.drawLine(0, 42, 128, 42, SSD1306_WHITE);
  
  // Draw X's and O's
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      display.setCursor(j * 42 + 18, i * 21 + 7);
      display.print(board[i][j]);
    }
  }
  
  // Draw cursor
  display.drawRect(cursorX * 42, cursorY * 21, 42, 21, SSD1306_WHITE);
  
  display.display();
}

void checkWin() {
  char winner = ' ';
  
  // Check rows and columns
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') winner = board[i][0];
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') winner = board[0][i];
  }
  
  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') winner = board[0][0];
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') winner = board[0][2];
  
  if (winner != ' ') {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Player ");
    display.print(winner);
    display.print(" wins!");
    display.display();
    delay(3000);
    resetGame();
  }
  
  // Check for draw
  bool isDraw = true;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') isDraw = false;
    }
  }
  
  if (isDraw) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("It's a draw!");
    display.display();
    delay(3000);
    resetGame();
  }
}

void resetGame() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }
  currentPlayer = 1;
  cursorX = 0;
  cursorY = 0;
}