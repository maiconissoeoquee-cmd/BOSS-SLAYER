#include <jni.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <algorithm>
#include <cmath>
#include <vector>

#define LOG_TAG "BossSlayer"
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {
GLuint program = 0;
GLint positionLoc = -1;
GLint colorLoc = -1;
int viewportWidth = 1;
int viewportHeight = 1;
float playerOffset = -0.48f;
float bossHealth = 1.0f;
float playerHealth = 1.0f;
float stamina = 1.0f;
float flash = 0.0f;

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0; glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[1024]; glGetShaderInfoLog(shader, sizeof(log), nullptr, log); LOGE("Shader error: %s", log); glDeleteShader(shader); return 0; }
    return shader;
}

void initGraphics() {
    const char* vertex = "#version 300 es\\nlayout(location=0) in vec2 aPosition;\\nvoid main(){ gl_Position=vec4(aPosition,0.0,1.0); }";
    const char* fragment = "#version 300 es\\nprecision mediump float;\\nuniform vec4 uColor;\\nout vec4 fragColor;\\nvoid main(){ fragColor=uColor; }";
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertex);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragment);
    if (!vs || !fs) return;
    program = glCreateProgram(); glAttachShader(program, vs); glAttachShader(program, fs); glLinkProgram(program);
    glDeleteShader(vs); glDeleteShader(fs);
    GLint ok = 0; glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) { char log[1024]; glGetProgramInfoLog(program, sizeof(log), nullptr, log); LOGE("Link error: %s", log); glDeleteProgram(program); program = 0; return; }
    positionLoc = 0; colorLoc = glGetUniformLocation(program, "uColor");
}

void polygon(const std::vector<float>& points, float r, float g, float b, float a=1.0f) {
    if (!program || points.size() < 6) return;
    glUseProgram(program); glUniform4f(colorLoc, r,g,b,a);
    glEnableVertexAttribArray(positionLoc);
    glVertexAttribPointer(positionLoc, 2, GL_FLOAT, GL_FALSE, 0, points.data());
    glDrawArrays(GL_TRIANGLE_FAN, 0, static_cast<GLsizei>(points.size()/2));
    glDisableVertexAttribArray(positionLoc);
}
void rect(float x1,float y1,float x2,float y2,float r,float g,float b,float a=1.0f) {
    polygon({x1,y1,x2,y1,x2,y2,x1,y2},r,g,b,a);
}
void circle(float cx,float cy,float radius,float r,float g,float b) {
    std::vector<float> p; p.reserve(66); p.push_back(cx); p.push_back(cy);
    for(int i=0;i<=32;i++){ float t=6.2831853f*i/32.0f; p.push_back(cx+std::cos(t)*radius); p.push_back(cy+std::sin(t)*radius); }
    polygon(p,r,g,b);
}
void drawScene() {
    // Arena floor and distant gothic walls.
    polygon({-1,-0.12f,1,-0.12f,1,-1,-1,-1},0.16f,0.15f,0.17f);
    polygon({-1,0.58f,-0.72f,0.82f,0.72f,0.82f,1,0.58f},0.10f,0.09f,0.12f);
    rect(-0.92f,0.12f,-0.78f,0.72f,0.20f,0.18f,0.19f);
    rect(0.78f,0.12f,0.92f,0.72f,0.20f,0.18f,0.19f);
    // Floor perspective lines.
    for(int i=0;i<5;i++){ float y=-0.25f-i*0.14f; rect(-0.95f,y,0.95f,y+0.006f,0.27f,0.25f,0.26f); }
    // Player knight silhouette: steel helm, torso, arms, legs and sword.
    float px=playerOffset;
    polygon({px-0.12f,-0.48f,px+0.12f,-0.48f,px+0.09f,-0.12f,px-0.09f,-0.12f},0.42f,0.45f,0.49f);
    polygon({px-0.10f,-0.12f,px+0.10f,-0.12f,px+0.07f,0.08f,px-0.07f,0.08f},0.62f,0.65f,0.68f);
    circle(px,0.17f,0.085f,0.53f,0.56f,0.60f);
    rect(px-0.16f,-0.22f,px-0.10f,0.02f,0.48f,0.50f,0.53f);
    rect(px+0.10f,-0.22f,px+0.16f,0.02f,0.48f,0.50f,0.53f);
    rect(px-0.085f,-0.72f,px-0.015f,-0.47f,0.30f,0.31f,0.34f);
    rect(px+0.015f,-0.72f,px+0.085f,-0.47f,0.30f,0.31f,0.34f);
    rect(px+0.15f,-0.18f,px+0.19f,0.32f,0.72f,0.73f,0.75f);
    // Boss silhouette, horned and larger than the player.
    polygon({0.48f,-0.56f,0.88f,-0.56f,0.84f,0.12f,0.52f,0.12f},0.25f,0.12f,0.13f);
    circle(0.68f,0.22f,0.16f,0.32f,0.13f,0.14f);
    polygon({0.54f,0.31f,0.49f,0.52f,0.62f,0.39f,0.65f,0.31f},0.55f,0.20f,0.16f);
    polygon({0.75f,0.31f,0.86f,0.52f,0.79f,0.31f},0.55f,0.20f,0.16f);
    rect(0.59f,0.20f,0.63f,0.24f,1.0f,0.24f,0.08f);
    rect(0.72f,0.20f,0.76f,0.24f,1.0f,0.24f,0.08f);
    // HUD bars.
    rect(-0.94f,0.88f,0.94f,0.96f,0.08f,0.07f,0.08f);
    rect(-0.92f,0.895f,-0.92f+1.84f*playerHealth,0.945f,0.55f,0.10f,0.12f);
    rect(0.30f,0.72f,0.94f,0.79f,0.08f,0.06f,0.07f);
    rect(0.31f,0.735f,0.31f+0.62f*bossHealth,0.775f,0.72f,0.12f,0.10f);
    rect(-0.94f,-0.91f,-0.54f,-0.86f,0.08f,0.08f,0.09f);
    rect(-0.93f,-0.90f,-0.93f+0.38f*stamina,-0.87f,0.16f,0.48f,0.28f);
    if(flash>0.0f){ rect(-1.0f,-1.0f,1.0f,1.0f,0.65f,0.08f,0.06f,flash*0.22f); flash=std::max(0.0f,flash-0.025f); }
}
}

extern "C" JNIEXPORT void JNICALL Java_com_boss slayer_game_GameSurfaceView_nativeInit(JNIEnv*, jclass) __attribute__((visibility("default")));
extern "C" JNIEXPORT void JNICALL Java_com_boss slayer_game_GameSurfaceView_nativeInit(JNIEnv*, jclass) { initGraphics(); }
extern "C" JNIEXPORT void JNICALL Java_com_boss slayer_game_GameSurfaceView_nativeResize(JNIEnv*, jclass, jint w, jint h) { viewportWidth=std::max(1,(int)w); viewportHeight=std::max(1,(int)h); glViewport(0,0,viewportWidth,viewportHeight); }
extern "C" JNIEXPORT void JNICALL Java_com_boss slayer_game_GameSurfaceView_nativeRender(JNIEnv*, jclass) { glClearColor(0.035f,0.028f,0.035f,1.0f); glClear(GL_COLOR_BUFFER_BIT); drawScene(); stamina=std::min(1.0f,stamina+0.0018f); }
extern "C" JNIEXPORT void JNICALL Java_com_boss_slayer_game_GameSurfaceView_nativeActionNative(JNIEnv*, jclass, jint action) {
    switch(action){
        case 0: bossHealth=std::max(0.0f,bossHealth-0.08f); stamina=std::max(0.0f,stamina-0.10f); break;
        case 1: playerOffset=std::min(0.0f,playerOffset+0.10f); stamina=std::max(0.0f,stamina-0.14f); break;
        case 2: bossHealth=std::max(0.0f,bossHealth-0.18f); stamina=std::max(0.0f,stamina-0.24f); break;
        case 3: stamina=std::max(0.0f,stamina-0.04f); break;
        default: break;
    }
    if(bossHealth<=0.0f) bossHealth=1.0f;
}
