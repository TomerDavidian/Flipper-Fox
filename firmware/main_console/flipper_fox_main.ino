#include <Wire.h>
#include <Servo.h>
#include <Adafruit_GFX.h>// OLED display width, in pixels
#include <Adafruit_SSD1306.h>

#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define SCREEN_WIDTH 128 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET -1
  //flappybird{
const uint8_t BIRD_WIDTH = 8;
const uint8_t BIRD_HEIGHT = 8;
const uint8_t PIPE_WIDTH = 10;
const uint8_t GAP_HEIGHT = 30;
  // Game speed variable (higher value = faster game)
uint8_t gameSpeed = 2;
  // Jump height variable (higher value = higher jump)
int8_t jumpHeight = -3;
int16_t birdY = 32;
int8_t birdVelocity = 0;
uint16_t score = 0;
int16_t pipeX = SCREEN_WIDTH;
uint8_t gapY = 32;
//}
//TTO{
int currentPlayer = 1;
int cursorX = 0;
int cursorY = 0;
char board[3][3] = {
{' ', ' ', ' '},
{' ', ' ', ' '},
{' ', ' ', ' '}
};
//}
//Arkanoid{
int paddleX = 54;
const int PADDLE_Y = 60;
const int PADDLE_WIDTH = 20;
const int PADDLE_HEIGHT = 3;

int ballX = 64;
int ballY = 32;
int ballSpeedX = 1;
int ballSpeedY = 1;
const int BALL_SIZE = 2;

const int BRICK_ROWS = 3;
const int BRICK_COLUMNS = 8;
const int BRICK_WIDTH = 14;
const int BRICK_HEIGHT = 4;
bool bricks[BRICK_ROWS][BRICK_COLUMNS];
//}

//Snake{
// Game constants
const int SNAKE_MAX_LENGTH = 100;
const int GRID_WIDTH = 32;
const int GRID_HEIGHT = 16;
const int CELL_SIZE = 4;

// Game variables
int snakeX[SNAKE_MAX_LENGTH];
int snakeY[SNAKE_MAX_LENGTH];
int snakeLength;
int foodX, foodY;
int direction; // 0: up, 1: right, 2: down, 3: left

//}

int upButton = 2;
int downButton = 18;
int rightButton = 20;
int leftButton = 16;
int selectButton = 17;
int outButton = 21;
int menu = 1;
int i = 0;

#define LOGO_HEIGHT   64
#define LOGO_WIDTH    128

const unsigned char bmp_foxlogo [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xb8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7c, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xe0, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x80, 0xf8, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x01, 0xf8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x03, 0xf0, 0x01, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0xc7, 0xf0, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x77, 0xcf, 0xf0, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xbf, 0xe0, 0x00, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xe0, 0x00, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xc0, 0x80, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0x80, 0x73, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0x80, 0x7f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xff, 0xfc, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xff, 0xf0, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xff, 0xc0, 0x01, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0x00, 0x0f, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xfe, 0x00, 0x03, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xfc, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xf8, 0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xf0, 0x00, 0x1f, 0xe0, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xf0, 0x00, 0xff, 0xf8, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xe0, 0x07, 0xff, 0xfe, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xe0, 0x0f, 0xff, 0xfe, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xc0, 0x3f, 0xff, 0xff, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xc0, 0x7f, 0xff, 0xff, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xc0, 0xff, 0xff, 0xff, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xc1, 0xff, 0xff, 0xff, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xc3, 0xff, 0xff, 0xff, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xc7, 0xff, 0xff, 0xff, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xcf, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xfe, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xee, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xcc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xff, 0x98, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xff, 0xf8, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x01, 0xe4, 0x23, 0x1c, 0x73, 0x83, 0xcc, 0x48, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x01, 0x84, 0x22, 0x94, 0x52, 0x82, 0x12, 0x28, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x01, 0xc4, 0x22, 0x92, 0x62, 0x83, 0x93, 0x30, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x01, 0x84, 0x23, 0x9c, 0x43, 0x82, 0x11, 0x30, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x01, 0x85, 0x22, 0x10, 0x42, 0xc2, 0x1a, 0x58, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x82, 0x00, 0x00, 0xe0, 0x40, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const int bmp_foxallArray_LEN = 1;
const unsigned char* bmp_foxallArray[1] = {
	bmp_foxlogo
};



void setup() {
  Serial.begin(115200);
  //start lcd display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  delay(200);
  display.clearDisplay();
  pinMode(upButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);
  pinMode(rightButton, INPUT_PULLUP);
  pinMode(leftButton, INPUT_PULLUP);
  pinMode(selectButton, INPUT_PULLUP);
  pinMode(outButton, INPUT_PULLUP);
  logo();
  delay(2000);
  updateMenu();
}

void loop() {
  if (!digitalRead(downButton)){
    menu++;
    updateMenu();
    delay(100);
    while (!digitalRead(downButton));
    delay(200);
  }
  if (!digitalRead(upButton)){
    menu--;
    updateMenu();
    delay(100);
    while(!digitalRead(upButton));
    delay(200);
  }
  if (!digitalRead(selectButton)){
    executeAction();
    updateMenu();
    delay(100);
    while (!digitalRead(selectButton));
    delay(200);
  }
}

void updateMenu() {
  switch (menu) {
    case 0:
      menu = 8;
      break;
    case 1:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println(">FlapyBird");
      display.setCursor(0, 20);
      display.println("Tetris");
      display.setCursor(0, 40);
      display.println("Pong");
      display.display(); 
      break;
    case 2:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println("FlapyBird");
      display.setCursor(0, 20);
      display.println(">Tetris");
      display.setCursor(0, 40);
      display.println("Pong");
      display.display(); 
      break;
    case 3:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println("FlapyBird");
      display.setCursor(0, 20);
      display.println("Tetris");
      display.setCursor(0, 40);
      display.println(">Pong");
      display.display(); 
      break;
    case 4:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println(">X O");
      display.setCursor(0, 20);
      display.println("Snake");
      display.setCursor(0, 40);
      display.println("Arkanoid");
      display.display();
      break;
    case 5:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println("X O");
      display.setCursor(0, 20);
      display.println(">Snake");
      display.setCursor(0, 40);
      display.println("Arkanoid");
      display.display();
      break;
    case 6:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println("X O");
      display.setCursor(0, 20);
      display.println("Snake");
      display.setCursor(0, 40);
      display.println(">Arkanoid");
      display.display();
      break;
    case 7:
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(0, 0);
      display.println(">turn OFF");
      display.display();
      break;
    case 8:
      menu = 0;
      break;
  }
}

void executeAction() {
  switch (menu) {
    case 1:
      i = 0;
      action1();
      break;
    case 2:
      i = 0;
      action2();
      break;
    case 3:
      i = 0;
      action3();
      break;
    case 4:
      i = 0;
      action4();
      break;
    case 5:
      i = 0;
      action5();
      break;
    case 6:
      i = 0;
      action6();
      break;
    case 7:
      i = 0;
      clear();
      break;
  }
}

void action1() {
  display.clearDisplay();
  display.display();
  while (digitalRead(outButton) == HIGH){
    // Game logic
    if (digitalRead(selectButton) == LOW) {
      birdVelocity = jumpHeight - gameSpeed / 2;  // Adjust jump strength based on game speed
    }
    
    birdY += birdVelocity;
    birdVelocity += 1;
    
    if (birdY > SCREEN_HEIGHT - BIRD_HEIGHT) {
      birdY = SCREEN_HEIGHT - BIRD_HEIGHT;
      birdVelocity = 0;
    }
    
    if (birdY < 0) {
      birdY = 0;
      birdVelocity = 0;
    }
    
    pipeX -= gameSpeed;  // Use gameSpeed for pipe movement
    if (pipeX < -PIPE_WIDTH) {
      pipeX = SCREEN_WIDTH;
      gapY = random(10, SCREEN_HEIGHT - GAP_HEIGHT - 10);
      score++;
    }
    
    // Collision detection
    if (pipeX < BIRD_WIDTH && pipeX + PIPE_WIDTH > 0) {
      if (birdY < gapY || birdY + BIRD_HEIGHT > gapY + GAP_HEIGHT) {
        // Game over
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(30, 30);
        display.print(F("Game Over!"));
        display.display();
        delay(1000);
        birdY = 32;
        birdVelocity = 0;
        pipeX = SCREEN_WIDTH;
        score = 0;
      }
    }
    
    // Drawing
    display.clearDisplay();
    
    display.fillRect(0, birdY, BIRD_WIDTH, BIRD_HEIGHT, SSD1306_WHITE);
    display.fillRect(pipeX, 0, PIPE_WIDTH, gapY, SSD1306_WHITE);
    display.fillRect(pipeX, gapY + GAP_HEIGHT, PIPE_WIDTH, SCREEN_HEIGHT - (gapY + GAP_HEIGHT), SSD1306_WHITE);
    
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.print(F("Score: "));
    display.print(score);
    
    display.display();
    
    delay(20 - gameSpeed);  // Adjust frame rate based on game speed
  }
}
void action2() {

}
void action3() {

}
void action4() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  drawBoard();
  while (digitalRead(selectButton) == LOW){}

  while (digitalRead(outButton) == HIGH){
    handleInput_TTO();
    drawBoard();
    checkWin();
  }
}
void action5() {
  /*display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  resetGame_S();
  while (digitalRead(outButton) == HIGH){
    handleInput_S();
    updateGame_S();
    drawGame_S();
    display.display();
    delay(150); // Adjust for game speed
  }*/
}
void action6() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  initializeBricks();

  while (digitalRead(outButton) == HIGH){
    handleInputA();
    updateGame();
    drawGame();
    display.display();
    delay(20); // Adjust for game speed
  }
}
void clear(){
  logo();
  delay(2000);
  display.clearDisplay();
  display.display();
  //display.println(".");
  while (digitalRead(outButton) == HIGH){
  }
  menu = 1;
}
void logo(void) {
  display.clearDisplay();
  display.drawBitmap(
    (display.width()  - LOGO_WIDTH ) / 2,
    (display.height() - LOGO_HEIGHT) / 2,
    bmp_foxlogo, LOGO_WIDTH, LOGO_HEIGHT, 1);
  display.display();
  delay(1000);
}
void handleInput_TTO() {
    if (digitalRead(upButton) == LOW) {
      cursorY = (cursorY - 1 + 3) % 3;
      delay(200);
    }
    if (digitalRead(downButton) == LOW) {
      cursorY = (cursorY + 1) % 3;
      delay(200);
    }
    if (digitalRead(leftButton) == LOW) {
      cursorX = (cursorX - 1 + 3) % 3;
      delay(200);
    }
    if (digitalRead(rightButton) == LOW) {
      cursorX = (cursorX + 1) % 3;
      delay(200);
    }
    if (digitalRead(selectButton) == LOW) {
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
      resetGame_TTO();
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
      resetGame_TTO();
    }
  }

void resetGame_TTO() {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        board[i][j] = ' ';
      }
    }
    currentPlayer = 1;
    cursorX = 0;
    cursorY = 0;
  }
  void initializeBricks() {
  for (int r = 0; r < BRICK_ROWS; r++) {
    for (int c = 0; c < BRICK_COLUMNS; c++) {
      bricks[r][c] = true;
    }
  }
}
void handleInputA() {
  if (digitalRead(leftButton) == LOW && paddleX > 0) {
    paddleX -= 2;
  }
  if (digitalRead(rightButton) == LOW && paddleX < SCREEN_WIDTH - PADDLE_WIDTH) {
    paddleX += 2;
  }
}
void updateGame() {
  // Move ball
  ballX += ballSpeedX;
  ballY += ballSpeedY;
  
  // Ball collision with walls
  if (ballX <= 0 || ballX >= SCREEN_WIDTH - BALL_SIZE) {
    ballSpeedX = -ballSpeedX;
  }
  if (ballY <= 0) {
    ballSpeedY = -ballSpeedY;
  }
  
  // Ball collision with paddle
  if (ballY >= PADDLE_Y - BALL_SIZE && 
      ballX >= paddleX && ballX <= paddleX + PADDLE_WIDTH) {
    ballSpeedY = -ballSpeedY;
  }
  
  // Ball collision with bricks
  for (int r = 0; r < BRICK_ROWS; r++) {
    for (int c = 0; c < BRICK_COLUMNS; c++) {
      if (bricks[r][c]) {
        int brickX = c * (BRICK_WIDTH + 2);
        int brickY = r * (BRICK_HEIGHT + 2) + 10;
        if (ballX >= brickX && ballX <= brickX + BRICK_WIDTH &&
            ballY >= brickY && ballY <= brickY + BRICK_HEIGHT) {
          bricks[r][c] = false;
          ballSpeedY = -ballSpeedY;
        }
      }
    }
  }
  
  // Game over condition
  if (ballY >= SCREEN_HEIGHT) {
    display.clearDisplay();
    display.setCursor(30, 30);
    display.print("Game Over!");
    display.display();
    delay(2000);
    resetGameA();
  }
}
void drawGame() {
  display.clearDisplay();
  
  // Draw paddle
  display.fillRect(paddleX, PADDLE_Y, PADDLE_WIDTH, PADDLE_HEIGHT, SSD1306_WHITE);
  
  // Draw ball
  display.fillRect(ballX, ballY, BALL_SIZE, BALL_SIZE, SSD1306_WHITE);
  
  // Draw bricks
  for (int r = 0; r < BRICK_ROWS; r++) {
    for (int c = 0; c < BRICK_COLUMNS; c++) {
      if (bricks[r][c]) {
        display.drawRect(c * (BRICK_WIDTH + 2), r * (BRICK_HEIGHT + 2) + 10, 
                         BRICK_WIDTH, BRICK_HEIGHT, SSD1306_WHITE);
      }
    }
  }
}
void resetGameA() {
  paddleX = 54;
  ballX = 64;
  ballY = 32;
  ballSpeedX = 1;
  ballSpeedY = 1;
  initializeBricks();
}
void resetGame_S() {
  snakeLength = 1;
  snakeX[0] = GRID_WIDTH / 2;
  snakeY[0] = GRID_HEIGHT / 2;
  direction = 1; // Start moving right
  //spawnFood();
}
void handleInput_S() {
  if (digitalRead(upButton) == LOW && direction != 2) direction = 0;
  if (digitalRead(rightButton) == LOW && direction != 3) direction = 1;
  if (digitalRead(downButton) == LOW && direction != 0) direction = 2;
  if (digitalRead(leftButton) == LOW && direction != 1) direction = 3;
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
  resetGame_S();
}
