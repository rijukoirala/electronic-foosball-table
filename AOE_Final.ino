#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int p1Sensor1 = 6;
const int p1Sensor2 = 7;
const int p2Sensor1 = A0;
const int p2Sensor2 = A1;

//for fouls (removing pts) and moving between options in the beginning
const int p1Button = 10; 
const int p2Button = 13;

const int resetButton = 8;
const int buzzer = 9;
 
const int Eb5 = 622;  
const int Bb5 = 932;  
const int D5_f  = 587;
const int G5_f  = 784;
const int A5_f  = 880;
const int Bb5_f = 932;
const int C6_f  = 1047;
const int D6_f  = 1175;
const int Eb6_f = 1244;
const int F6_f  = 1397;
const int C5 = 523;
const int D5 = 587;
const int E5 = 659;
const int F5 = 698;
const int G5 = 784;
const int C4 = 264;
const int EFlat4 = 311;
const int F4 = 349;
const int G4 = 392;
const int A_4 = 440;
const int E4 = 330;
const int A_3 = 220;
const int D4 = 294;
const int Db4 = 277;
const int Eb4 = 311;
const int E6 = 1318;
const int C3 = 130;
const int D3 = 147;
const int G3 = 196;

int gameMode = 0;
int winningScore = 5;
const unsigned long blitzDuration = 120;
bool suddenDeath = false;

int score1 = 0;
int score2 = 0;
int winningPlayer = 0;
int gameState = 0;

unsigned long gameStartTime = 0;
unsigned long lastTimerUpdate = 0;

unsigned long lastP1ScoreTime = 0;
unsigned long lastP2ScoreTime = 0;
const unsigned long scoreCooldown = 1000; 

byte soccerBall[8] = {
 B00000,
 B01110,
 B10101,
 B11011,
 B10101,
 B01110,
 B00000,
 B00000
};

byte trophy[8] = {
 B11111,
 B11111,
 B01110,
 B00100,
 B00100,
 B01110,
 B11111,
 B00000
};

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.createChar(0, soccerBall);
  lcd.createChar(1, trophy);
  
  pinMode(p1Sensor1, INPUT_PULLUP);
  pinMode(p1Sensor2, INPUT_PULLUP);
  pinMode(p2Sensor1, INPUT_PULLUP);
  pinMode(p2Sensor2, INPUT_PULLUP);
  
  pinMode(p1Button, INPUT_PULLUP);
  pinMode(p2Button, INPUT_PULLUP);
  pinMode(resetButton, INPUT_PULLUP);
  
  pinMode(buzzer, OUTPUT);
  
  showStartScreen();
}

void loop() {
  //opening screen
  if (gameState == 0) {
    playOpening();

    if (digitalRead(p1Button) == LOW || digitalRead(p2Button) == LOW) {
      gameMode = (gameMode + 1) % 3;
      winningScore = (gameMode == 1) ? 10 : 5;
      updateModeDisplay();
      delay(250);
    }

    if (digitalRead(resetButton) == LOW) {
      delay(250);
      startGame();
    }
  }
  //gameplay
  else if (gameState == 1) { 
    if (gameMode != 2 && (score1 == winningScore - 1 || score2 == winningScore - 1)) {
      playMatchPointBGM();
    } else {
      playBGM();
    }

    if (millis() - lastTimerUpdate >= 1000) {
      lastTimerUpdate = millis();
      updateTimerDisplay();
    }

    if ((digitalRead(p1Sensor1) == LOW || digitalRead(p1Sensor2) == LOW) && 
        (millis() - lastP1ScoreTime > scoreCooldown)) {
      lastP1ScoreTime = millis();
      score1++;
      celebrateGoal(1);
      checkWinnerOrUpdate();
    }
    
    if ((digitalRead(p2Sensor1) == LOW || digitalRead(p2Sensor2) == LOW) && 
        (millis() - lastP2ScoreTime > scoreCooldown)) {
      lastP2ScoreTime = millis();
      score2++;
      celebrateGoal(2);
      checkWinnerOrUpdate();
    }
    
    //removing point if needed from player 1
    if (digitalRead(p1Button) == LOW) {
      if (score1 > 0) {
        score1--;
        showUndoSplash(1);
        updateScoreboard();
      }
      delay(300);
    }

    //removing pt if needed from player 2
    if (digitalRead(p2Button) == LOW) {
      if (score2 > 0) {
        score2--;
        showUndoSplash(2);
        updateScoreboard();
      }
      delay(300);
    }

    if (digitalRead(resetButton) == LOW) {
      delay(250);
      resetToStart();
    }
  }
  //someone wins
  else if (gameState == 2) { 
    playVictorySong();

    unsigned long sec = millis() / 1000;

    if (sec % 4 < 2) {
      lcd.setCursor(0, 0);
      lcd.write(byte(1));
      lcd.print(" PLAYER ");
      lcd.print(winningPlayer);
      lcd.print(" WINS ");
      lcd.write(byte(1));

      lcd.setCursor(0, 1);
      lcd.print("  FINAL: ");
      lcd.print(score1);
      lcd.print(" - ");
      lcd.print(score2);
      lcd.print("   ");
    } else {
      lcd.setCursor(0, 0);
      lcd.print(" Press Reset to ");
      lcd.setCursor(0, 1);
      lcd.print("  Play Again!   ");
    }

    if (digitalRead(resetButton) == LOW) {
      delay(250);
      resetToStart();
    }
  }
}

void runCountdown() {
  noTone(buzzer); 
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("GET READY!");
  tone(buzzer, 440, 200); 
  delay(2500);

  for (int count = 3; count >= 1; count--) {
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("STARTING IN:");
    lcd.setCursor(7, 1);
    lcd.print(count);
    
    tone(buzzer, 660, 150); 
    delay(1000);
  }

  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.write(byte(0));
  lcd.print(" KICKOFF! ");
  lcd.write(byte(0));
  
  tone(buzzer, 1047, 400); 
  delay(1000);
  noTone(buzzer); 
}

void showStartScreen() {
  noTone(buzzer); 
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.write(byte(0));
  lcd.print(" MINI FOOSBALL ");
  lcd.write(byte(0));
  updateModeDisplay();
}

void updateModeDisplay() {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  if (gameMode == 0) {
    winningScore = 5;
    lcd.print("< FIRST TO 5   >");
  } else if (gameMode == 1) {
    winningScore = 10;
    lcd.print("< FIRST TO 10  >");
  } else {
    lcd.print("< 2-MIN BLITZ  >");
  }
}

void startGame() {
  noTone(buzzer); 
  score1 = 0;
  score2 = 0;
  suddenDeath = false;
  
  runCountdown();
  
  gameStartTime = millis();
  lastTimerUpdate = millis();
  gameState = 1;
  updateScoreboard();
}

void celebrateGoal(int player) {
  noTone(buzzer); 

  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.write(byte(0));
  lcd.print(" G O A L ! ");
  lcd.write(byte(0));
  lcd.setCursor(4, 1);
  lcd.print("PLAYER ");
  lcd.print(player);

  int notes[] =     {C4,  E4,  G4,  C5,  0,   G4,  C5};
  int durations[] = {180, 180, 180, 320, 120, 160, 700};
  
  for (int i = 0; i < 7; i++) {
    if (notes[i] == 0) {
      noTone(buzzer);
      delay(durations[i]);
    } else {
      tone(buzzer, notes[i], durations[i]);
      delay(durations[i] + 45); 
    }
  }
  noTone(buzzer);

  for (int i = 0; i < 2; i++) {
    lcd.clear();
    delay(150);
    lcd.setCursor(2, 0);
    lcd.write(byte(0));
    lcd.print(" G O A L ! ");
    lcd.write(byte(0));
    lcd.setCursor(4, 1);
    lcd.print("PLAYER ");
    lcd.print(player);
    delay(350);
  }
  noTone(buzzer); 
}

void showUndoSplash(int player) {
  noTone(buzzer); 
  lcd.clear();
  lcd.setCursor(5, 0);
  lcd.print("FOUL!");
  lcd.setCursor(1, 1);
  lcd.print("P");
  lcd.print(player);
  lcd.print(" POINT LOST");
  delay(2000);
  noTone(buzzer);
}

void updateScoreboard() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("P1: ");
  lcd.print(score1);
  
  lcd.setCursor(10, 0);
  lcd.print("P2: ");
  lcd.print(score2);
  
  if (suddenDeath) {
    lcd.setCursor(1, 1);
    lcd.print("!SUDDEN DEATH!");
  } else if (gameMode != 2 && (score1 == winningScore - 1 || score2 == winningScore - 1)) {
    lcd.setCursor(2, 1);
    lcd.print("*MATCH POINT*");
  } else {
    updateTimerDisplay();
  }
}

void updateTimerDisplay() {
  unsigned long elapsedSeconds = (millis() - gameStartTime) / 1000;

  if (gameMode != 2) {
    if (score1 < winningScore - 1 && score2 < winningScore - 1) {
      int minutes = elapsedSeconds / 60;
      int seconds = elapsedSeconds % 60;
      
      lcd.setCursor(3, 1);
      lcd.print("TIME ");
      if (minutes < 10) lcd.print("0");
      lcd.print(minutes);
      lcd.print(":");
      if (seconds < 10) lcd.print("0");
      lcd.print(seconds);
    }
  } else if (!suddenDeath) {
    if (elapsedSeconds >= blitzDuration) {
      if (score1 > score2) {
        declareWinner(1);
      } else if (score2 > score1) {
        declareWinner(2);
      } else {
        suddenDeath = true;
        noTone(buzzer); 
        lcd.clear();
        lcd.setCursor(2, 0);
        lcd.print("TIME EXPIRED!");
        lcd.setCursor(1, 1);
        lcd.print("!SUDDEN DEATH!");
        delay(1500);
        updateScoreboard();
      }
    } else {
      unsigned long remaining = blitzDuration - elapsedSeconds;
      int minutes = remaining / 60;
      int seconds = remaining % 60;
      
      lcd.setCursor(3, 1);
      lcd.print("LEFT ");
      if (minutes < 10) lcd.print("0");
      lcd.print(minutes);
      lcd.print(":");
      if (seconds < 10) lcd.print("0");
      lcd.print(seconds);
    }
  }
}

void checkWinnerOrUpdate() {
  if (suddenDeath) {
    declareWinner((score1 > score2) ? 1 : 2);
  } else if (gameMode != 2 && (score1 >= winningScore || score2 >= winningScore)) {
    declareWinner((score1 >= winningScore) ? 1 : 2);
  } else {
    updateScoreboard();
  }
}

void declareWinner(int winner) {
  noTone(buzzer); 
  winningPlayer = winner;
  gameState = 2;
  lcd.clear();
}

void resetToStart() {
  noTone(buzzer); 
  score1 = 0;
  score2 = 0;
  suddenDeath = false;
  gameState = 0;
  showStartScreen();
}

long sumUntil(int arr[], int index, int length)
{
  long sum = 0;
  for(int i = 0; i <= index; i++)
  {
    sum += arr[i];
  }
  return sum;
}

void playTones(int buzz, int tones[], int durations[], int length)
{
  if(sizeof(tones)/sizeof(int) == sizeof(durations)/sizeof(int))
  {
    long sum = 0;
    for(int i = 0; i < length; i++)
    {
      sum += durations[i];
    }
    int musicI = 0;
    for(musicI = 0; millis()%sum >= sumUntil(durations, musicI, length); musicI++)
    {    }
    if(millis()%sum < sumUntil(durations, musicI, length))    
    {
      if(tones[musicI] != 0)
      {
        tone(buzz, tones[musicI]);
      }
      else
      {
        noTone(buzz);
      }
    }
    else
      noTone(buzz);
  }
}

void playOpening()
{
  int notes[] = {C4, 0, C4, 0, C4, 0, C4, 0, C4, EFlat4, C4, 0, C4, 0, C4, 0, C4, 0, C4, F4};
  int durs[] = {450, 60, 450, 60, 450, 60, 450, 60, 300, 500, 450, 60, 450, 60, 450, 60, 450, 60, 300, 500};

  playTones(buzzer, notes, durs, 20);
}

void playVictorySong()
{
  int notes[] = { F4, E4, F4, E4, C4, A_3, D4, A_3, C4, F4, G4, A_4, C5, A_4, D4, E4, D4};
  int durs[] =  {450, 300, 300, 400, 450, 300, 400, 450, 300, 600, 300, 300, 400, 400, 300, 300, 450};

  playTones(buzzer, notes, durs, 17);
}

void playBGM() 
{
  int notes[] = {
      G4, E4, C5, G4, 0,  E4, G4, A_4, G4, F4, D4, 0,
      G4, E4, C5, G4, 0,  C5, D5, Eb4, D5, C5, G4, 0
    };
    
  int durs[] = {
      200, 200, 200, 280, 80,  200, 200, 200, 200, 200, 280, 110,
      200, 200, 200, 280, 80,  200, 200, 200, 200, 200, 400, 200
    };

  playTones(buzzer, notes, durs, 24);
}

void playMatchPointBGM()
{
  int notes[] = {C3, 0, D3, 0, C3, 0, D3, 0};
  int durs[]  = {220, 280, 220, 280, 220, 120, 220, 120};

  playTones(buzzer, notes, durs, 8);
}