package com.boss slayer.game

import android.app.Activity
import android.os.Bundle
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.LinearLayout
import android.widget.FrameLayout

class MainActivity : Activity() {
    private lateinit var gameView: GameSurfaceView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.decorView.systemUiVisibility = (
            View.SYSTEM_UI_FLAG_FULLSCREEN or View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY or View.SYSTEM_UI_FLAG_LAYOUT_STABLE or
            View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION or View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
        )

        gameView = GameSurfaceView(this)
        val root = FrameLayout(this)
        root.addView(gameView, FrameLayout.LayoutParams(-1, -1))

        val controls = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER
            setPadding(10, 8, 10, 18)
        }
        listOf("ATAQUE" to 0, "ESQUIVA" to 1, "PODER" to 2, "GUARDAR" to 3).forEach { (label, action) ->
            val button = Button(this).apply {
                text = label
                textSize = 11f
                isAllCaps = true
                alpha = 0.88f
                setOnClickListener { gameView.sendAction(action) }
            }
            controls.addView(button, LinearLayout.LayoutParams(0, 58, 1f).apply {
                marginStart = 4; marginEnd = 4
            })
        }
        val controlParams = FrameLayout.LayoutParams(-1, -2, Gravity.BOTTOM or Gravity.CENTER_HORIZONTAL)
        root.addView(controls, controlParams)
        setContentView(root)
    }

    override fun onPause() { super.onPause(); gameView.onPause() }
    override fun onResume() { super.onResume(); gameView.onResume() }
}
