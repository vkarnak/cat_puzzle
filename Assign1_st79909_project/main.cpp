#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <vector>
#include <ctime>

using namespace std;

struct HeadBase { float x, y, radius; float color[3]; };
struct Eye { float x, y, radius; float color[3]; };
struct Ear { float x1, y1; float x2, y2; float x3, y3; float color[3]; };
struct Nose { float x1, y1, x2, y2, x3, y3; float color[3]; };
struct Muzzle { Nose nose; float mouthX, mouthY; };
struct Body { float x, y, radiusX, radiusY; float color[3]; };
struct Paw { float x, y, radiusX, radiusY; float color[3]; };

void drawCircle(float cx, float cy, float r, int segments = 60) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.14159265358979f * i / segments;
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}
void drawOval(float cx, float cy, float rx, float ry, int segments = 60) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.14159265358979f * i / segments;
        glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry);
    }
    glEnd();
}
void drawPolygon(const vector<pair<float, float>>& pts) {
    glBegin(GL_POLYGON);
    for (auto& p : pts) glVertex2f(p.first, p.second);
    glEnd();
}

void drawCircleOutline(float cx, float cy, float r, int segments = 60) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; i++) {
        float a = 2.0f * 3.14159265358979f * i / segments;
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}
void drawOvalOutline(float cx, float cy, float rx, float ry, int segments = 60) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; i++) {
        float a = 2.0f * 3.14159265358979f * i / segments;
        glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry);
    }
    glEnd();
}
void drawTriangleOutline(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_LINE_LOOP);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void drawDashedCircleOutline(float cx, float cy, float r, int segments = 60) {
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x0F0F);
    drawCircleOutline(cx, cy, r, segments);
    glDisable(GL_LINE_STIPPLE);
}
void drawDashedOvalOutline(float cx, float cy, float rx, float ry, int segments = 60) {
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x0F0F);
    drawOvalOutline(cx, cy, rx, ry, segments);
    glDisable(GL_LINE_STIPPLE);
}
void drawDashedTriangleOutline(float x1, float y1, float x2, float y2, float x3, float y3) {
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x0F0F);
    drawTriangleOutline(x1, y1, x2, y2, x3, y3);
    glDisable(GL_LINE_STIPPLE);
}

void drawBezier(float x1, float y1, float cx, float cy, float x2, float y2, int segments = 40) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= segments; i++) {
        float t = (float)i / segments;
        float it = 1.0f - t;
        float xt = it * it * x1 + 2 * it * t * cx + t * t * x2;
        float yt = it * it * y1 + 2 * it * t * cy + t * t * y2;
        glVertex2f(xt, yt);
    }
    glEnd();
}

void drawHeadBase(const HeadBase& head) {
    glColor3f(head.color[0], head.color[1], head.color[2]);
    drawCircle(head.x, head.y, head.radius);
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawCircleOutline(head.x, head.y, head.radius);
}
void drawEye(const Eye& eye) {
    glColor3f(1, 1, 1);
    drawCircle(eye.x, eye.y, eye.radius);
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawCircleOutline(eye.x, eye.y, eye.radius);
    glColor3f(0, 0, 0);
    drawCircle(eye.x, eye.y, eye.radius * 0.4f);
}
void drawNose(const Nose& nose) {
    glColor3f(nose.color[0], nose.color[1], nose.color[2]);
    glBegin(GL_TRIANGLES);
    glVertex2f(nose.x1, nose.y1);
    glVertex2f(nose.x2, nose.y2);
    glVertex2f(nose.x3, nose.y3);
    glEnd();
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawTriangleOutline(nose.x1, nose.y1, nose.x2, nose.y2, nose.x3, nose.y3);
}
void drawEar(const Ear& ear) {
    glColor3f(ear.color[0], ear.color[1], ear.color[2]);
    glBegin(GL_TRIANGLES);
    glVertex2f(ear.x1, ear.y1);
    glVertex2f(ear.x2, ear.y2);
    glVertex2f(ear.x3, ear.y3);
    glEnd();
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawTriangleOutline(ear.x1, ear.y1, ear.x2, ear.y2, ear.x3, ear.y3);

    glColor3f(1.0f, 0.6f, 0.7f);
    float ix1 = ear.x1 * 0.7f + (ear.x2 + ear.x3) * 0.15f;
    float iy1 = ear.y1 * 0.85f + (ear.y2 + ear.y3) * 0.075f;
    float ix2 = ear.x2 * 0.82f + ear.x1 * 0.18f;
    float iy2 = ear.y2 * 0.82f + ear.y1 * 0.18f;
    float ix3 = ear.x3 * 0.82f + ear.x1 * 0.18f;
    float iy3 = ear.y3 * 0.82f + ear.y1 * 0.18f;
    glBegin(GL_TRIANGLES);
    glVertex2f(ix1, iy1);
    glVertex2f(ix2, iy2);
    glVertex2f(ix3, iy3);
    glEnd();
    glColor3f(0, 0, 0); glLineWidth(2.0f);
    drawTriangleOutline(ix1, iy1, ix2, iy2, ix3, iy3);
}
void drawBody(const Body& body) {
    glColor3f(body.color[0], body.color[1], body.color[2]);
    drawOval(body.x, body.y, body.radiusX, body.radiusY);
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawOvalOutline(body.x, body.y, body.radiusX, body.radiusY);
}
void drawPaw(const Paw& paw) {
    glColor3f(paw.color[0], paw.color[1], paw.color[2]);
    drawOval(paw.x, paw.y, paw.radiusX, paw.radiusY);
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawOvalOutline(paw.x, paw.y, paw.radiusX, paw.radiusY);
}
void drawMuzzle(const Muzzle& m) {

    drawNose(m.nose);

    float whiskerOffsetX = 0.03f;
    float whiskerOffsetY = -0.02f;

    glColor3f(0, 0, 0);
    glLineWidth(2.5f);
    glBegin(GL_LINES);

    glVertex2f(m.nose.x1 - 0.05f + whiskerOffsetX, m.nose.y1 + 0.04f + whiskerOffsetY);
    glVertex2f(m.nose.x1 - 0.12f + whiskerOffsetX, m.nose.y1 + 0.07f + whiskerOffsetY);

    glVertex2f(m.nose.x1 - 0.05f + whiskerOffsetX, m.nose.y1 + 0.02f + whiskerOffsetY);
    glVertex2f(m.nose.x1 - 0.12f + whiskerOffsetX, m.nose.y1 + 0.02f + whiskerOffsetY);

    glVertex2f(m.nose.x1 - 0.05f + whiskerOffsetX, m.nose.y1 + 0.0f + whiskerOffsetY);
    glVertex2f(m.nose.x1 - 0.12f + whiskerOffsetX, m.nose.y1 - 0.03f + whiskerOffsetY);

    glVertex2f(m.nose.x1 + 0.05f + whiskerOffsetX, m.nose.y1 + 0.04f + whiskerOffsetY);
    glVertex2f(m.nose.x1 + 0.12f + whiskerOffsetX, m.nose.y1 + 0.07f + whiskerOffsetY);

    glVertex2f(m.nose.x1 + 0.05f + whiskerOffsetX, m.nose.y1 + 0.02f + whiskerOffsetY);
    glVertex2f(m.nose.x1 + 0.12f + whiskerOffsetX, m.nose.y1 + 0.02f + whiskerOffsetY);

    glVertex2f(m.nose.x1 + 0.05f + whiskerOffsetX, m.nose.y1 + 0.0f + whiskerOffsetY);
    glVertex2f(m.nose.x1 + 0.12f + whiskerOffsetX, m.nose.y1 - 0.03f + whiskerOffsetY);

    glEnd();

    glColor3f(0, 0, 0);
    glLineWidth(3.0f);

    glBegin(GL_LINES);
    glVertex2f(m.mouthX, m.mouthY);
    glVertex2f(m.mouthX, m.mouthY - 0.03f);
    glEnd();

    drawBezier(m.mouthX, m.mouthY - 0.02f,
        m.mouthX - 0.03f, m.mouthY - 0.06f,
        m.mouthX - 0.045f, m.mouthY - 0.01f);

    drawBezier(m.mouthX, m.mouthY - 0.02f,
        m.mouthX + 0.03f, m.mouthY - 0.06f,
        m.mouthX + 0.045f, m.mouthY - 0.01f);
}
void drawTail() {
    float x1 = 0.99f, y1 = -0.20f;
    float cx1 = 0.75f, cy1 = 0.25f;
    float x2 = 0.95f, y2 = 0.55f;
    float x3 = 0.99f, y3 = -0.28f;
    float cx2 = 0.60f, cy2 = 0.35f;
    float x4 = 0.95f, y4 = 0.55f;

    glColor3f(1.0f, 0.8f, 0.4f);
    glBegin(GL_TRIANGLE_STRIP);

    for (int i = 0; i <= 40; i++) {
        float t = (float)i / 40.0f;
        float it = 1.0f - t;
        float ux = it * it * x1 + 2 * it * t * cx1 + t * t * x2;
        float uy = it * it * y1 + 2 * it * t * cy1 + t * t * y2;
        float lx = it * it * x3 + 2 * it * t * cx2 + t * t * x4;
        float ly = it * it * y3 + 2 * it * t * cy2 + t * t * y4;
        glVertex2f(ux, uy);
        glVertex2f(lx, ly);
    }
    glEnd();
    glColor3f(0, 0, 0); glLineWidth(3.0f);
    drawBezier(x1, y1, cx1, cy1, x2, y2);
    drawBezier(x3, y3, cx2, cy2, x4, y4);
}

struct PuzzlePart {
    float x, y;
    float targetX, targetY;
    float size;
    float scale = 1.0f;
    float angle = 0.0f;
    enum Type {
        HEAD, EYE_L, EYE_R, EAR_L, EAR_R, MUZZLE, BODY, PAW_LF, PAW_RF, PAW_LB, PAW_RB, TAIL
    } type;
    bool placed = false;
};

vector<PuzzlePart> parts;
int grabbed = -1;
float grabDX = 0, grabDY = 0;
float mouseX = 0.0f, mouseY = 0.0f;
float toGLX(double x, int w) { return float((x / w) * 4.0 - 2.0); }
float toGLY(double y, int h) { return float(2.0 - (y / h) * 4.0); }

bool pointInTriangle(float px, float py, float x1, float y1, float x2, float y2, float x3, float y3) {
    float denom = (y2 - y3) * (x1 - x3) + (x3 - x2) * (y1 - y3);
    const float EPS = 1e-6f;
    if (fabs(denom) < EPS) return false;
    float a = ((y2 - y3) * (px - x3) + (x3 - x2) * (py - y3)) / denom;
    float b = ((y3 - y1) * (px - x3) + (x1 - x3) * (py - y3)) / denom;
    float c = 1.0f - a - b;
    return a >= 0 && b >= 0 && c >= 0;
}

bool inside(PuzzlePart& p, float mx, float my)
{
    float dx = mx - p.x;
    float dy = my - p.y;

    float rad = -p.angle * 3.14159265358979f / 180.0f;
    float ca = cosf(rad), sa = sinf(rad);
    float rx = dx * ca - dy * sa;
    float ry = dx * sa + dy * ca;

    float absScale = fabs(p.scale);
    if (absScale < 1e-6f) absScale = 1e-6f;
    float lx = rx / absScale;
    float ly = ry / absScale;

    switch (p.type) {
    case PuzzlePart::EAR_L:
        return pointInTriangle(lx, ly, -0.24f, 0.09f, -0.20f, 0.50f, -0.05f, 0.25f);
    case PuzzlePart::EAR_R:
        return pointInTriangle(lx, ly, 0.24f, 0.09f, 0.20f, 0.50f, 0.05f, 0.25f);
    case PuzzlePart::MUZZLE:
        return pointInTriangle(lx, ly, -0.03f, -0.05f, 0.03f, -0.05f, 0.0f, -0.10f);
    default:
        float r = p.size;
        return lx * lx + ly * ly < r * r;
    }
}

void mouse_button_callback(GLFWwindow* win, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        for (int i = (int)parts.size() - 1; i >= 0; --i) {
            if (parts[i].placed) continue;
            if (inside(parts[i], mouseX, mouseY)) {
                grabbed = i; grabDX = mouseX - parts[i].x; grabDY = mouseY - parts[i].y; return;
            }
        }
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        if (grabbed != -1) {
            PuzzlePart& p = parts[grabbed];
            float dx = p.x - p.targetX, dy = p.y - p.targetY;
            if (dx * dx + dy * dy < 0.05f) {
                p.x = p.targetX;
                p.y = p.targetY;
                p.placed = true;
                p.angle = 0.0f;
                p.scale = 1.0f;
            }
        }
        grabbed = -1;
    }
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    int w, h; glfwGetWindowSize(window, &w, &h);
    mouseX = toGLX(xpos, w); mouseY = toGLY(ypos, h);
    if (grabbed != -1) {
        parts[grabbed].x = mouseX - grabDX;
        parts[grabbed].y = mouseY - grabDY;
    }
    for (auto& p : parts) {
        if (!p.placed && grabbed != &p - &parts[0]) {
            if (inside(p, mouseX, mouseY))
                p.scale = 1.2f;
            else
                p.scale = 1.0f;
        }
    }
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (grabbed != -1 && !parts[grabbed].placed) {
        PuzzlePart& p = parts[grabbed];
        if (action == GLFW_PRESS || action == GLFW_REPEAT) {
            float rotateStep = 5.0f;
            float scaleStep = 0.05f;
            float nudgeStep = 0.02f;

            switch (p.type) {
            case PuzzlePart::TAIL: rotateStep = 10.0f; scaleStep = 0.06f; break;
            case PuzzlePart::HEAD: rotateStep = 7.0f; scaleStep = 0.04f; break;
            case PuzzlePart::BODY: rotateStep = 3.0f; scaleStep = 0.03f; break;
            case PuzzlePart::EAR_L:
            case PuzzlePart::EAR_R: rotateStep = 8.0f; scaleStep = 0.07f; break;
            default: break;
            }

            if (key == GLFW_KEY_LEFT) {
                p.angle += rotateStep;
            }
            else if (key == GLFW_KEY_RIGHT) {
                p.angle -= rotateStep;
            }
            else if (key == GLFW_KEY_KP_ADD || key == GLFW_KEY_EQUAL) {
                p.scale += scaleStep;
                if (p.scale > 3.0f) p.scale = 3.0f;
            }
            else if (key == GLFW_KEY_KP_SUBTRACT || key == GLFW_KEY_MINUS) {
                p.scale -= scaleStep;
                if (p.scale < 0.2f) p.scale = 0.2f;
            }
            else if (key == GLFW_KEY_W) {
                p.y += nudgeStep;
            }
            else if (key == GLFW_KEY_S) {
                p.y -= nudgeStep;
            }
            else if (key == GLFW_KEY_A) {
                p.x -= nudgeStep;
            }
            else if (key == GLFW_KEY_D) {
                p.x += nudgeStep;
            }
        }
    }
}

void drawDashedSilhouette() {
    float headX = 0, headY = 0, headR = 0.25f;
    float eyeLx = -0.12f, eyeLy = 0.05f, eyeRx = 0.12f, eyeRy = 0.05f, eyeR = 0.05f;
    float bodyX = 0.45f, bodyY = -0.25f, bodyRX = 0.55f, bodyRY = 0.25f;
    float pawLFx = -0.05f, pawLFy = -0.56f, pawRFx = 0.06f, pawRFy = -0.62f;
    float pawLBx = 0.72f, pawLBy = -0.56f, pawRBx = 0.82f, pawRBy = -0.62f;
    float muzzleX = 0.0f, muzzleY = -0.50f;
    float earLx1 = -0.24f, earLy1 = 0.09f, earLx2 = -0.20f, earLy2 = 0.50f, earLx3 = -0.05f, earLy3 = 0.25f;
    float earRx1 = 0.24f, earRy1 = 0.09f, earRx2 = 0.20f, earRy2 = 0.50f, earRx3 = 0.05f, earRy3 = 0.25f;
    float tailAnchorX = 0.95f, tailAnchorY = 0.55f;

    glColor3f(0, 0, 0);
    glLineWidth(2.0f);

    drawDashedOvalOutline(bodyX, bodyY, bodyRX, bodyRY, 80);
    drawDashedCircleOutline(headX, headY, headR, 80);
    drawDashedCircleOutline(eyeLx, eyeLy, eyeR, 40);
    drawDashedCircleOutline(eyeRx, eyeRy, eyeR, 40);
    drawDashedTriangleOutline(earLx1, earLy1, earLx2, earLy2, earLx3, earLy3);
    drawDashedTriangleOutline(earRx1, earRy1, earRx2, earRy2, earRx3, earRy3);
    drawDashedTriangleOutline(0.0f, -0.13f, -0.03f, -0.08f, 0.03f, -0.08f);
    drawDashedOvalOutline(pawLFx, pawLFy, 0.07f, 0.35f, 40);
    drawDashedOvalOutline(pawRFx, pawRFy, 0.07f, 0.35f, 40);
    drawDashedOvalOutline(pawLBx, pawLBy, 0.06f, 0.35f, 40);
    drawDashedOvalOutline(pawRBx, pawRBy, 0.06f, 0.35f, 40);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    glColor3f(0, 0, 0); glLineWidth(2.0f);
    glEnable(GL_LINE_STIPPLE); glLineStipple(1, 0x0F0F);
    drawBezier(0.99f, -0.20f, 0.75f, 0.25f, 0.95f, 0.55f, 60);
    drawBezier(0.99f, -0.28f, 0.60f, 0.35f, 0.95f, 0.55f, 60);
    glDisable(GL_LINE_STIPPLE);
    glPopMatrix();
}

int main() {
    srand((unsigned)time(nullptr));

    if (!glfwInit()) {
        cerr << "GLFW init failed\n";
        return -1;
    }
    GLFWwindow* window = glfwCreateWindow(1200, 900, "Cat Puzzle", NULL, NULL);
    if (!window) { cerr << "Window creation failed\n"; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cerr << "GLAD init failed\n"; glfwDestroyWindow(window); glfwTerminate(); return -1;
    }

    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetKeyCallback(window, key_callback);

    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(-2.0, 2.0, -2.0, 2.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();

    parts = {
    {  1.6f,  0.2f,   0.95f,  0.55f, 0.25f, 1.0f, 0.0f, PuzzlePart::TAIL, false },
    { -1.6f,  1.6f,  -0.05f, -0.56f, 0.25f, 1.0f, 0.0f, PuzzlePart::PAW_LF, false },
    { -1.4f, -1.6f,   0.72f, -0.56f, 0.25f, 1.0f, 0.0f, PuzzlePart::PAW_LB, false },
    { -1.3f, -0.8f,   0.45f, -0.25f, 0.30f, 1.0f, 0.0f, PuzzlePart::BODY, false },
    { -1.5f,  0.5f,  -0.00f,  0.00f, 0.20f, 1.0f, 0.0f, PuzzlePart::EAR_L, false },
    {  1.5f,  0.6f,   0.00f,  0.00f, 0.20f, 1.0f, 0.0f, PuzzlePart::EAR_R, false },
    { -1.3f,  1.2f,   0.00f,  0.00f, 0.30f, 1.0f, 0.0f, PuzzlePart::HEAD, false },
    { -1.7f, -1.3f,  -0.12f,  0.05f, 0.15f, 1.0f, 0.0f, PuzzlePart::EYE_L, false },
    {  1.6f, -1.2f,   0.12f,  0.05f, 0.15f, 1.0f, 0.0f, PuzzlePart::EYE_R, false },
    {  1.3f, -1.0f,   0.00f, -0.10f, 0.20f, 1.0f, 0.0f, PuzzlePart::MUZZLE, false },
    {  1.4f,  1.5f,   0.06f, -0.62f, 0.25f, 1.0f, 0.0f, PuzzlePart::PAW_RF, false },
    {  1.3f, -1.7f,   0.82f, -0.62f, 0.25f, 1.0f, 0.0f, PuzzlePart::PAW_RB, false }
    };

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.9f, 0.9f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glColor3f(0, 0, 0);
        glLineWidth(1.8f);
        drawDashedSilhouette();

        for (auto& p : parts)
        {
            glPushMatrix();

            glTranslatef(p.x, p.y, 0.0f);
            glRotatef(p.angle, 0, 0, 1);

            float useScale = p.scale;
            if (useScale < 0.0f) useScale = fabs(useScale);
            if (!p.placed) {
                glScalef(useScale, useScale, 1.0f);
            }

            switch (p.type)
            {
            case PuzzlePart::HEAD:
            {
                HeadBase h{ 0.0f, 0.0f, 0.25f, {1.0f, 0.8f, 0.4f} };
                drawHeadBase(h);
                break;
            }
            case PuzzlePart::EYE_L:
            case PuzzlePart::EYE_R:
            {
                Eye e{ 0.0f, 0.0f, 0.05f, {0.0f, 0.0f, 0.0f} };
                drawEye(e);
                break;
            }
            case PuzzlePart::EAR_L:
            {
                Ear e{ -0.24f, 0.09f, -0.20f, 0.50f, -0.05f, 0.25f, {1.0f, 0.7f, 0.3f} };
                drawEar(e);
                break;
            }
            case PuzzlePart::EAR_R:
            {
                Ear e{ 0.24f, 0.09f, 0.20f, 0.50f, 0.05f, 0.25f, {1.0f, 0.7f, 0.3f} };
                drawEar(e);
                break;
            }
            case PuzzlePart::MUZZLE:
            {
                Nose n{ -0.03f, 0.02f, 0.03f, 0.02f, 0.0f, -0.03f, {1.0f, 0.4f, 0.4f} };
                Muzzle mm; mm.nose = n; mm.mouthX = 0.0f; mm.mouthY = -0.02f;
                drawMuzzle(mm);
                break;
            }
            case PuzzlePart::BODY:
            {
                Body b{ 0.0f, 0.0f, 0.55f, 0.25f, {1.0f, 0.8f, 0.4f} };
                drawBody(b);
                break;
            }
            case PuzzlePart::PAW_LF:
            case PuzzlePart::PAW_RF:
            case PuzzlePart::PAW_LB:
            case PuzzlePart::PAW_RB:
            {
                Paw paw{ 0.0f, 0.0f, 0.07f, 0.35f, {1.0f, 0.8f, 0.4f} };
                drawPaw(paw);
                break;
            }
            case PuzzlePart::TAIL:
            {
                glPushMatrix();
                glTranslatef(-0.95f, -0.55f, 0.0f);
                drawTail();
                glPopMatrix();
                break;
            }
            }

            glPopMatrix();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
