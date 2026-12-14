#pragma once

class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);
		
	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu,
	void Reshape(CDC* pDC, int w, int h);	// kod koji treba da se izvrsi svaki put kada se promeni velicina prozora ili pogleda i
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// dealocira resurse alocirane u drugim funkcijama ove klase,

	void DrawAxis(double width);
	void DrawGrid(double width, double height, int nSegW, int nSegH);
	void DrawCylinder(double h, double r1, double r2, int nSeg);
	void DrawSphere(double r, int nSegAlpha, int nSegBeta);
	void DrawCone(double h, double r, int nSeg);
	void DrawBall(double r, float red, float green, float blue);
	void DrawBond(double len, int type, bool yellow);
	void DrawFigure(double angle);

	void RotateView(double dXY, double dXZ);
	void UpdateCameraPosition();
	void Rotiranje(double ugao);
protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 
	double m_eyex, m_eyey, m_eyez;

	double m_cameraR;
	double m_cameraAngleXY; // ugao u horizontalnoj ravni
	double m_cameraAngleXZ; // ugao elevacije

	double rotacija;
};
