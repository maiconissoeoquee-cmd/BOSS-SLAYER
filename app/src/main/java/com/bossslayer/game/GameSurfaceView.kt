package com.boss slayer.game

import android.content.Context
import android.opengl.GLSurfaceView
import android.view.MotionEvent
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class GameSurfaceView(context: Context) : GLSurfaceView(context) {
    private val gameRenderer = GameRenderer()

    init {
        setEGLContextClientVersion(3)
        preserveEGLContextOnPause = true
        setRenderer(gameRenderer)
        renderMode = RENDERMODE_CONTINUOUSLY
    }

    fun sendAction(action: Int) { queueEvent { nativeAction(action) } }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        if (event.action == MotionEvent.ACTION_DOWN) {
            val widthHalf = width / 2f
            val action = if (event.x < widthHalf) 1 else 0
            sendAction(action)
            return true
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
        @JvmStatic private external fun nativeInit()
        @JvmStatic private external fun nativeResize(width: Int, height: Int)
        @JvmStatic private external fun nativeRender()
        @JvmStatic fun nativeAction(action: Int) { nativeActionNative(action) }
        @JvmStatic private external fun nativeActionNative(action: Int)
    }
}
