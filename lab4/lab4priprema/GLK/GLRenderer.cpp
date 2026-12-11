#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
//#pragma comment(lib, "GL\\glut32.lib")

#define POZADINA 0.47, 0, 0
#define VAZA 0, 0.8, 0
#define DEO_KAKTUSA 1, 0.6, 0
#define SFERA 1, 1, 1
#define GRID 0.5, 0.75, 1

#define PI 3.14
double ToRad(double angle) 
{ 
	return angle * PI / 180.0; 
}

CGLRenderer::CGLRenderer(void)
{
	m_hrc = NULL;

	m_cameraR = 15.0;
	m_cameraAngleXY = 0.0;
	m_cameraAngleXZ = 20.0;

	rotacija = 0.0;

	UpdateCameraPosition();
}

CGLRenderer::~CGLRenderer(void)
{
}

bool CGLRenderer::CreateGLContext(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd ;
   	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
   	pfd.nSize  = sizeof(PIXELFORMATDESCRIPTOR);
   	pfd.nVersion   = 1; 
   	pfd.dwFlags    = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;   
   	pfd.iPixelType = PFD_TYPE_RGBA; 
   	pfd.cColorBits = 32;
   	pfd.cDepthBits = 24; 
   	pfd.iLayerType = PFD_MAIN_PLANE;
	
	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);
	
	if (nPixelFormat == 0) return false; 

	BOOL bResult = SetPixelFormat (pDC->m_hDC, nPixelFormat, &pfd);
  	
	if (!bResult) return false; 

   	m_hrc = wglCreateContext(pDC->m_hDC); 

	if (!m_hrc) return false; 

	return true;	
}

void CGLRenderer::PrepareScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(POZADINA, 0);
	glEnable(GL_DEPTH_TEST);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(
		m_eyex, m_eyey, m_eyez,
		0.0, 5.0, 0.0,
		0.0, 1.0, 0.0
	);

	DrawAxis(10.0);
	DrawGrid(10, 10, 10, 10);
    DrawFigure(rotacija);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC *pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50, (double)w / (double)h, 1, 100);
	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	// ... 
	wglMakeCurrent(NULL,NULL); 
	if(m_hrc) 
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::DrawAxis(double width)
{
	glBegin(GL_LINES);
	{
		glColor3f(1, 0, 0);
		glVertex3f(0, 0, 0);
		glVertex3f(width, 0, 0);

		glColor3f(0, 1, 0);
		glVertex3f(0, 0, 0);
		glVertex3f(0, width, 0);

		glColor3f(0, 0, 1);
		glVertex3f(0, 0, 0);
		glVertex3f(0, 0, width);
	}
	glEnd();
}

void CGLRenderer::DrawGrid(double width, double height, int nSegW, int nSegH)
{
    double stepW = width / nSegW;
    double stepH = height / nSegH;
    double startW = -width / 2.;
    double startH = -height / 2.;

    glColor3f(GRID);
    glBegin(GL_LINES);
    {
        for (int i = 0; i <= nSegW; i++)
        {
            glVertex3d(startW + i * stepW, 0, startH);
            glVertex3d(startW + i * stepW, 0, startH + height);
        }
        for (int i = 0; i <= nSegH; i++)
        {
            glVertex3d(startW, 0, startH + i * stepH);
            glVertex3d(startW + width, 0, startH + i * stepH);
        }
    }
    glEnd();
}

void CGLRenderer::DrawCylinder(double h, double r1, double r2, int nSeg)
{
    double angleStep = 360.0 / nSeg;

    glBegin(GL_TRIANGLE_FAN);
    {
        glVertex3d(0, 0, 0);
        for (double angle = 0; angle <= 360; angle += angleStep)
        {
            double rad = ToRad(angle);
            glVertex3d(r1 * cos(rad), 0, r1 * sin(rad));
        }
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    {
        glVertex3d(0, h, 0);
        for (double angle = 0; angle <= 360; angle += angleStep)
        {
            double rad = ToRad(angle);
            glVertex3d(r2 * cos(rad), h, r2 * sin(rad));
        }
    }
    glEnd();

    glBegin(GL_TRIANGLE_STRIP);
    {
        for (double angle = 0; angle <= 360; angle += angleStep)
        {
            double rad = ToRad(angle);

            glVertex3d(r2 * cos(rad), h, r2 * sin(rad));
            glVertex3d(r1 * cos(rad), 0, r1 * sin(rad));
        }
    }
    glEnd();
}

void CGLRenderer::DrawSphere(double r, int nSegAlpha, int nSegBeta)
{
    double alphaStep = 180.0 / nSegAlpha;
    double betaStep = 360.0 / nSegBeta;

    for (double beta = 0; beta < 360; beta += betaStep)
    {
        glBegin(GL_TRIANGLE_STRIP);
        for (double alpha = -90; alpha <= 90 + alphaStep; alpha += alphaStep)
        {
            double radAlpha = ToRad(alpha);
            double radBeta = ToRad(beta);

            double x = r * cos(radAlpha) * cos(radBeta);
            double y = r * sin(radAlpha);
            double z = r * cos(radAlpha) * sin(radBeta);

            glVertex3d(x, y, z);

            radBeta = ToRad(beta + betaStep);

            x = r * cos(radAlpha) * cos(radBeta);
            y = r * sin(radAlpha);
            z = r * cos(radAlpha) * sin(radBeta);

            glVertex3d(x, y, z);
        }
        glEnd();
    }
}

void CGLRenderer::DrawCone(double h, double r, int nSeg)
{
    double angleStep = 360 / nSeg;

    glBegin(GL_TRIANGLE_FAN);
    {
        glVertex3f(0, 0, 0);
        for (double angle = 0; angle <= 360; angle += angleStep)
        {
            double rad = ToRad(angle);
            glVertex3f(r * cos(rad), 0, r * sin(rad));
        }
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    {
        glVertex3d(0, h, 0);
        for (double angle = 0; angle <= 360; angle += angleStep)
        {
            double rad = ToRad(angle);
            glVertex3d(r * cos(rad), 0, r * sin(rad));
        }
    }
    glEnd();
}

void CGLRenderer::DrawFigure(double angle)
{
    glColor3f(VAZA);
    DrawCylinder(1.3, 1, 1.25, 8);

    glTranslated(0, 1.3, 0);
    DrawCylinder(0.6, 1.45, 1.45, 8);

    glTranslated(0, 0.6, 0);
    glRotated(angle, 1, 0, 0);

    glColor3f(1, 1, 0);
    DrawCylinder(1.3, 0.45, 0.45, 8);

    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0, 0.3, 0);
    DrawCylinder(1.3, 0.45, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0, 0.3, 0.125);
    glRotated(45, 1, 0, 0);
    DrawCylinder(1.3, 0.45, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0, 0.3, -0.125);
    glRotated(-45, 1, 0, 0);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 2.1, -0.2);
    glRotated(-45, 1, 0, 0);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 2.1, 0.2);
    glRotated(45, 1, 0, 0);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 3.25, 1.6);
    glRotated(90, 1, 0, 0);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 3.5, 1.35);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 3.5, -1.35);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 3.45, -1.55);
    glRotated(-45, 1, 0, 0);
    DrawCone(1.3, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();

    glPushMatrix();

    glColor3f(DEO_KAKTUSA);
    glTranslated(0.0, 3.25, -1.6);
    glRotated(-90, 1, 0, 0);
    DrawCylinder(1.3, 0.45, 0.45, 8);
    glTranslated(0, 1.6, 0);
    glColor3f(SFERA);
    DrawSphere(0.3, 50, 50);

    glPopMatrix();
}

void CGLRenderer::UpdateCameraPosition()
{
	double radXY = ToRad(m_cameraAngleXY);
	double radXZ = ToRad(m_cameraAngleXZ);

	m_eyex = m_cameraR * cos(radXZ) * cos(radXY);
	m_eyey = m_cameraR * sin(radXZ);
	m_eyez = m_cameraR * cos(radXZ) * sin(radXY);
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	m_cameraAngleXY += dXY;
	m_cameraAngleXZ += dXZ;

	// ogranicenje elevacije da se kamera ne prevrne
	if (m_cameraAngleXZ > 90) 
        m_cameraAngleXZ = 90;
	if (m_cameraAngleXZ < -90) 
        m_cameraAngleXZ = -90;

	UpdateCameraPosition();
}

void CGLRenderer::Rotacija(double ugao)
{
    rotacija += ugao;
}