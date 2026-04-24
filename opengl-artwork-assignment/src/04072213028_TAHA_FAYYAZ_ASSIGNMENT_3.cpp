#include <cstdlib>
#include <iostream>
#include <cmath>
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <stack>
using namespace std;
//////// INTERNAL VARIABLES TO SUPPORT THE SKELETON ////////////////
//////// YOU NEED NOT CHANGE THEM //////////////////////////////////
#define imsize 400
static int curState = 1; // keeps track of whether you want to draw
// a circle or a line: 1 -> line; 2 -> circle
static int p0x = 0;
static int p0y = 0;
static int p1x = 0;
static int p1y = 0;
static GLubyte imageToDisplay[imsize][imsize][3];
/////////////////////////////////////////////////////////////////////

////// YOUR VARIABLE OF INTEREST ///////////////////////////////////
static GLubyte image[imsize][imsize][3];
////////////////////////////////////////////////////////////////////


void DrawPoint(int x, int y,
	unsigned char r, unsigned char g, unsigned char b)
{
	// no range checking in this function... it is the
	// responsibility of the caller
	image[x][y][0] = r;
	image[x][y][1] = g;
	image[x][y][2] = b;
}

void DrawLine(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b)
{
	int dx = x1 - x0;
	int dy = y1 - y0;

	int absolute_dx = abs(dx);
	int absolute_dy = abs(dy);

	int check_x = (dx >= 0) ? 1 : -1;
	int check_y = (dy >= 0) ? 1 : -1;

	if (absolute_dx > absolute_dy)
	{ //for m to be less than 1
		int d = 2 * absolute_dy - absolute_dx;
		for (int i = 0; i <= absolute_dx; i++)
		{
			DrawPoint(x0, y0, r, g, b);
			if (d > 0)
			{
				y0 += check_y;
				d -= 2 * absolute_dx;
			}
			d += 2 * absolute_dy;
			x0 += check_x;
		}
	}
	else if (absolute_dy > absolute_dx)
	{//for m to be greater than 1
		int d = 2 * absolute_dx - absolute_dy;
		for (int i = 0; i <= absolute_dy; i++)
		{
			DrawPoint(x0, y0, r, g, b);
			if (d > 0)
			{
				x0 += check_x;
				d -= 2 * absolute_dy;
			}
			d += 2 * absolute_dx;
			y0 += check_y;
		}
	}
	else if (absolute_dy == 0)
	{ //for horizontal line
		while (x0 != x1)
		{
			DrawPoint(x0, y0, r, g, b);
			x0 += check_x;
		}
		DrawPoint(x0, y0, r, g, b);
	}
	else if(absolute_dx == 0) 
	{ //for vertical line
		while (y0 != y1)
		{
			DrawPoint(x0, y0, r, g, b);
			y0 += check_y;
		}
		DrawPoint(x0, y0, r, g, b);
	}
	glutPostRedisplay();
}

void DrawCircle(int xc, int yc, int R,
	unsigned char r, unsigned char g, unsigned char b)
{
	int x = 0;
	int y = R;
	int d = 1 - R;
	int dE = 3;//east pixel
	int dSE = -2 * R + 5;//south east pixel
	while (y > x)
	{
		//drawing all 8 octants of the circle points
		DrawPoint(xc + x, yc + y, r, g, b);
		DrawPoint(xc - x, yc + y, r, g, b);
		DrawPoint(xc + x, yc - y, r, g, b);
		DrawPoint(xc - x, yc - y, r, g, b);
		DrawPoint(xc + y, yc + x, r, g, b);
		DrawPoint(xc - y, yc + x, r, g, b);
		DrawPoint(xc + y, yc - x, r, g, b);
		DrawPoint(xc - y, yc - x, r, g, b);

		if (d < 0)
		{
			d += dE;
			dE += 2;
			dSE += 2;
		}
		else 
		{
			d += dSE;
			dE += 2;
			dSE += 4;
			y--;
		}
		x++;
	}
	glutPostRedisplay();
}

void floodFill(int x, int y,
	unsigned char r, unsigned char g, unsigned char b)
{
	//for checking the boundary 
	if (x < 0 || x >= imsize || y < 0 || y >= imsize)
		return;
	//for checking the new and old color 
	unsigned char oldR = image[x][y][0];
	unsigned char oldG = image[x][y][1];
	unsigned char oldB = image[x][y][2];
	if (oldR == r && oldG == g && oldB == b)
		return;//no need for coloring if old color is same

	//as by doing recursively it is crashing the program, so i have used my own stack technique

	stack<pair<int, int>> points;
	points.push({ x, y });

	while (!points.empty()) {
		pair<int, int> p = points.top();
		points.pop();
		int px = p.first;
		int py = p.second;

		//for checking the boundary
		if (px < 0 || px >= imsize || py < 0 || py >= imsize)
			continue;

		if (image[px][py][0] == oldR && image[px][py][1] == oldG && image[px][py][2] == oldB) 
		{
			DrawPoint(px, py, r, g, b);

			//4-connected neighbors
			points.push({ px + 1, py }); 
			points.push({ px - 1, py });
			points.push({ px, py + 1 });
			points.push({ px, py - 1 });
		}
	}
	glutPostRedisplay();
}

void DrawFatCircle(int xc, int yc, int innerR, int outerR, unsigned char r,
	unsigned char g, unsigned char b) 
{
	//drawing the outer circle
	DrawCircle(xc, yc, outerR, r, g, b);

	//filling the area between inner and outer circle
	for (int y = yc - outerR; y <= yc + outerR; y++)
	{
		for (int x = xc - outerR; x <= xc + outerR; x++)
		{
			if (x >= 0 && x < imsize && y >= 0 && y < imsize)
			{
				int dx = x - xc;
				int dy = y - yc;
				int distSq = dx * dx + dy * dy;
				if (distSq >= innerR * innerR && distSq <= outerR * outerR)
				{
					DrawPoint(x, y, r, g, b);
				}
			}
		}
	}
}


void clearImage(unsigned char r, unsigned char g, unsigned char b)
{
	for (int i = 0; i < imsize; i++)
		for (int j = 0; j < imsize; j++)
			DrawPoint(i, j, r, g, b);

	glutPostRedisplay();
}


void executeScript(void)
{
	clearImage(0, 0, 0);

	//calling drawline function
	DrawLine(10,10,350,350,250,245,30);	
	DrawLine(40, 350, 350, 40, 100, 120, 240);

	//drawing simple circles
	DrawCircle(210, 210, 30, 255, 225, 240);
	DrawCircle(210, 210, 60, 0, 220, 220);
	DrawCircle(210, 210, 90, 255, 120, 240);

	//drawing fat circle at (300,100) with inner radius of 30 and outer of 60 with yellow color
	DrawFatCircle(300, 100,30,60,255,255,0);

	//drawing a rectangle
	for (int x = 80; x < 130; x++)
		for (int y = 100; y < 150; y++)
			DrawPoint(x, y, 120, 240, 255);

	//drawing a filled circle (using flood fill)
	DrawCircle(100, 300, 40, 255, 255, 250);
	floodFill(100, 300, 128, 0, 255);

	glutPostRedisplay();
}


void flip(void) // Do not need to modify this
{
	//	flipping is necessary so that the sense of x and y axis is the 
	//	same as in the Shirley text
	for (int i = 0; i < imsize; i++)
		for (int j = 0; j < imsize; j++)
		{
			imageToDisplay[i][j][0] = image[j][i][0];
			imageToDisplay[i][j][1] = image[j][i][1];
			imageToDisplay[i][j][2] = image[j][i][2];
		}
}

void display(void) // Do not need to modify this
{
	glViewport(0, 0, imsize, imsize);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0.0, (GLfloat)imsize, 0.0, (GLfloat)imsize, -1.0, 1.0);
	glMatrixMode(GL_MODELVIEW);

	glRasterPos2i(0, 0);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	flip();
	glDrawPixels((GLsizei)imsize, (GLsizei)imsize, GL_RGB, GL_UNSIGNED_BYTE, imageToDisplay);
	glFlush();
}

void mouseLeftButtonDown(int x, int y) // Do not need to modify this
{
	p0x = x;
	p0y = y;
}

void mouseLeftButtonUp(int x, int y) // Do not need to modify this
{
	p1x = x;
	p1y = y;

	if (curState == 1)
	{
		DrawLine(p0x, p0y, p1x, p1y, 255, 255, 255);
	}
	else if (curState == 2)
	{
		int R = (int)(sqrt((double)((p1x - p0x) * (p1x - p0x) + (p1y - p0y) * (p1y - p0y))));
		DrawCircle(p0x, p0y, R, 255, 255, 255);
	}
	else if (curState == 3)
	{
		int R = (int)(sqrt((double)((p1x - p0x) * (p1x - p0x) + (p1y - p0y) * (p1y - p0y))));
		DrawFatCircle(p0x, p0y, R / 2, R, 255, 255, 255); // Inner radius = R/2, Outer radius = R
	}
}


void mouseRightButton(int x, int y) // Do not need to modify this
{
	floodFill(x, y, 255, 0, 0);
	glutPostRedisplay();
}


void keyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 's':
		executeScript();
		break;
	case 'c':
		clearImage(0, 0, 0);
		break;
	case '1':
		curState = 1;
		break;
	case '2':
		curState = 2;
		break;
	case '3':
		curState = 3; // Fat Circle mode
		break;
	default:
		break;
	}
}


void mouse(int button, int state, int x, int y)
{
	switch (button)
	{
	case GLUT_LEFT_BUTTON:
		if (state == GLUT_DOWN)
			mouseLeftButtonDown(x, imsize - y);
		if (state == GLUT_UP)
			mouseLeftButtonUp(x, imsize - y);
		break;
	case GLUT_RIGHT_BUTTON:
		if (state == GLUT_DOWN)
			mouseRightButton(x, imsize - y);
		break;
	default:
		break;
	}
}


int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(imsize, imsize);
	glutInitWindowPosition(200, 200);
	glutCreateWindow(argv[0]);
	clearImage(0, 0, 0); // YOU MAY SET YOUR OWN BKGRD COLOR
	glutDisplayFunc(display);
	glutMouseFunc(mouse);
	glutKeyboardFunc(keyboard);
	glutMainLoop();
	return 0;
}