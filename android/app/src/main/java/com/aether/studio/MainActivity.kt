package com.aether.studio

import android.app.Activity
import android.app.AlertDialog
import android.content.Intent
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.net.Uri
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.text.Editable
import android.text.InputType
import android.text.Spannable
import android.text.Spanned
import android.text.TextWatcher
import android.text.style.ForegroundColorSpan
import android.view.Gravity
import android.widget.FrameLayout
import android.view.KeyEvent
import android.view.ViewGroup
import android.widget.EditText
import android.widget.HorizontalScrollView
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView
import android.widget.Toast
import java.io.File
import java.util.concurrent.Executors

class MainActivity : Activity() {
    private lateinit var editor: EditText
    private lateinit var gutter: TextView
    private lateinit var gutterScroll: ScrollView
    private lateinit var output: TextView
    private lateinit var status: TextView
    private lateinit var projectLabel: TextView

    private val projectsRoot by lazy { File(filesDir, "AETHER/projects").apply { mkdirs() } }
    private lateinit var currentProject: File
    private lateinit var activeFile: File
    private val compilerExecutor = Executors.newSingleThreadExecutor()
    private val mainHandler = Handler(Looper.getMainLooper())
    private var nativeAvailable = false
    private var autoIndenting = false
    private var pendingExport = ""
    private var searchCursor = 0

    external fun nativeProcess(source: String, command: String): String

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.statusBarColor = Color.rgb(8, 13, 22)
        window.navigationBarColor = Color.rgb(8, 13, 22)
        buildEditorUi()

        try {
            System.loadLibrary("aether_android")
            nativeAvailable = true
            status.text = "NATIVE COMPILER READY"
            output.text = "AETHER compiler frontend loaded. Select Check, Lexer, AST or AIR."
        } catch (error: LinkageError) {
            nativeAvailable = false
            status.text = "COMPILER LIBRARY UNAVAILABLE"
            output.text = "The editor is available, but the native compiler could not load.\n" +
                error.javaClass.simpleName + ": " + (error.message ?: "No details")
        }

        try {
            val defaultProject = File(projectsRoot, "default")
            defaultProject.mkdirs()
            openProject(defaultProject, saveCurrent = false)
        } catch (error: Exception) {
            status.text = "PROJECT INITIALIZATION ERROR"
            output.text = error.javaClass.simpleName + ": " + (error.message ?: "No details")
        }

        val previousCrash = File(filesDir, "last-crash.txt")
        if (previousCrash.exists()) {
            output.text = "A previous unexpected app crash was recorded.\nOpen Diagnostics to inspect it.\n\n" + previousCrash.readText().take(5000)
        }
    }

    private fun dp(value: Int): Int = (value * resources.displayMetrics.density).toInt()

    private fun buildEditorUi() {
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(8, 13, 22))
            setPadding(dp(10), dp(8), dp(10), dp(6))
        }

        val top = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
        }
        top.addView(TextView(this).apply {
            text = "AETHER"
            textSize = 21f
            typeface = Typeface.DEFAULT_BOLD
            setTextColor(Color.rgb(98, 216, 208))
        })
        top.addView(TextView(this).apply {
            text = "  NATIVE CODE STUDIO"
            textSize = 9f
            typeface = Typeface.DEFAULT_BOLD
            setTextColor(Color.rgb(130, 151, 171))
        })
        root.addView(top)

        projectLabel = TextView(this).apply {
            text = "PROJECT / default"
            textSize = 11f
            setTextColor(Color.rgb(171, 194, 207))
            setPadding(dp(2), dp(7), dp(2), dp(7))
            setOnClickListener { chooseProject() }
        }
        root.addView(projectLabel)

        val toolbarScroll = HorizontalScrollView(this).apply { isHorizontalScrollBarEnabled = false }
        val toolbar = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        tool(toolbar, "Project") { chooseProject() }
        tool(toolbar, "Files") { chooseFile() }
        tool(toolbar, "New") { createFile() }
        tool(toolbar, "Save") { saveSource() }
        tool(toolbar, "Find") { showFindDialog() }
        tool(toolbar, "Replace") { showReplaceDialog() }
        tool(toolbar, "Import") { importSource() }
        tool(toolbar, "Export") { exportSource() }
        tool(toolbar, "Logs") { showDiagnostics() }
        tool(toolbar, "Releases") { openReleases() }
        toolbarScroll.addView(toolbar)
        root.addView(toolbarScroll)

        val editorPanel = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            setBackgroundColor(Color.rgb(12, 19, 29))
        }
        gutter = TextView(this).apply {
            text = "1"
            textSize = 13f
            typeface = Typeface.MONOSPACE
            setTextColor(Color.rgb(86, 112, 132))
            gravity = Gravity.TOP or Gravity.END
            setPadding(dp(8), dp(12), dp(8), dp(12))
            setBackgroundColor(Color.rgb(10, 16, 25))
        }
        gutterScroll = ScrollView(this).apply {
            isVerticalScrollBarEnabled = false
            isFillViewport = true
            addView(gutter, FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT))
        }
        editor = EditText(this).apply {
            textSize = 13f
            typeface = Typeface.MONOSPACE
            setTextColor(Color.rgb(220, 231, 242))
            setHintTextColor(Color.rgb(100, 122, 142))
            hint = "# Write AETHER code here"
            gravity = Gravity.TOP or Gravity.START
            setPadding(dp(10), dp(12), dp(10), dp(16))
            setBackgroundColor(Color.TRANSPARENT)
            inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_FLAG_MULTI_LINE or InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
            isSingleLine = false
            minLines = 20
            setHorizontallyScrolling(true)
        }
        val editorScroll = ScrollView(this).apply {
            isFillViewport = true
            addView(editor, FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT))
            setOnScrollChangeListener { _, _, y, _, _ -> gutterScroll.scrollTo(0, y) }
        }
        editorPanel.addView(gutterScroll, LinearLayout.LayoutParams(dp(42), ViewGroup.LayoutParams.MATCH_PARENT))
        editorPanel.addView(editorScroll, LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.MATCH_PARENT, 1f))
        root.addView(editorPanel, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1.55f))

        val editorTools = HorizontalScrollView(this).apply { isHorizontalScrollBarEnabled = false }
        val editorToolRow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        tool(editorToolRow, "Indent") { insertAtCursor("    ") }
        tool(editorToolRow, "Comment") { toggleLineComment() }
        tool(editorToolRow, "Select all") { editor.selectAll() }
        tool(editorToolRow, "Clear output") { output.text = "Compiler output cleared." }
        editorTools.addView(editorToolRow)
        root.addView(editorTools)

        root.addView(TextView(this).apply {
            text = "COMPILER CONSOLE"
            textSize = 9f
            typeface = Typeface.DEFAULT_BOLD
            setTextColor(Color.rgb(98, 216, 208))
            setPadding(dp(3), dp(8), dp(3), dp(5))
        })

        val consoleScroll = ScrollView(this).apply {
            setBackgroundColor(Color.rgb(5, 10, 16))
            isFillViewport = true
            output = TextView(this@MainActivity).apply {
                text = "AETHER native workspace"
                textSize = 11f
                typeface = Typeface.MONOSPACE
                setTextColor(Color.rgb(190, 211, 220))
                setPadding(dp(10), dp(9), dp(10), dp(9))
                setTextIsSelectable(true)
            }
            addView(output, FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT))
        }
        root.addView(consoleScroll, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 0.55f))

        val compilerBar = HorizontalScrollView(this).apply { isHorizontalScrollBarEnabled = false }
        val compilerButtons = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        tool(compilerButtons, "Check") { runCompiler("check") }
        tool(compilerButtons, "Lexer") { runCompiler("lex") }
        tool(compilerButtons, "AST") { runCompiler("parse") }
        tool(compilerButtons, "AIR") { runCompiler("ir") }
        compilerBar.addView(compilerButtons)
        root.addView(compilerBar)

        status = TextView(this).apply {
            text = "STARTING"
            textSize = 9f
            setTextColor(Color.rgb(128, 151, 171))
            setPadding(dp(3), dp(5), dp(3), dp(2))
        }
        root.addView(status)
        setContentView(root)

        editor.addTextChangedListener(object : TextWatcher {
            override fun beforeTextChanged(s: CharSequence?, start: Int, count: Int, after: Int) = Unit

            override fun onTextChanged(s: CharSequence?, start: Int, before: Int, count: Int) {
                updateLineNumbers()
                if (!autoIndenting && count == 1 && s != null && start < s.length && s[start] == '\n') {
                    val lineStart = s.substring(0, start).lastIndexOf('\n') + 1
                    val previousLine = s.substring(lineStart, start)
                    val indent = previousLine.takeWhile { it == ' ' || it == '\t' }
                    val extra = if (previousLine.trimEnd().endsWith(":")) "    " else ""
                    val insertion = indent + extra
                    if (insertion.isNotEmpty()) {
                        autoIndenting = true
                        editor.post {
                            val position = (start + 1).coerceAtMost(editor.length())
                            editor.text.insert(position, insertion)
                            editor.setSelection((position + insertion.length).coerceAtMost(editor.length()))
                            autoIndenting = false
                        }
                    }
                }
            }

            override fun afterTextChanged(s: Editable?) {
                highlightSyntax()
                if (::activeFile.isInitialized) status.text = "EDITING · " + activeFile.name + " • UNSAVED CHANGES"
            }
        })

        editor.setOnKeyListener { _, keyCode, event ->
            if (keyCode == KeyEvent.KEYCODE_TAB && event.action == KeyEvent.ACTION_DOWN) {
                insertAtCursor("    ")
                true
            } else false
        }
    }

    private fun tool(parent: LinearLayout, label: String, action: () -> Unit) {
        val button = TextView(this).apply {
            text = label
            textSize = 10f
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
            setTextColor(Color.rgb(211, 231, 239))
            setPadding(dp(11), dp(9), dp(11), dp(9))
            background = GradientDrawable().apply {
                setColor(Color.rgb(19, 34, 47))
                cornerRadius = dp(8).toFloat()
                setStroke(dp(1), Color.rgb(35, 61, 75))
            }
            isClickable = true
            isFocusable = true
            setOnClickListener { action() }
        }
        val params = LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, dp(38))
        params.setMargins(dp(2), dp(3), dp(2), dp(3))
        parent.addView(button, params)
    }

    private fun updateLineNumbers() {
        if (!::gutter.isInitialized || !::editor.isInitialized) return
        val count = editor.text.count { it == '\n' } + 1
        gutter.text = (1..count).joinToString("\n")
    }

    private fun highlightSyntax() {
        if (!::editor.isInitialized) return
        val text = editor.text as? Spannable ?: return
        text.getSpans(0, text.length, ForegroundColorSpan::class.java).forEach { text.removeSpan(it) }

        fun paint(regex: Regex, color: Int) {
            regex.findAll(text).forEach { match ->
                if (match.range.first <= match.range.last && match.range.last < text.length) {
                    text.setSpan(
                        ForegroundColorSpan(color),
                        match.range.first,
                        match.range.last + 1,
                        Spanned.SPAN_EXCLUSIVE_EXCLUSIVE
                    )
                }
            }
        }

        paint(Regex("\"([^\"\\\\]|\\\\.)*\"|'([^'\\\\]|\\\\.)*'"), Color.rgb(190, 220, 150))
        paint(Regex("\\b(fn|let|var|mut|if|else|while|for|in|return|struct|enum|trait|impl|pub|use|match|true|false|as|break|continue)\\b"), Color.rgb(105, 178, 255))
        paint(Regex("\\b(i8|i16|i32|i64|u8|u16|u32|u64|f32|f64|bool|string|void)\\b"), Color.rgb(196, 151, 255))
        paint(Regex("\\b[0-9]+(\\.[0-9]+)?\\b"), Color.rgb(235, 181, 112))
        paint(Regex("//[^\\n]*|#[^\\n]*"), Color.rgb(105, 130, 145))
    }

    private fun insertAtCursor(value: String) {
        val start = editor.selectionStart.coerceAtLeast(0)
        val end = editor.selectionEnd.coerceAtLeast(start)
        editor.text.replace(start, end, value)
        editor.setSelection(start + value.length)
        editor.requestFocus()
    }

    private fun toggleLineComment() {
        val start = editor.selectionStart.coerceAtLeast(0)
        val lineStart = editor.text.substring(0, start).lastIndexOf('\n') + 1
        if (editor.text.substring(lineStart).startsWith("#")) editor.text.delete(lineStart, lineStart + 1)
        else editor.text.insert(lineStart, "# ")
    }

    private fun projectFiles(): List<File> =
        currentProject.walkTopDown().filter { it.isFile && it.extension == "ae" }
            .sortedBy { it.relativeTo(currentProject).path }.toList()

    private fun openProject(project: File, saveCurrent: Boolean = true) {
        if (saveCurrent && ::activeFile.isInitialized) saveSource()
        currentProject = project
        currentProject.mkdirs()
        val files = projectFiles()
        activeFile = files.firstOrNull() ?: File(currentProject, "main.ae").also {
            if (!it.exists()) it.writeText(STARTER)
        }
        editor.setText(activeFile.readText())
        editor.setSelection(0)
        projectLabel.text = "PROJECT / " + currentProject.name
        status.text = "OPEN · " + activeFile.relativeTo(currentProject).path
        updateLineNumbers()
        editor.post { highlightSyntax() }
    }

    private fun chooseProject() {
        val projects = projectsRoot.listFiles()?.filter { it.isDirectory }?.sortedBy { it.name } ?: emptyList()
        val names = (projects.map { it.name } + "＋ New project").toTypedArray()
        AlertDialog.Builder(this)
            .setTitle("AETHER projects")
            .setItems(names) { _, index ->
                if (index == projects.size) createProject() else openProject(projects[index])
            }
            .setNegativeButton("Cancel", null)
            .show()
    }

    private fun createProject() {
        val input = EditText(this).apply { hint = "Project name"; setSingleLine(true) }
        AlertDialog.Builder(this)
            .setTitle("Create project")
            .setView(input)
            .setNegativeButton("Cancel", null)
            .setPositiveButton("Create") { _, _ ->
                val name = input.text.toString().trim()
                if (!name.matches(Regex("[A-Za-z0-9_-]{1,40}"))) {
                    toast("Use 1–40 letters, numbers, _ or -")
                    return@setPositiveButton
                }
                val target = File(projectsRoot, name)
                if (target.exists()) {
                    toast("Project already exists")
                    return@setPositiveButton
                }
                saveSource()
                target.mkdirs()
                openProject(target, saveCurrent = false)
            }
            .show()
    }

    private fun chooseFile() {
        val files = projectFiles()
        if (files.isEmpty()) {
            toast("No .ae files in this project")
            return
        }
        val names = files.map { it.relativeTo(currentProject).path }.toTypedArray()
        AlertDialog.Builder(this)
            .setTitle("Project files")
            .setItems(names) { _, index ->
                saveSource()
                activeFile = files[index]
                editor.setText(activeFile.readText())
                editor.setSelection(0)
                status.text = "OPEN · " + names[index]
            }
            .setNegativeButton("Cancel", null)
            .show()
    }

    private fun createFile() {
        val input = EditText(this).apply { hint = "module.ae"; setSingleLine(true) }
        AlertDialog.Builder(this)
            .setTitle("New source file")
            .setView(input)
            .setNegativeButton("Cancel", null)
            .setPositiveButton("Create") { _, _ ->
                var name = input.text.toString().trim()
                if (name.isBlank()) {
                    toast("Enter a file name")
                    return@setPositiveButton
                }
                if (!name.endsWith(".ae")) name += ".ae"
                if (!name.matches(Regex("[A-Za-z0-9_.-]+")) || name == "." || name == "..") {
                    toast("Invalid file name")
                    return@setPositiveButton
                }
                val file = File(currentProject, name)
                if (file.exists()) {
                    toast("File already exists")
                    return@setPositiveButton
                }
                saveSource()
                file.parentFile?.mkdirs()
                file.writeText("")
                activeFile = file
                editor.setText("")
                status.text = "NEW FILE · " + name
            }
            .show()
    }

    private fun saveSource() {
        if (!::activeFile.isInitialized || !::editor.isInitialized) return
        try {
            activeFile.parentFile?.mkdirs()
            activeFile.writeText(editor.text.toString())
            status.text = "SAVED · " + activeFile.name
        } catch (error: Exception) {
            toast("Save failed: " + (error.message ?: error.javaClass.simpleName))
        }
    }

    private fun showFindDialog() {
        val input = EditText(this).apply { hint = "Find text"; setSingleLine(true) }
        AlertDialog.Builder(this)
            .setTitle("Find in file")
            .setView(input)
            .setNegativeButton("Close", null)
            .setPositiveButton("Find next") { _, _ ->
                val query = input.text.toString()
                if (query.isBlank()) return@setPositiveButton
                val source = editor.text.toString()
                var found = source.indexOf(query, searchCursor, ignoreCase = false)
                if (found < 0) found = source.indexOf(query)
                if (found >= 0) {
                    editor.requestFocus()
                    editor.setSelection(found, found + query.length)
                    searchCursor = found + query.length
                } else toast("No match found")
            }
            .show()
    }

    private fun showReplaceDialog() {
        val panel = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(18), dp(6), dp(18), 0)
        }
        val find = EditText(this).apply { hint = "Find"; setSingleLine(true) }
        val replacement = EditText(this).apply { hint = "Replace with"; setSingleLine(true) }
        panel.addView(find)
        panel.addView(replacement)
        AlertDialog.Builder(this)
            .setTitle("Replace in current file")
            .setView(panel)
            .setNegativeButton("Cancel", null)
            .setPositiveButton("Replace all") { _, _ ->
                val needle = find.text.toString()
                if (needle.isEmpty()) return@setPositiveButton
                val source = editor.text.toString()
                val matches = Regex(Regex.escape(needle)).findAll(source).count()
                editor.setText(source.replace(needle, replacement.text.toString()))
                editor.setSelection(0)
                status.text = "REPLACED · " + matches + " matches"
            }
            .show()
    }

    private fun runCompiler(command: String) {
        saveSource()
        if (!nativeAvailable) {
            output.text = "Native compiler unavailable. Editor and project tools remain usable."
            status.text = "COMPILER UNAVAILABLE"
            return
        }
        val source = editor.text.toString()
        status.text = "RUNNING " + command.uppercase() + "…"
        output.text = "AETHER compiler is processing the current buffer…"
        compilerExecutor.execute {
            try {
                val result = nativeProcess(source, command)
                mainHandler.post {
                    output.text = result.ifBlank { "No diagnostics or output." }
                    status.text = "AETHER · " + command.uppercase() + " COMPLETE"
                }
            } catch (error: Throwable) {
                mainHandler.post {
                    output.text = "COMPILER FAILURE\n" + error.javaClass.simpleName + ": " + (error.message ?: "No details")
                    status.text = "COMPILER ERROR"
                }
            }
        }
    }

    private fun importSource() {
        val intent = Intent(Intent.ACTION_OPEN_DOCUMENT).apply {
            addCategory(Intent.CATEGORY_OPENABLE)
            type = "*/*"
        }
        try {
            startActivityForResult(intent, REQUEST_IMPORT)
        } catch (_: Exception) {
            toast("No file picker is available")
        }
    }

    private fun exportSource() {
        pendingExport = editor.text.toString()
        val intent = Intent(Intent.ACTION_CREATE_DOCUMENT).apply {
            addCategory(Intent.CATEGORY_OPENABLE)
            type = "text/plain"
            putExtra(Intent.EXTRA_TITLE, activeFile.name)
        }
        try {
            startActivityForResult(intent, REQUEST_EXPORT)
        } catch (_: Exception) {
            toast("No file picker is available")
        }
    }

    @Deprecated("Legacy result callback retained for Android API 24 compatibility")
    override fun onActivityResult(requestCode: Int, resultCode: Int, data: Intent?) {
        super.onActivityResult(requestCode, resultCode, data)
        if (resultCode != RESULT_OK || data?.data == null) return
        val uri = data.data!!
        try {
            when (requestCode) {
                REQUEST_IMPORT -> {
                    val content = contentResolver.openInputStream(uri)?.bufferedReader()?.use { it.readText() }
                        ?: throw IllegalStateException("Could not read selected file")
                    editor.setText(content)
                    editor.setSelection(0)
                    status.text = "IMPORTED · UNSAVED"
                }
                REQUEST_EXPORT -> {
                    contentResolver.openOutputStream(uri)?.bufferedWriter()?.use { it.write(pendingExport) }
                        ?: throw IllegalStateException("Could not write selected file")
                    toast("Source exported")
                }
            }
        } catch (error: Exception) {
            toast("File operation failed: " + (error.message ?: error.javaClass.simpleName))
        }
    }

    private fun showDiagnostics() {
        val report = File(filesDir, "last-crash.txt")
        if (!report.exists()) {
            AlertDialog.Builder(this)
                .setTitle("AETHER diagnostics")
                .setMessage("No previous fatal crash was recorded.\nAndroid: " + android.os.Build.VERSION.RELEASE +
                    "\nDevice: " + android.os.Build.MANUFACTURER + " " + android.os.Build.MODEL +
                    "\nNative compiler loaded: " + nativeAvailable)
                .setPositiveButton("OK", null)
                .show()
            return
        }
        val scroll = ScrollView(this)
        val text = TextView(this).apply {
            setTextColor(Color.rgb(220, 231, 242))
            typeface = Typeface.MONOSPACE
            textSize = 10f
            setPadding(dp(12), dp(12), dp(12), dp(12))
            text = report.readText()
        }
        scroll.addView(text)
        AlertDialog.Builder(this)
            .setTitle("Last crash report")
            .setView(scroll)
            .setNeutralButton("Share") { _, _ ->
                val send = Intent(Intent.ACTION_SEND).apply {
                    type = "text/plain"
                    putExtra(Intent.EXTRA_TEXT, report.readText())
                }
                startActivity(Intent.createChooser(send, "Share AETHER crash report"))
            }
            .setNegativeButton("Clear") { _, _ ->
                report.delete()
                toast("Crash report cleared")
            }
            .setPositiveButton("Close", null)
            .show()
    }

    private fun openReleases() {
        try {
            startActivity(Intent(Intent.ACTION_VIEW, Uri.parse("https://github.com/worldnewsportal/AETHER/releases")))
        } catch (_: Exception) {
            toast("Could not open releases page")
        }
    }

    private fun toast(message: String) = Toast.makeText(this, message, Toast.LENGTH_LONG).show()

    override fun onPause() {
        if (::editor.isInitialized && ::activeFile.isInitialized) saveSource()
        super.onPause()
    }

    override fun onDestroy() {
        compilerExecutor.shutdown()
        super.onDestroy()
    }

    companion object {
        private const val REQUEST_IMPORT = 4101
        private const val REQUEST_EXPORT = 4102
        private const val STARTER = "# AETHER source file\nfn main():\n    let greeting = \"Hello from AETHER\"\n    let answer = 42\n    if answer >= 40:\n        print(greeting)\n"
    }
}
