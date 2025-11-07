#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h> //for usleep()

//Rotation angles for the cubes
float A, B, C;

//Screen and cube parameters
float cubeSize = 20;
int screenWidth = 160, screenHeight = 44;

//Buffers for ASCII rendering
float depthBuffer[160 * 44];
char screenBuffer[160 * 44];

//Rendering constants
int backgroundChar = ' ';
int cameraDistance = 100;
float xOffset;
float projectionScale = 40;

//Speed and detail settings
float stepSize = 0.6;

//Temporary variables
float x, y, z;
float invZ;
int xp, yp;
int bufferIndex;

//Rotation formulas
float calculateX(int i, int j, int k) {
  return j * sin(A) * sin(B) * cos(C) - k * cos(A) * sin(B) * cos(C) +
         j * cos(A) * sin(C) + k * sin(A) * sin(C) + i * cos(B) * cos(C);
}

float calculateY(int i, int j, int k) {
  return j * cos(A) * cos(C) + k * sin(A) * cos(C) -
         j * sin(A) * sin(B) * sin(C) + k * cos(A) * sin(B) * sin(C) -
         i * cos(B) * sin(C);
}

float calculateZ(int i, int j, int k) {
  return k * cos(A) * cos(B) - j * sin(A) * cos(B) + i * sin(B);
}

//Draws one face of the cube
void calculateForSurface(float cubeX, float cubeY, float cubeZ, int ch) {
  x = calculateX(cubeX, cubeY, cubeZ);
  y = calculateY(cubeX, cubeY, cubeZ);
  z = calculateZ(cubeX, cubeY, cubeZ) + cameraDistance;

  invZ = 1 / z; //using the inverse of depth (1/z) to simulate perspective —
                //points farther from the camera have smaller invZ values,
                //so when we multiply by it later, distant parts of the cube look smaller,
                //giving that 3D depth illusion in the ASCII projection

  xp = (int)(screenWidth / 2 + xOffset + projectionScale * invZ * x * 2);
  yp = (int)(screenHeight / 2 + projectionScale * invZ * y);

  bufferIndex = xp + yp * screenWidth;
  if (bufferIndex >= 0 && bufferIndex < screenWidth * screenHeight) {
    if (invZ > depthBuffer[bufferIndex]) {
      depthBuffer[bufferIndex] = invZ;
      screenBuffer[bufferIndex] = ch;
    }
  }
}

int main() {
  //Hide the cursor for a cleaner look
  printf("\x1b[?25l");

  while (1) {
    //Clear the screen before drawing the next frame
    printf("\x1b[H\x1b[2J");

    //Reset the frame buffers
    memset(screenBuffer, backgroundChar, screenWidth * screenHeight);
    memset(depthBuffer, 0, screenWidth * screenHeight * sizeof(float));

    //---First cube---
    cubeSize = 20;
    xOffset = -2 * cubeSize;
    for (float cubeX = -cubeSize; cubeX < cubeSize; cubeX += stepSize) {
      for (float cubeY = -cubeSize; cubeY < cubeSize; cubeY += stepSize) {
        calculateForSurface(cubeX, cubeY, -cubeSize, '@');
        calculateForSurface(cubeSize, cubeY, cubeX, '$');
        calculateForSurface(-cubeSize, cubeY, -cubeX, '~');
        calculateForSurface(-cubeX, cubeY, cubeSize, '#');
        calculateForSurface(cubeX, -cubeSize, -cubeY, ';');
        calculateForSurface(cubeX, cubeSize, cubeY, '+');
      }
    }

    //---Second cube---
    cubeSize = 10;
    xOffset = 1 * cubeSize;
    for (float cubeX = -cubeSize; cubeX < cubeSize; cubeX += stepSize) {
      for (float cubeY = -cubeSize; cubeY < cubeSize; cubeY += stepSize) {
        calculateForSurface(cubeX, cubeY, -cubeSize, '@');
        calculateForSurface(cubeSize, cubeY, cubeX, '$');
        calculateForSurface(-cubeSize, cubeY, -cubeX, '~');
        calculateForSurface(-cubeX, cubeY, cubeSize, '#');
        calculateForSurface(cubeX, -cubeSize, -cubeY, ';');
        calculateForSurface(cubeX, cubeSize, cubeY, '+');
      }
    }

    //Draw the frame to the terminal
    printf("\x1b[H"); //move cursor to top-left
    for (int k = 0; k < screenWidth * screenHeight; k++) {
      putchar(k % screenWidth ? screenBuffer[k] : '\n');
    }

    //Rotate a bit for the next frame
    A += 0.05;
    B += 0.05;
    C += 0.01;

    usleep(16000); //roughly 60 frames per second
  }

  //Show the cursor again if we ever exit
  printf("\x1b[?25h");
  return 0;
}

