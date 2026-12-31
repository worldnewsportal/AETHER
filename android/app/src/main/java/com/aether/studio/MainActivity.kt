package com.aether.studio
import android.app.Activity
import android.content.ActivityNotFoundException
import android.content.Intent
import android.graphics.Color
import android.graphics.Typeface
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import org.json.JSONObject
import java.net.HttpURLConnection
import java.net.URL
import android.view.Gravity
import android.view.ViewGroup
import android.widget.*
import java.io.File

class MainActivity : Activity() {
 private lateinit var editor: EditText
 private lateinit var output: TextView
 private lateinit var status: TextView
 private val projectDirectory by lazy { File(filesDir,"AETHER/projects/default").apply { mkdirs() } }
 private lateinit var activeSourceFile: File
 private var nativeAvailable=false
 external fun nativeProcess(source:String,command:String):String
 override fun onCreate(savedInstanceState:Bundle?) {
  super.onCreate(savedInstanceState)
  buildNativeStudio()
  try {
   System.loadLibrary("aether_android")
   nativeAvailable=true
   status.text="NATIVE COMPILER LOADED · ANDROID"
   output.text="Compiler library loaded. Choose Check, Lexer, AST or AIR."
  } catch(error:LinkageError) {
   nativeAvailable=false
   status.text="COMPILER LIBRARY UNAVAILABLE"
   output.text="AETHER could not load its native compiler library.\\n\\n"+error.javaClass.simpleName+": "+(error.message ?: "No details")+
    "\\n\\nThis diagnostic is saved in the app screen so the application can still open."
  }
  try {
   activeSourceFile=File(projectDirectory,"main.ae")
   if(!activeSourceFile.exists()) activeSourceFile.writeText(STARTER)
   editor.setText(activeSourceFile.readText())
  } catch(error:Exception) {
   status.text="PROJECT INITIALIZATION FAILED"
   output.text="Could not create or read the default project.\\n"+error.javaClass.simpleName+": "+(error.message ?: "No details")
  }
 }
 private fun buildNativeStudio() {
  val root=LinearLayout(this).apply { orientation=LinearLayout.VERTICAL;setBackgroundColor(Color.rgb(8,13,22));setPadding(12,10,12,10) }
  val header=TextView(this).apply { text="AETHER  /  NATIVE STUDIO";textSize=18f;typeface=Typeface.DEFAULT_BOLD;setTextColor(Color.rgb(131,228,223));setPadding(4,8,4,12) }
  status=TextView(this).apply { textSize=10f;setTextColor(Color.rgb(128,151,171));setPadding(4,0,4,10) }
  val actions=HorizontalScrollView(this).apply { isHorizontalScrollBarEnabled=false }
  val buttons=LinearLayout(this).apply { orientation=LinearLayout.HORIZONTAL;gravity=Gravity.CENTER_VERTICAL }
  addAction(buttons,"Check"){compile("check")};addAction(buttons,"Lexer"){compile("lex")};addAction(buttons,"AST"){compile("parse")};addAction(buttons,"AIR"){compile("ir")};addAction(buttons,"Files"){chooseFile()};addAction(buttons,"New"){createFile()};addAction(buttons,"Save"){saveSource()};addAction(buttons,"Updates"){checkForUpdates()};addAction(buttons,"Termux"){openTermux()}
  actions.addView(buttons)
  editor=EditText(this).apply { gravity=Gravity.TOP or Gravity.START;textSize=13f;typeface=Typeface.MONOSPACE;setTextColor(Color.rgb(220,231,242));setHintTextColor(Color.rgb(104,122,142));hint="Write AETHER source code…";setPadding(12,12,12,12);setBackgroundColor(Color.rgb(13,21,31));minLines=12;isVerticalScrollBarEnabled=true;setHorizontallyScrolling(true) }
  val editScroll=ScrollView(this).apply { isFillViewport=true;addView(editor,ScrollView.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.WRAP_CONTENT)) }
  val label=TextView(this).apply { text="COMPILER OUTPUT";textSize=10f;typeface=Typeface.DEFAULT_BOLD;setTextColor(Color.rgb(131,228,223));setPadding(4,12,4,6) }
  output=TextView(this).apply { textSize=11f;typeface=Typeface.MONOSPACE;setTextColor(Color.rgb(190,211,220));setPadding(10,10,10,10);setBackgroundColor(Color.rgb(5,10,16));textIsSelectable=true }
  val outScroll=ScrollView(this).apply { addView(output,ScrollView.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.WRAP_CONTENT)) }
  root.addView(header);root.addView(status);root.addView(actions,LinearLayout.LayoutParams(-1,-2))
  root.addView(editScroll,LinearLayout.LayoutParams(-1,0,1.4f));root.addView(label);root.addView(outScroll,LinearLayout.LayoutParams(-1,0,0.8f));setContentView(root)
 }
 private fun addAction(parent:LinearLayout,label:String,action:()->Unit) {
  val b=Button(this).apply { text=label;textSize=10f;setOnClickListener{action()} }
  parent.addView(b,LinearLayout.LayoutParams(-2,-2))
 }
 private fun compile(command:String) {
  if(!nativeAvailable) {
   output.text="Compilation is unavailable because libaether_android could not be loaded.\\nRebuild and install the latest APK, then share this diagnostic with the developer."
   status.text="NATIVE COMPILER NOT LOADED"
   return
  }
  try {
   output.text=nativeProcess(editor.text.toString(),command)
   status.text="AETHER · "+command.uppercase()+" FINISHED"
  } catch(error:LinkageError) {
   output.text="Native compiler link error: "+(error.message ?: error.javaClass.simpleName)
   status.text="NATIVE LINK ERROR"
  } catch(error:Exception) {
   output.text="Compiler error: "+(error.message ?: error.javaClass.simpleName)
   status.text="COMPILER ERROR"
  }
 }
 private fun saveSource() {
  try { activeSourceFile.writeText(editor.text.toString());status.text="SAVED · "+activeSourceFile.name;Toast.makeText(this,"Saved "+activeSourceFile.name,Toast.LENGTH_SHORT).show() }
  catch(error:Exception) { Toast.makeText(this,"Save failed: "+error.message,Toast.LENGTH_LONG).show() }
 }
 private fun chooseFile() {
  val files=projectDirectory.listFiles()?.filter { it.isFile && it.extension=="ae" }?.sortedBy { it.name } ?: emptyList()
  if(files.isEmpty()) {
   Toast.makeText(this,"No AETHER source files in this project",Toast.LENGTH_SHORT).show()
   return
  }
  val names=files.map { it.name }.toTypedArray()
  android.app.AlertDialog.Builder(this)
   .setTitle("Project files")
   .setSingleChoiceItems(names,files.indexOf(activeSourceFile)) { dialog,index ->
    try {
     saveSource()
     activeSourceFile=files[index]
     editor.setText(activeSourceFile.readText())
     status.text="OPEN · "+activeSourceFile.name
     output.text="Opened "+activeSourceFile.name
     dialog.dismiss()
    } catch(error:Exception) {
     Toast.makeText(this,"Open failed: "+error.message,Toast.LENGTH_LONG).show()
    }
   }
   .setNegativeButton("Close",null)
   .show()
 }
 private fun createFile() {
  val field=EditText(this).apply { hint="example.ae"; setSingleLine(true) }
  android.app.AlertDialog.Builder(this)
   .setTitle("New AETHER source file")
   .setView(field)
   .setNegativeButton("Cancel",null)
   .setPositiveButton("Create") { _,_ ->
    val raw=field.text.toString().trim()
    val name=if(raw.endsWith(".ae")) raw else "$raw.ae"
    if(!name.matches(Regex("[A-Za-z0-9_.-]+")) || name=="." || name=="..") {
     Toast.makeText(this,"Use a simple file name with letters, numbers, . _ or -",Toast.LENGTH_LONG).show()
     return@setPositiveButton
    }
    val target=File(projectDirectory,name)
    if(target.exists()) {
     Toast.makeText(this,"That file already exists",Toast.LENGTH_SHORT).show()
     return@setPositiveButton
    }
    try {
     saveSource()
     target.writeText("")
     activeSourceFile=target
     editor.setText("")
     status.text="NEW FILE · "+name
     output.text="Created "+name
    } catch(error:Exception) {
     Toast.makeText(this,"Create failed: "+error.message,Toast.LENGTH_LONG).show()
    }
   }
   .show()
 }
 private fun checkForUpdates() {
  status.text="CHECKING GITHUB RELEASES…"
  Thread {
   var connection:HttpURLConnection?=null
   try {
    connection=(URL("https://api.github.com/repos/worldnewsportal/AETHER/releases/latest").openConnection() as HttpURLConnection).apply {
     requestMethod="GET"; connectTimeout=10000; readTimeout=10000
     setRequestProperty("Accept","application/vnd.github+json")
     setRequestProperty("X-GitHub-Api-Version","2022-11-28")
    }
    if(connection.responseCode !in 200..299) throw IllegalStateException("No published release found (HTTP "+connection.responseCode+")")
    val release=JSONObject(connection.inputStream.bufferedReader().use { it.readText() })
    val tag=release.optString("tag_name","")
    val page=release.optString("html_url","https://github.com/worldnewsportal/AETHER/releases")
    val installed=packageManager.getPackageInfo(packageName,0).versionName ?: "unknown"
    Handler(Looper.getMainLooper()).post {
     status.text="GITHUB RELEASE · "+tag
     if(tag.isBlank() || tag=="v"+installed || tag==installed) {
      Toast.makeText(this,"AETHER Studio is up to date ("+installed+")",Toast.LENGTH_LONG).show()
     } else {
      android.app.AlertDialog.Builder(this).setTitle("AETHER update available")
       .setMessage("Installed: "+installed+"\\nLatest repository release: "+tag+"\\n\\nThe release contains the IDE and compiler built from the AETHER repository.")
       .setNegativeButton("Later",null)
       .setPositiveButton("View update") { _,_ -> startActivity(Intent(Intent.ACTION_VIEW,android.net.Uri.parse(page))) }.show()
     }
    }
   } catch(error:Exception) {
    Handler(Looper.getMainLooper()).post {
     status.text="UPDATE CHECK FAILED"
     Toast.makeText(this,"Could not check GitHub: "+(error.message ?: "network error"),Toast.LENGTH_LONG).show()
    }
   } finally { connection?.disconnect() }
  }.start()
 }
 private fun openTermux() {
  val intent=Intent("com.termux.RUN_COMMAND").apply {
   setClassName("com.termux","com.termux.app.RunCommandService")
   putExtra("com.termux.RUN_COMMAND_PATH","/data/data/com.termux/files/usr/bin/bash")
   putExtra("com.termux.RUN_COMMAND_ARGUMENTS",arrayOf("-lc","cd \"\$HOME/AETHER\" 2>/dev/null || cd \"\$HOME\"; exec bash"))
   putExtra("com.termux.RUN_COMMAND_WORKDIR","/data/data/com.termux/files/home")
   putExtra("com.termux.RUN_COMMAND_COMMAND_LABEL","AETHER interactive shell")
  }
  try { startService(intent);Toast.makeText(this,"Termux session requested",Toast.LENGTH_SHORT).show() }
  catch(_:ActivityNotFoundException) { termuxHelp() }
  catch(_:SecurityException) { Toast.makeText(this,"Enable allow-external-apps=true in Termux and grant RUN_COMMAND permission.",Toast.LENGTH_LONG).show() }
  catch(_:Exception) { termuxHelp() }
 }
 private fun termuxHelp() {
  Toast.makeText(this,"Install and open Termux, then enable allow-external-apps=true.",Toast.LENGTH_LONG).show()
  try { startActivity(Intent(Intent.ACTION_VIEW,android.net.Uri.parse("https://f-droid.org/packages/com.termux/"))) } catch(_:Exception) {}
 }
 companion object {
  private const val STARTER="# AETHER native Android Studio\nfn main():\n    let greeting = \"Hello from AETHER\"\n    let answer = 42\n    if answer >= 40:\n        print(greeting)\n"
 }
}
