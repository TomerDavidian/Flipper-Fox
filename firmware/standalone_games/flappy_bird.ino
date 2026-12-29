#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const uint8_t BUTTON_PIN = 2;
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

void setup() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();
  display.display();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  // Game logic
  if (digitalRead(BUTTON_PIN) == LOW) {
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