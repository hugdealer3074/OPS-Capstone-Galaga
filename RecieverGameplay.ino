// #include <SPI.h>
// #include <RF24.h>
// #include <Wire.h>
// #include <U8g2lib.h>
// #include <Arduino.h>

// RF24 radio(9, 10);
// const byte address[6] = "00001";

// struct DataPacket {
//   float angle;
//   int shoot;
// };

// const uint8_t st_bitmap_bee[] = { 0x66, 0xff, 0xbd, 0xff, 0x42 };
// const uint8_t st_bitmap_butterfly[] = { 0xc3, 0xe7, 0x7e, 0xe7, 0xc3 };
// const uint8_t st_bitmap_boss[] = { 0xff, 0xbd, 0xff, 0x7e, 0x42 };

// const uint8_t galaga_ship[] = {
//   0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x24, 0x66, 
//   0x42, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
// };

// const uint8_t st_bitmap_explosion[]  = 
// { 0xaa, 0x55, 0xaa, 0x55, 0xaa
// };

// //player location variables
// int playerX = 56; // start center
// const int playerY = 50;
// // bullet variables
// bool bulletActive = false;
// int bulletX, bulletY;

// #define NUM_ENEMIES 6

// const int UI_HEIGHT = 12;

// int enemyX[NUM_ENEMIES];
// int enemyY[NUM_ENEMIES];

// int baseX[NUM_ENEMIES]; // formation positions
// int baseY[NUM_ENEMIES];

// int enemyState[NUM_ENEMIES]; // 0 = formation, 1 = diving
// bool enemyAlive[NUM_ENEMIES];

// int hitCount =0;

// //levels
// int currentWave = 1;
// bool waveCleared = false;
// unsigned long waveTimer = 0;

// //lives
// int lives = 3;
// bool gameOver = false;
// // GAME STATES: 0 = Start Screen, 1 = Playing, 2 = Game Over
// int gameState = 0; 

// bool allEnemiesDead() {
//   for (int i = 0; i < NUM_ENEMIES; i++) {
//     if (enemyAlive[i]) return false;
//   }
//   return true;
// }

// void startNextWave() {
//   for (int i = 0; i < NUM_ENEMIES; i++) {
//     enemyAlive[i] = true;
//     baseX[i] = 20 + (i % 3) * 30;
//     baseY[i] = UI_HEIGHT + 5 + (i / 3) * 10 + (currentWave % 3) * 3;
//     enemyX[i] = baseX[i];
//     enemyY[i] = baseY[i];
//     enemyState[i] = 0;
//   }
// }
// void resetGame() {
//   lives = 3;
//   hitCount = 0;
//   currentWave = 1;
//   waveCleared = false;
//   startNextWave();
// }


// DataPacket data;

// // OLED (your working setup)
// U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// void setup() {
//   Serial.begin(9600);

//   // RF24 setup
//   radio.begin();
//   radio.setChannel(76);              // IMPORTANT stability fix
//   radio.setDataRate(RF24_250KBPS);   // more reliable than default
//   radio.setPALevel(RF24_PA_LOW);

//   radio.openReadingPipe(0, address);
//   radio.startListening();

//   for (int i = 0; i < NUM_ENEMIES; i++) {
//   baseX[i] = 20 + (i % 3) * 30; // 3 columns
//   baseY[i] = UI_HEIGHT + 5 + (i / 3) * 10;  // 2 rows

//   enemyX[i] = baseX[i];
//   enemyY[i] = baseY[i];

//   enemyState[i] = 0;
//   enemyAlive[i] = true;
//   }


//   // OLED setup
//   u8g2.begin();
// }

// void loop() {

//   bool received = false;

//   if (radio.available()) {
//     radio.read(&data, sizeof(data));
//     received = true;

//     Serial.print("Angle: ");
//     Serial.print(data.angle);
//     Serial.print("  Shoot: ");
//     Serial.println(data.shoot);
//   }


//   // OLED DRAW (PAGE MODE)
//   u8g2.firstPage();
//   do {
//     u8g2.setFont(u8g2_font_ncenB08_tr);

//     if (received) {
//       u8g2.setCursor(0, 15);
//       u8g2.print("ANGLE: ");
//       u8g2.print(data.angle);

//       u8g2.setCursor(0, 35);
//       u8g2.print("SHOOT: ");
//       u8g2.print(data.shoot);

//       // visual indicator for shooting
//       if (data.shoot == 1) {
//         u8g2.drawBox(100, 20, 20, 20);
//       }

//      } 
//   
//if (gameOver) {
//   // draw game over screen instead of gameplay
//   u8g2.setFont(u8g2_font_ncenB08_tr);
//   u8g2.setCursor(20, 30);
//   u8g2.print("GAME OVER");

//   u8g2.setCursor(15, 50);
//   u8g2.print("Hits: ");
//   u8g2.print(hitCount);
//   // press shoot to restart
// if (data.shoot == 1) {
//   lives = 3;
//   hitCount = 0;
//   currentWave = 1;
//   gameOver = false;

//   startNextWave(); // reset enemies
// }

//   continue; // skip the rest of the game logic
// }
//       if (waveCleared && millis() - waveTimer < 1500) {
//   u8g2.setFont(u8g2_font_ncenB08_tr);
//   u8g2.setCursor(30, 35);
//   u8g2.print("WAVE ");
//   u8g2.print(currentWave + 1);
//   continue;
// }
//       if (allEnemiesDead() && !waveCleared) {
//         waveCleared = true;
//         waveTimer = millis();
//       }
//       if (waveCleared && millis() - waveTimer > 1500) {
//         currentWave++;
//         startNextWave();
//         waveCleared = false;
//       }


//       //reading keys
//       if (Serial.available()) {
//         char c = Serial.read();

//         if (c == 'a') data.angle -= 10;
//         if (c == 'd') data.angle += 10;
//         if (c == ' ') data.shoot = 1;
//       }
//       else {
//         data.shoot = 0;
//       }
//       //u8g2.setCursor(0, 30);
//       //u8g2.print("WAITING DATA...");
      
//       if (data.angle > 5){
//         playerX += 1;
//       }
//       else if (data.angle < -5){
//         playerX -= 1;
//       }
//       playerX = constrain(playerX, 5, 112);
//       // draw player ship
//       //u8g2.drawBitmap(playerX, playerY, 1, 16, galaga_ship);

//       if (data.shoot == 1 && !bulletActive){
//         bulletActive = true;
//         bulletX = playerX + 4;
//         bulletY = playerY;
//       }
//       if (bulletActive) {
//         bulletY -= 3;
//         if (bulletY < UI_HEIGHT){
//           bulletActive = false;
//         }
//       }
//       // for (int i = 0; i < NUM_ENEMIES; i++) {
//       //   enemyY[i] += 1;

//       //   if (enemyY[i] > 64) {
//       //     enemyY[i] = 0;
//       //     enemyX[i] = random(0, 120);
//       //   }
//       // }
//       for (int i = 0; i < NUM_ENEMIES; i++) {
//         if (enemyState[i] == 0) {
//           //  FORMATION (slight wiggle)
//           enemyX[i] = baseX[i] + sin(millis() / 300.0 + i) * 5;

//           // randomly start diving
//           if (random(0, max(50, 200 - currentWave * 20)) == 0){
//             enemyState[i] = 1;
//           }
//         }

//         else if (enemyState[i] == 1) {
//           //  DIVING (move down + curve)
//           enemyY[i] += 1;
//           enemyX[i] -= 1;
//           //if (enemyX[i] < playerX) enemyX[i] += 1;
//           //else enemyX[i] -= 1;

//           // reset when off screen
//           if (enemyY[i] > 64-5) {
//             enemyY[i] = baseY[i];
//             enemyX[i] = baseX[i];
//             enemyState[i] = 0;
//           }
//         }
//       }
//       for (int i = 0; i < NUM_ENEMIES; i++) {
//   if (enemyAlive[i]) {
//     // simple collision box
//     if (
//       (playerX + 10 > enemyX[i] && playerX < enemyX[i] + 8) &&
//       (playerY + 16 > enemyY[i] && playerY < enemyY[i] + 5)
//     ) {
//       enemyAlive[i] = false; // remove enemy
//       lives--;

//       // reset bullet too (optional)
//       bulletActive = false;

//       // check game over
//       if (lives <= 0) {
//         gameOver = true;
//       }
//     }
//   }
// }
//       for (int i = 0; i < NUM_ENEMIES; i++) {
//         if (bulletActive && enemyAlive[i]  &&
//           (bulletX + 2 > enemyX[i] && bulletX < enemyX[i] + 8) &&
//           (bulletY+4 > enemyY[i] && bulletY < enemyY[i] + 5)) {

//           bulletActive = false;
//           enemyState[i] = 0;
//           enemyAlive[i] = false; //disappear
//           hitCount +=1;
//         }
//       }
//     // ===== UI (TOP BAR) =====
//   u8g2.setFont(u8g2_font_5x7_tr);
//   u8g2.setCursor(5, 8);
//   u8g2.print("GALAGA Wave ");
//   u8g2.print(currentWave);
//   u8g2.setCursor(95, 8);
//   u8g2.print("Hit:");
//   u8g2.print(hitCount);
//   u8g2.setCursor(74, 8);
// u8g2.print("L:");
// u8g2.print(lives);

//   // divider
//   u8g2.drawLine(0, 10, 128, 10);

//   // ===== ENEMIES =====
//   for (int i = 0; i < NUM_ENEMIES; i++) {
//     if (enemyAlive[i]) {
//       if (i % 3 == 0)
//         u8g2.drawBitmap(enemyX[i], enemyY[i], 1, 5, st_bitmap_bee);
//       else if (i % 3 == 1)
//         u8g2.drawBitmap(enemyX[i], enemyY[i], 1, 5, st_bitmap_butterfly);
//       else
//         u8g2.drawBitmap(enemyX[i], enemyY[i], 1, 5, st_bitmap_boss);
//     }
//   }

//   // ===== PLAYER =====
//   u8g2.drawBitmap(playerX, playerY, 1, 16, galaga_ship);

//   // ===== BULLET =====
//   if (bulletActive) {
//     u8g2.drawBox(bulletX, bulletY, 2, 4);
//   }
    
//   
//   } while (u8g2.nextPage());
// }

// ==================== LIBRARIES ========================

#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <Arduino.h>
#include <math.h>

// ==================== RF SETUP =========================
RF24 radio(9, 10);
const byte address[6] = "00001";

struct DataPacket {
  float angle;
  int shoot;
};

DataPacket data;

// ======================================================
// ==================== BITMAPS ==========================
// ======================================================
const uint8_t st_bitmap_bee[] = { 0x66, 0xff, 0xbd, 0xff, 0x42 };
const uint8_t st_bitmap_butterfly[] = { 0xc3, 0xe7, 0x7e, 0xe7, 0xc3 };
const uint8_t st_bitmap_boss[] = { 0xff, 0xbd, 0xff, 0x7e, 0x42 };

const uint8_t galaga_ship[] = {
  0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x24, 0x66, 
  0x42, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// ======================================================
// ==================== GAME GLOBALS =====================
// ======================================================
#define NUM_ENEMIES 3
const int UI_HEIGHT = 10;

// GAME STATES: 0 = Start Screen, 1 = Playing, 2 = Game Over
int gameState = 0; 

int playerX = 56;
const int playerY = 50;

bool bulletActive = false;
int bulletX, bulletY;

int enemyX[NUM_ENEMIES], enemyY[NUM_ENEMIES];
int baseX[NUM_ENEMIES], baseY[NUM_ENEMIES];
int enemyState[NUM_ENEMIES];
bool enemyAlive[NUM_ENEMIES];

int hitCount = 0;
int currentWave = 1;
bool waveCleared = false;
unsigned long waveTimer = 0;
int lives = 3;

U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// ======================================================
// ==================== HELPERS ==========================
// ======================================================
bool allEnemiesDead() {
  for (int i = 0; i < NUM_ENEMIES; i++) {
    if (enemyAlive[i]) return false;
  }
  return true;
}

void resetGame() {
  lives = 3;
  hitCount = 0;
  currentWave = 1;
  waveCleared = false;
  startNextWave();
}

void startNextWave() {
  for (int i = 0; i < NUM_ENEMIES; i++) {
    enemyAlive[i] = true;
    baseX[i] = 20 + (i % 3) * 30;
    baseY[i] = UI_HEIGHT + 5 + (i / 3) * 10;
    enemyX[i] = baseX[i];
    enemyY[i] = baseY[i];
    enemyState[i] = 0;
  }
}

// ======================================================
// ==================== SETUP ============================
// ======================================================
void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.setChannel(76);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(0, address);
  radio.startListening();

  u8g2.begin();
  resetGame();
}

// ======================================================
// ==================== MAIN LOOP ========================
// ======================================================
void loop() {
  // 1. INPUT HANDLING
  if (radio.available()) {
    radio.read(&data, sizeof(data));
  }
  //reading keys
      if (Serial.available()) {
        char c = Serial.read();

        if (c == 'a') data.angle =- 10;
        if (c == 'd') data.angle = 10;
        if (c == ' ') data.shoot = 1;
      }
      

  // 2. STATE LOGIC
  switch (gameState) {
    
    case 0: // START SCREEN
      if (data.shoot == 1) {
        resetGame();
        gameState = 1;
        delay(200); // Debounce
      }
      break;

    case 1: // PLAYING
      if (waveCleared) {
        if (millis() - waveTimer > 2000) {
          currentWave++;
          startNextWave();
          waveCleared = false;
        }
      } else {
        // Player Movement
        if (data.angle > 5) playerX += 2;
        else if (data.angle < -5) playerX -= 2;
        playerX = constrain(playerX, 5, 115);

        // Shooting
        if (data.shoot == 1 && !bulletActive) {
          bulletActive = true;
          bulletX = playerX + 3;
          bulletY = playerY;
        }
        if (bulletActive) {
          bulletY -= 2;
          if (bulletY < UI_HEIGHT) bulletActive = false;
        }

        // Enemies
        for (int i = 0; i < NUM_ENEMIES; i++) {
          if (!enemyAlive[i]) continue;
          
          if (enemyState[i] == 0) {
            enemyX[i] = baseX[i] + sin(millis() / 300.0 + i) * 5;
            if (random(0, 500) == 0) enemyState[i] = 1;
          } else {
            enemyY[i] += 1;
            if (enemyX[i] < playerX) enemyX[i]++; else enemyX[i]--;
            if (enemyY[i] > 64) { enemyY[i] = baseY[i]; enemyState[i] = 0; }
          }

          // Bullet Collision
          if (bulletActive && bulletX > enemyX[i] && bulletX < enemyX[i] + 8 &&
              bulletY > enemyY[i] && bulletY < enemyY[i] + 7) {
            bulletActive = false;
            enemyAlive[i] = false;
            hitCount++;
          }

          // Player Collision
          if (playerX + 8 > enemyX[i] && playerX < enemyX[i] + 8 &&
              playerY + 8 > enemyY[i] && playerY < enemyY[i] + 5) {
            lives--;
            enemyAlive[i] = false;
            if (lives <= 0) gameState = 2; // Go to End Screen
          }
        }
        if (allEnemiesDead()) { waveCleared = true; waveTimer = millis(); }
      }
      break;

    case 2: // END SCREEN
      if (data.shoot == 1) {
        gameState = 0; // Return to Start Screen
        delay(200); 
      }
      break;
  }

  // 3. DRAW LOOP
  u8g2.firstPage();
  do {
    if (gameState == 0) {
      u8g2.setFont(u8g2_font_ncenB14_tr);
      u8g2.drawStr(15, 30, "GALAGA");
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.drawStr(20, 50, "PRESS SHOOT TO START");
    } 
    else if (gameState == 1) {
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.setCursor(5, 8); u8g2.print("W:"); u8g2.print(currentWave);
      u8g2.setCursor(45, 8); u8g2.print("HITS:"); u8g2.print(hitCount);
      u8g2.setCursor(100, 8); u8g2.print("L:"); u8g2.print(lives);
      u8g2.drawLine(0, 10, 128, 10);

      if (waveCleared) {
        u8g2.setCursor(40, 35); u8g2.print("WAVE "); u8g2.print(currentWave + 1);
      } else {
        u8g2.drawBitmap(playerX, playerY, 1, 10, galaga_ship);
        if (bulletActive) u8g2.drawBox(bulletX, bulletY, 2, 3);
        for (int i = 0; i < NUM_ENEMIES; i++) {
          if (enemyAlive[i]) {
            const uint8_t* sprite = (i % 3 == 0) ? st_bitmap_bee : (i % 3 == 1) ? st_bitmap_butterfly : st_bitmap_boss;
            u8g2.drawBitmap(enemyX[i], enemyY[i], 1, 5, sprite);
          }
        }
      }
    } 
    else if (gameState == 2) {
      u8g2.setFont(u8g2_font_ncenB08_tr);
      u8g2.drawStr(30, 25, "GAME OVER");
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.setCursor(35, 40); u8g2.print("Total Hits: "); u8g2.print(hitCount);
      u8g2.setCursor(35, 50); u8g2.print("Wave Reached: "); u8g2.print(currentWave);
      u8g2.drawStr(30, 62, "SHOOT TO RESTART");
    }
  } while (u8g2.nextPage());

  delay(10);
}
