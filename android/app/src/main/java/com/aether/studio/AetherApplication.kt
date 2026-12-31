package com.aether.studio

import android.app.Application
import android.os.Build
import java.io.File
import java.io.PrintWriter
import java.io.StringWriter
import java.util.Date

class AetherApplication : Application() {
    override fun onCreate() {
        super.onCreate()
        val previous = Thread.getDefaultUncaughtExceptionHandler()
        Thread.setDefaultUncaughtExceptionHandler { thread, error ->
            try {
                val report = File(filesDir, "last-crash.txt")
                val trace = StringWriter()
                error.printStackTrace(PrintWriter(trace))
                report.writeText(
                    "AETHER Studio crash report\n" +
                    "Time: " + Date() + "\n" +
                    "Android: " + Build.VERSION.RELEASE + " (SDK " + Build.VERSION.SDK_INT + ")\n" +
                    "Device: " + Build.MANUFACTURER + " " + Build.MODEL + "\n" +
                    "Thread: " + thread.name + "\n\n" + trace.toString()
                )
            } catch (_: Throwable) {
                // Preserve the original crash even if writing the report fails.
            }
            previous?.uncaughtException(thread, error)
        }
    }
}
