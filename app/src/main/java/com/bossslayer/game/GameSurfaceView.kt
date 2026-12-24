package com.bossslayer.game

import android.content.Context
import android.opengl.GLSurfaceView
import android.view.MotionEvent
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class GameSurfaceView(context: Context) : GLSurfaceView(context) {
    init {
        setEGLContextClientVersion(3)
        preserveEGLContextOnPause = true
        setRenderer(GameRenderer())
        renderMode = RENDERMODE_CONTINUOUSLY
    }

    fun sendAction(action: Int) { queueEvent { nativeActionNative(action) } }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        if (event.action == MotionEvent.ACTION_DOWN) {
            val action = if (event.x < width / 2f) 1 else 0
            sendAction(action)
        }
        return true
    }

    private class GameRenderer : Renderer {
        override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) { nativeInit() }
        override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) { nativeResize(width, height) }
        override fun onDrawFrame(gl: GL10?) { nativeRender() }
    }

    companion object {
        init { System.loadLibrary("boss_slayer") }
        @JvmStatic external fun nativeInit()
        @JvmStatic external fun nativeResize(width: Int, height: Int)
        @JvmStatic external fun nativeRender()
        @JvmStatic external fun nativeActionNative(action: Int)
    }
}
