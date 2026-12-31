package com.aether.studio

import android.app.Activity
import android.content.ActivityNotFoundException
import android.content.Intent
import android.graphics.Color
import android.os.Bundle
import android.view.Gravity
import android.view.ViewGroup
import android.webkit.WebChromeClient
import android.webkit.WebView
import android.webkit.WebViewClient
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView
import android.widget.Toast

class MainActivity : Activity() {
    private lateinit var webView: WebView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(8, 13, 22))
        }
        val toolbar = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            setPadding(10, 8, 10, 8)
            setBackgroundColor(Color.rgb(13, 21, 33))
        }
        val brand = TextView(this).apply {
            text = "AETHER"
            textSize = 17f
            setTextColor(Color.rgb(131, 228, 223))
            setPadding(8, 8, 12, 8)
        }
        val studioButton = Button(this).apply {
            text = "Studio"
            setOnClickListener { webView.loadUrl(STUDIO_URL) }
        }
        val termuxButton = Button(this).apply {
            text = "Termux"
            setOnClickListener { openTermuxShell() }
        }
        toolbar.addView(brand)
        toolbar.addView(studioButton)
        toolbar.addView(termuxButton)

        webView = WebView(this).apply {
            setBackgroundColor(Color.rgb(8, 13, 22))
            settings.javaScriptEnabled = true
            settings.domStorageEnabled = true
            settings.allowFileAccess = false
            settings.allowContentAccess = false
            settings.mixedContentMode = android.webkit.WebSettings.MIXED_CONTENT_NEVER_ALLOW
            webViewClient = WebViewClient()
            webChromeClient = WebChromeClient()
        }

        root.addView(toolbar, LinearLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT
        ))
        root.addView(webView, LinearLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, 0, 1f
        ))
        setContentView(root)
        if (savedInstanceState == null) webView.loadUrl(STUDIO_URL)
    }

    private fun openTermuxShell() {
        val intent = Intent("com.termux.RUN_COMMAND").apply {
            setClassName("com.termux", "com.termux.app.RunCommandService")
            putExtra("com.termux.RUN_COMMAND_PATH", "/data/data/com.termux/files/usr/bin/bash")
            putExtra("com.termux.RUN_COMMAND_ARGUMENTS", arrayOf(
                "-lc",
                "cd \"\$HOME/AETHER\" 2>/dev/null || cd \"\$HOME\"; exec bash"
            ))
            putExtra("com.termux.RUN_COMMAND_WORKDIR", "/data/data/com.termux/files/home")
            putExtra("com.termux.RUN_COMMAND_COMMAND_LABEL", "AETHER interactive shell")
        }
        try {
            startService(intent)
            Toast.makeText(this, "Opening an interactive Termux session", Toast.LENGTH_SHORT).show()
        } catch (_: ActivityNotFoundException) {
            showTermuxInstallHint()
        } catch (_: SecurityException) {
            Toast.makeText(
                this,
                "Enable allow-external-apps=true in Termux and grant RUN_COMMAND permission.",
                Toast.LENGTH_LONG
            ).show()
        } catch (_: Exception) {
            showTermuxInstallHint()
        }
    }

    private fun showTermuxInstallHint() {
        Toast.makeText(
            this,
            "Install Termux, open it once, then enable allow-external-apps=true.",
            Toast.LENGTH_LONG
        ).show()
        try {
            startActivity(Intent(Intent.ACTION_VIEW, android.net.Uri.parse(TERMUX_URL)))
        } catch (_: Exception) {
            // The install hint remains visible if no browser can handle the link.
        }
    }

    override fun onSaveInstanceState(outState: Bundle) {
        webView.saveState(outState)
        super.onSaveInstanceState(outState)
    }

    override fun onDestroy() {
        webView.destroy()
        super.onDestroy()
    }

    companion object {
        private const val STUDIO_URL = "https://worldnewsportal.github.io/AETHER/"
        private const val TERMUX_URL = "https://f-droid.org/packages/com.termux/"
    }
}
