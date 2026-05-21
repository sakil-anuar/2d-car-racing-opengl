#include <windows.h>
#include <GL/glut.h>
#include <stdio.h>
#include <string.h>
#include <cmath>
//#include<cstdio>

int timerSeconds = 00 * 60 + 00;
int lives = 3;
bool shieldAvailable = false;
int shieldActive = 0;
int shieldStartDelay = 0;
int shieldStartTime = 0;
int shieldAppearTimer = 0;
float shieldX = 0;
float shieldY = 700;
float bombX, bombY;
bool bombActive = false;
float scoreBoxX, scoreBoxY;
bool scoreBoxActive = false;
float heartX, heartY;
bool heartActive = false;
int heartTimer = 0;
float roadOffset = 0.0f;
float roadSpeed = 2.5f;
int gameStarted = 0;
int level = 0;
int score = 0;
int highScore = 0;//for higest score

int wallHitCooldown = 0;
int shieldSpawnSeconds = 0;

void loadHighScore() {
    FILE *file = fopen("D:\\Computer Graphics", "r");
    if (file != NULL) {
        fscanf(file, "%d", &highScore);
        fclose(file);
    }
}


void saveHighScore() {
    FILE *file = fopen("D:\\Computer Graphics", "w");
    if (file != NULL) {
        fprintf(file, "%d", highScore);
        fclose(file);
    }
}


struct EnemyCar {
    float x, y;
    bool active;
    bool scored;
};

const int MAX_ENEMIES = 3;
EnemyCar enemies[MAX_ENEMIES];
float enemySpeed = 1.0f;

float lanes[3] = {
    75 + (400.0f / 6.0f),
    75 + (400.0f / 2.0f),
    75 + (5 * 400.0f / 6.0f)
};


float carPosX = 250.0f;
float carPosY = 100.0f;
void drawCar();
void renderBitmapString(float x, float y, void* font, const char* string);
void drawHeart(float tx, float ty);
void drawHUD();
void drawRoad();
void update(int value);
bool soundOn = true;
void display();
void init();
void drawStartScreen();
void handleStartButton(int button, int state, int x, int y);
int activeEnemyCount();
void spawnEnemy();
void drawEnemyCar(float x, float y);
bool checkCollision(float x1, float y1, float x2, float y2);

bool checkCollision(float x1, float y1, float w1, float h1,
                    float x2, float y2, float w2, float h2);


void renderBitmapString(float x, float y, void* font, const char* string) {
    glRasterPos2f(x, y);
    for (int i = 0; i < strlen(string); i++) {
        glutBitmapCharacter(font, string[i]);
    }
}


void sound()
{
    if (soundOn) {
        PlaySound("a.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
    } else {
        PlaySound(NULL, 0, 0);
    }
}


void drawHeart(float tx, float ty) {
    glPushMatrix();
    glTranslatef(tx, ty, 0);
    glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glVertex2i(5, 25);
    glVertex2i(10, 30);
    glVertex2i(15, 25);
    glVertex2i(20, 30);
    glVertex2i(25, 25);
    glVertex2i(15, 10);
    glEnd();

    glPopMatrix();
}


void drawHUD() {


    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(495, 660);
    glVertex2i(550, 660);
    glVertex2i(550, 690);
    glVertex2i(495, 690);
    glEnd();

    char buffer[10];
    sprintf(buffer, "%02d:%02d", timerSeconds / 60, timerSeconds % 60);
    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(500, 670, GLUT_BITMAP_HELVETICA_18, buffer);

    for (int i = 0; i < lives; i++) {
        float hy = 620 - i * 40;
        glPushMatrix();
        glTranslatef(500, hy, 0);
        drawHeart(0, 0);
        glPopMatrix();
    }

    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);
    glColor3f(1, 1, 1);
    renderBitmapString(90, 670, GLUT_BITMAP_HELVETICA_18, scoreText);

    char highScoreText[30];
    sprintf(highScoreText, "High Score: %d", highScore);
    glColor3f(1, 0.5, 0);
    renderBitmapString(90, 640, GLUT_BITMAP_HELVETICA_18, highScoreText);


}



void drawRoad() {
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2i(75, 0);
    glVertex2i(475, 0);
    glVertex2i(475, 700);
    glVertex2i(75, 700);
    glEnd();


    glColor3f(1, 1, 1);
    for (int y = 0; y < 700; y += 30) {
        glPushMatrix();
        glTranslatef(0.0f, roadOffset, 0.0f);

        glBegin(GL_LINES);
        glVertex2i(75 + 1 * (400.0f / 3.0f), y);
        glVertex2i(75 + 1 * (400.0f / 3.0f), y + 20);
        glEnd();

        glBegin(GL_LINES);
        glVertex2i(75 + 2 * (400.0f / 3.0f), y);
        glVertex2i(75 + 2 * (400.0f / 3.0f), y + 20);
        glEnd();

        glPopMatrix();
    }


    glColor3f(0.6f, 0.6f, 0.6f);
    for (int y = 0; y < 700; y += 30) {
        glPushMatrix();

        glTranslatef(0.0f, roadOffset, 0.0f);

        glBegin(GL_QUADS);
        glVertex2i(55, y);
        glVertex2i(65, y);
        glVertex2i(65, y + 15);
        glVertex2i(55, y + 15);
        glEnd();

        glBegin(GL_QUADS);
        glVertex2i(485, y);
        glVertex2i(495, y);
        glVertex2i(495, y + 15);
        glVertex2i(485, y + 15);
        glEnd();

        glPopMatrix();
    }
}

void drawCar() {
    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2i(carPosX, carPosY);
    glVertex2i(carPosX + 50, carPosY);
    glVertex2i(carPosX + 50, carPosY + 80);
    glVertex2i(carPosX + 40, carPosY + 90);
    glVertex2i(carPosX + 10, carPosY + 90);
    glVertex2i(carPosX, carPosY + 80);
    glEnd();

    glColor3f(0.1f, 0.1f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2i(carPosX + 10, carPosY + 60);
    glVertex2i(carPosX + 40, carPosY + 60);
    glVertex2i(carPosX + 40, carPosY + 75);
    glVertex2i(carPosX + 10, carPosY + 75);
    glEnd();

    glColor3f(0.2f, 0.2f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2i(carPosX + 10, carPosY + 30);
    glVertex2i(carPosX + 40, carPosY + 30);
    glVertex2i(carPosX + 40, carPosY + 45);
    glVertex2i(carPosX + 10, carPosY + 45);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2i(carPosX + 10, carPosY + 87);
    glVertex2i(carPosX + 15, carPosY + 87);
    glVertex2i(carPosX + 15, carPosY + 90);
    glVertex2i(carPosX + 10, carPosY + 90);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2i(carPosX + 35, carPosY + 87);
    glVertex2i(carPosX + 40, carPosY + 87);
    glVertex2i(carPosX + 40, carPosY + 90);
    glVertex2i(carPosX + 35, carPosY + 90);
    glEnd();

    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2i(carPosX, carPosY);
    glVertex2i(carPosX + 5, carPosY);
    glVertex2i(carPosX + 5, carPosY + 3);
    glVertex2i(carPosX, carPosY + 3);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2i(carPosX + 45, carPosY);
    glVertex2i(carPosX + 50, carPosY);
    glVertex2i(carPosX + 50, carPosY + 3);
    glVertex2i(carPosX + 45, carPosY + 3);
    glEnd();
}



void drawBomb(float x, float y) {
    glColor3f(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 20, y);
    glVertex2f(x + 20, y + 20);
    glVertex2f(x, y + 20);
    glEnd();
}

void drawScoreBox(float x, float y) {
    glColor3f(0, 1, 0);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + 25, y);
    glVertex2f(x + 25, y + 25);
    glVertex2f(x, y + 25);
    glEnd();
}


void drawLifeHeart(float x, float y) {
    glColor3f(1, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(x + 10, y + 20);
    glVertex2f(x + 20, y + 30);
    glVertex2f(x + 30, y + 20);
    glVertex2f(x + 20, y);
    glEnd();
}



void keyboard(unsigned char key, int x, int y) {
    float minX = 80.0f;
    float maxX = 420.0f ;
    float minY = 0.0f;
    float maxY = 700.0f - 80;

    if (key == 'w' || key == 'W') {
        if (carPosY < maxY) {
            carPosY += 10.0f;
        }
    }
    if (key == 's' || key == 'S') {
        if (carPosY > minY) {
            carPosY -= 10.0f;
        }
    }
    if (key == 'a' || key == 'A') {
        carPosX -= 25.0f;

    }
    if (key == 'd' || key == 'D') {
        carPosX += 25.0f;
    }

    glutPostRedisplay();
}

enum GameState {
    COVER_PAGE,
    START_PAGE,
    GAME_PLAY,
    GUIDE_PAGE,
    HIGH_SCORE_PAGE
};


GameState currentState = COVER_PAGE;


void drawHighScorePage() {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1, 1, 1);
    renderBitmapString(200, 600, GLUT_BITMAP_TIMES_ROMAN_24, "Highest Score");

    char hs[40];
    sprintf(hs, "High Score: %d", highScore);
    renderBitmapString(200, 500, GLUT_BITMAP_HELVETICA_18, hs);

    // Back Button
    glColor3f(1, 0, 0);
    glBegin(GL_QUADS);
    glVertex2i(180, 80);
    glVertex2i(330, 80);
    glVertex2i(330, 120);
    glVertex2i(180, 120);
    glEnd();

    glColor3f(0, 0, 0);
    renderBitmapString(230, 95, GLUT_BITMAP_HELVETICA_18, "Back");
}


void drawCoverPage() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(230, 650, GLUT_BITMAP_TIMES_ROMAN_24, "AIUB");
    renderBitmapString(50, 610, GLUT_BITMAP_HELVETICA_18, "Course: Computer Graphics");
    renderBitmapString(350, 610, GLUT_BITMAP_HELVETICA_18, "Section: A");
    renderBitmapString(150, 560, GLUT_BITMAP_TIMES_ROMAN_24, "Title- 2D Racing Game.");
    renderBitmapString(50, 520, GLUT_BITMAP_HELVETICA_18, "Submitted by-");


     glColor3f(0.0f, 0.0f, 0.0f);
     glBegin(GL_LINES);


    glVertex2i(10, 500);
    glVertex2i(10, 280);

    glVertex2i(540, 500);
    glVertex2i(540, 280);

    glVertex2i(10, 500);
    glVertex2i(540, 500);

    glVertex2i(10, 280);
    glVertex2i(540, 280);

    glVertex2i(180, 500);
    glVertex2i(180, 280);

    glVertex2i(300, 500);
    glVertex2i(300, 280);

    glVertex2i(400, 500);
    glVertex2i(400, 280);

    glVertex2i(10, 460);
    glVertex2i(540, 460);

    glVertex2i(10, 410);
    glVertex2i(540, 410);

    glVertex2i(10, 360);
    glVertex2i(540, 360);

    glVertex2i(10, 320);
    glVertex2i(540, 320);

    glEnd();

    renderBitmapString(30,475, GLUT_BITMAP_HELVETICA_18, "Name");
    renderBitmapString(30,425, GLUT_BITMAP_HELVETICA_18, "Ahnaf Abid Riad");
    renderBitmapString(15,375, GLUT_BITMAP_HELVETICA_18, "Eeron Quabili Faisal");
    renderBitmapString(30,335, GLUT_BITMAP_HELVETICA_18, "Md Sakil Anuar");
    renderBitmapString(20,295, GLUT_BITMAP_HELVETICA_18, "Md. Adnan Shakib");

    renderBitmapString(230,475, GLUT_BITMAP_HELVETICA_18, "ID");
    renderBitmapString(190,425, GLUT_BITMAP_HELVETICA_18, "23-54594-3");
    renderBitmapString(190,375, GLUT_BITMAP_HELVETICA_18, "23-54456-3");
    renderBitmapString(190,335, GLUT_BITMAP_HELVETICA_18, "23-52989-3");
    renderBitmapString(190,295, GLUT_BITMAP_HELVETICA_18, "22-46164-1");

    renderBitmapString(320,475, GLUT_BITMAP_HELVETICA_18, "Serial");
    renderBitmapString(340,425, GLUT_BITMAP_HELVETICA_18, "41");
    renderBitmapString(340,375, GLUT_BITMAP_HELVETICA_18, "40");
    renderBitmapString(340,335, GLUT_BITMAP_HELVETICA_18, "37");
    renderBitmapString(340,295, GLUT_BITMAP_HELVETICA_18, "03");

    renderBitmapString(410,475, GLUT_BITMAP_HELVETICA_18, "Contribution");
    renderBitmapString(420,435, GLUT_BITMAP_HELVETICA_12, "Cover,Start page");
    renderBitmapString(420,420, GLUT_BITMAP_HELVETICA_12, "Initial state");
    renderBitmapString(420,375, GLUT_BITMAP_HELVETICA_12, "Level 1");
    renderBitmapString(420,335, GLUT_BITMAP_HELVETICA_12, "Level 2");
    renderBitmapString(420,295, GLUT_BITMAP_HELVETICA_12, "Level 3");


    renderBitmapString(50, 240, GLUT_BITMAP_HELVETICA_18, "Submitted to,");
    renderBitmapString(50, 200, GLUT_BITMAP_HELVETICA_18, "Mahfujur Rahman");
    renderBitmapString(50, 175, GLUT_BITMAP_HELVETICA_18, "Assistant Professor");
    renderBitmapString(50, 155, GLUT_BITMAP_HELVETICA_18, "Department of Computer Science");
    renderBitmapString(50, 135, GLUT_BITMAP_HELVETICA_18, "Faculty of Science and Technology");
    renderBitmapString(50, 115, GLUT_BITMAP_HELVETICA_18, "American International University-Bangladesh (AIUB)");


    renderBitmapString(50, 75, GLUT_BITMAP_HELVETICA_18, "Submission Date: 20/01/26");
    glColor3f(0.2f, 0.6f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2i(380, 40);
    glVertex2i(480, 40);
    glVertex2i(480, 90);
    glVertex2i(380, 90);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(400, 58, GLUT_BITMAP_HELVETICA_18, "PageL");
}





void drawStartScreen() {

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(180, 600, GLUT_BITMAP_TIMES_ROMAN_24, "2D Racing Game");

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(180, 160);
    glVertex2i(330, 160);
    glVertex2i(330, 200);
    glVertex2i(180, 200);
    glEnd();

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(180, 480);
    glVertex2i(330, 480);
    glVertex2i(330, 520);
    glVertex2i(180, 520);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(220, 495, GLUT_BITMAP_HELVETICA_18, "Guide");

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(180, 420);
    glVertex2i(330, 420);
    glVertex2i(330, 380);
    glVertex2i(180, 380);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(220, 395, GLUT_BITMAP_HELVETICA_18, "Sound ");


    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(180, 320);
    glVertex2i(330, 320);
    glVertex2i(330, 280);
    glVertex2i(180, 280);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(210, 295, GLUT_BITMAP_HELVETICA_18, "H. Score ");
    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(180, 220, GLUT_BITMAP_HELVETICA_18, "Click Start to Begin");
    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(230, 175, GLUT_BITMAP_HELVETICA_18, "Start");
}

void drawGuidePage() {
    glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(220, 650, GLUT_BITMAP_TIMES_ROMAN_24, "Game Guide");

    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(50, 600, GLUT_BITMAP_HELVETICA_18, "1. Use 'W' to move up.");
    renderBitmapString(50, 570, GLUT_BITMAP_HELVETICA_18, "2. Use 'S' to move down.");
    renderBitmapString(50, 540, GLUT_BITMAP_HELVETICA_18, "3. Use 'A' to move left.");
    renderBitmapString(50, 510, GLUT_BITMAP_HELVETICA_18, "4. Use 'D' to move right.");
    renderBitmapString(50, 480, GLUT_BITMAP_HELVETICA_18, "5. Passing a car adds 5 points.");
    renderBitmapString(50, 450, GLUT_BITMAP_HELVETICA_18, "6. Consume green quad for 10 point.");
    renderBitmapString(50, 420, GLUT_BITMAP_HELVETICA_18, "7. Consume Red diamond to gain heart.");
    renderBitmapString(50, 390, GLUT_BITMAP_HELVETICA_18, "8. Consume blue shields to gain invincibility for 5 sec.");
    renderBitmapString(50, 360, GLUT_BITMAP_HELVETICA_18, "9. Avoid road side collision,they destroy one live.");
    renderBitmapString(50, 330, GLUT_BITMAP_HELVETICA_18, "10. Avoid black Quads(BOMB),they destroy one live.");
    renderBitmapString(50, 300, GLUT_BITMAP_HELVETICA_18, "11. Please note that-0-0.30 min level-1;0.30-1 min level-2");
    renderBitmapString(60, 270, GLUT_BITMAP_HELVETICA_18, "After that level 3 goes on- ");


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(180, 40);
    glVertex2i(330, 40);
    glVertex2i(330, 80);
    glVertex2i(180, 80);
    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    renderBitmapString(230, 58, GLUT_BITMAP_HELVETICA_18, "Back");
}


void update(int value) {
    if (currentState == GAME_PLAY) {
        if (timerSeconds >= 30) {


            if (bombActive) bombY -= 5;
            if (scoreBoxActive) scoreBoxY -= 4;
            if (heartActive) heartY -= 3;



if (shieldAvailable) {
    shieldY -= 3;
    if (shieldY < 0)
        shieldAvailable = false;
}


if (shieldAvailable) {
    if (fabs(carPosX - shieldX) < 30 && fabs(carPosY - shieldY) < 30) {
        shieldAvailable = false;
        shieldActive = true;
        shieldStartTime = timerSeconds;
    }
}


if (shieldActive) {
    if (timerSeconds - shieldStartTime >= 5) {
        shieldActive = 0;
    }
}
            if (bombActive && bombY < 0) bombActive = false;
            if (scoreBoxActive && scoreBoxY < 0) scoreBoxActive = false;
            if (heartActive && heartY < 0) heartActive = false;


            if (bombActive && checkCollision(carPosX, carPosY, 50, 90, bombX, bombY, 20, 20)) {
                bombActive = false;
               if (!shieldActive && lives > 0) lives--;

                else {
                    printf("GAME OVER\n");
                    exit(0);
                }
            }


            if (scoreBoxActive && checkCollision(carPosX, carPosY, 50, 90, scoreBoxX, scoreBoxY, 25, 25)) {
                score += 10;
                scoreBoxActive = false;
            }


            if (heartActive && checkCollision(carPosX, carPosY, 50, 90, heartX, heartY, 20, 20)) {
                lives++;
                heartActive = false;
            }

              if (shieldAvailable &&
          checkCollision(carPosX, carPosY, 50, 90, shieldX, shieldY, 25, 25)) {

         shieldAvailable = false;
           shieldActive = 1;
              shieldStartTime = timerSeconds;
}

        }
        roadOffset -= roadSpeed;

        if (roadOffset <= -30.0f) {
            roadOffset = 0.0f;
        }


        if (wallHitCooldown > 0)
            wallHitCooldown--;


        if (wallHitCooldown == 0 &&
            (carPosX <= 75 || carPosX + 50 >= 475)) {

           if (!shieldActive)
    lives--;

            carPosX = 250.0f;
            wallHitCooldown = 30;
        }



        if (level >= 1) {


            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i].active) {
                    enemies[i].y -= enemySpeed;

                    if (enemies[i].y < -100)
                        enemies[i].active = false;
                }
            }

            bool canSpawn = true;
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i].active && enemies[i].y > 700 * 2 / 3) {
                    canSpawn = false;
                }
            }
            if (canSpawn)
                spawnEnemy();
        }

        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].active &&
                !enemies[i].scored &&
                carPosY > enemies[i].y + 90) {

                score += 5;
                enemies[i].scored = true;
            }
        }

        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].active &&
                checkCollision(carPosX, carPosY, enemies[i].x, enemies[i].y)) {

                if (!shieldActive)
    lives--;

                enemies[i].active = false;
            }
        }


        if (lives <= 0) {


            // 🔥 HIGH SCORE UPDATE
            if (score > highScore) {
            highScore = score;
             saveHighScore();

            }


            currentState = START_PAGE;
            gameStarted = 0;
            lives = 3;
            score = 0;
            timerSeconds = 0;
            level = 0;

            for (int i = 0; i < MAX_ENEMIES; i++)
                enemies[i].active = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1000 / 120, update, 0);
}


void updateTimer(int value) {

    if (gameStarted) {
        timerSeconds++;


if (timerSeconds >= 60) {

    if ((timerSeconds - 60) % 15 == 0) {
        if (!shieldAvailable && !shieldActive) {
            shieldX = 80 + rand() % 340;
            shieldY = 700;
            shieldAvailable = true;
        }
    }
}


        if (timerSeconds >= 30) {


            if (!bombActive) {
                bombX = 80 + rand() % 340;
                bombY = 700;
                bombActive = true;
            }

            if (!scoreBoxActive) {
                scoreBoxX = 80 + rand() % 340;
                scoreBoxY = 700;
                scoreBoxActive = true;
            }

            heartTimer++;
            if (heartTimer >= 3 && !heartActive) {
                heartX = 80 + rand() % 340;
                heartY = 700;
                heartActive = true;
                heartTimer = 0;
            }
        }

        if (timerSeconds == 10)
            level+=1;
    }

    glutPostRedisplay();
    glutTimerFunc(1000, updateTimer, 0);
}


void handleMouseClick(int button, int state, int x, int y) {
    y = 700 - y;

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {

        if (currentState == COVER_PAGE) {
            if (x >= 380 && x <= 480 && y >= 40 && y <= 90) {
                currentState = START_PAGE;
                glutPostRedisplay();
                return;
            }
        }


        if (currentState == START_PAGE) {


          if (x >= 180 && x <= 330 && y >= 280 && y <= 320) {
    currentState = HIGH_SCORE_PAGE;
    glutPostRedisplay();
    return;
}

            if (x >= 180 && x <= 330 && y >= 160 && y <= 200) {
                currentState = GAME_PLAY;
                gameStarted = 1;
                glutPostRedisplay();
                return;
            }

            if (x >= 180 && x <= 330 && y >= 480 && y <= 520) {
                currentState = GUIDE_PAGE;
                glutPostRedisplay();
                return;
            }
             if (x >= 180 && x <= 330 && y >= 380 && y <= 420) {

                soundOn = !soundOn;
                sound();
                glutPostRedisplay();
                return;
            }




        }


        if (currentState == GUIDE_PAGE) {
            if (x >= 180 && x <= 330 && y >= 40 && y <= 80) {
                currentState = START_PAGE;
                glutPostRedisplay();
                return;
            }
        }

        if (currentState == HIGH_SCORE_PAGE) {
           if (x >= 180 && x <= 330 && y >= 80 && y <= 120) {
               currentState = START_PAGE;
               glutPostRedisplay();
              return;
    }
   }
  }
}

int activeEnemyCount() {
    int count = 0;
    for (int i = 0; i < MAX_ENEMIES; i++)
        if (enemies[i].active) count++;
    return count;
}

void spawnEnemy() {
    if (activeEnemyCount() >= MAX_ENEMIES) return;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            int lane = rand() % 3;
            enemies[i].x = lanes[lane] - 25;
            enemies[i].y = 700;
            enemies[i].active = true;
            enemies[i].scored = false;
            break;
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (currentState == COVER_PAGE) {
        drawCoverPage();
    }
    else if (currentState == START_PAGE) {
        drawStartScreen();
    }
    else if (currentState == GAME_PLAY) {
        drawRoad();
        drawCar();

if (shieldAvailable) {
    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(shieldX, shieldY + 20);
    glVertex2f(shieldX + 20, shieldY);
    glVertex2f(shieldX, shieldY - 20);
    glVertex2f(shieldX - 20, shieldY);
    glEnd();
}

if (shieldActive) {
    glColor3f(0.0f, 1.0f, 1.0f);

    glBegin(GL_LINE_LOOP);
    glVertex2f(carPosX - 10, carPosY - 10);
    glVertex2f(carPosX + 60, carPosY - 10);
    glVertex2f(carPosX + 60, carPosY + 100);
    glVertex2f(carPosX - 10, carPosY + 100);
    glEnd();
}




        drawHUD();

        if (timerSeconds >= 30) {
            if (bombActive) drawBomb(bombX, bombY);
            if (scoreBoxActive) drawScoreBox(scoreBoxX, scoreBoxY);
            if (heartActive) drawLifeHeart(heartX, heartY);
        }

        if (level > 0) {
            for (int i = 0; i < MAX_ENEMIES; i++)
                if (enemies[i].active)
                    drawEnemyCar(enemies[i].x, enemies[i].y);
        }
    }
    else if (currentState == GUIDE_PAGE) {
        drawGuidePage();
    }

    else if (currentState == HIGH_SCORE_PAGE) {
    drawHighScorePage();
    }


    glFlush();
}


void drawEnemyCar(float x, float y) {

    glColor3f(1.0f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2i(x, y);
    glVertex2i(x + 50, y);
    glVertex2i(x + 50, y + 80);
    glVertex2i(x + 40, y + 90);
    glVertex2i(x + 10, y + 90);
    glVertex2i(x, y + 80);
    glEnd();


    glColor3f(0.1f, 0.1f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2i(x + 10, y + 60);
    glVertex2i(x + 40, y + 60);
    glVertex2i(x + 40, y + 75);
    glVertex2i(x + 10, y + 75);
    glEnd();


    glColor3f(0.2f, 0.2f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2i(x + 10, y + 30);
    glVertex2i(x + 40, y + 30);
    glVertex2i(x + 40, y + 45);
    glVertex2i(x + 10, y + 45);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2i(x + 10, y + 87);
    glVertex2i(x + 15, y + 87);
    glVertex2i(x + 15, y + 90);
    glVertex2i(x + 10, y + 90);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2i(x + 35, y + 87);
    glVertex2i(x + 40, y + 87);
    glVertex2i(x + 40, y + 90);
    glVertex2i(x + 35, y + 90);
    glEnd();

    glColor3f(0.8f, 0.8f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2i(x, y);
    glVertex2i(x + 5, y);
    glVertex2i(x + 5, y + 3);
    glVertex2i(x, y + 3);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2i(x + 45, y);
    glVertex2i(x + 50, y);
    glVertex2i(x + 50, y + 3);
    glVertex2i(x + 45, y + 3);
    glEnd();
}

bool checkCollision(float x1, float y1, float x2, float y2) {
    return !(x1 + 50 < x2 ||
             x1 > x2 + 50 ||
             y1 + 90 < y2 ||
             y1 > y2 + 90);
}

bool checkCollision(float x1, float y1, float w1, float h1,
                    float x2, float y2, float w2, float h2) {
    return !(x1 + w1 < x2 ||
             x1 > x2 + w2 ||
             y1 + h1 < y2 ||
             y1 > y2 + h2);
}

void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 550.0, 0.0, 700.0);
    glutTimerFunc(1000 / 60, update, 0);
    glutTimerFunc(1000 , updateTimer, 0);
    glutKeyboardFunc(keyboard);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(550, 700);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("2D Racing Game");
    loadHighScore();
    init();
    glutDisplayFunc(display);
    glutMouseFunc(handleMouseClick);
    sound();
    glutMainLoop();
    return 0;
}
