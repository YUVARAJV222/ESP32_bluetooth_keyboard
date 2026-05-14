#include <WiFi.h>
#include <WebServer.h>
#include <HijelHID_BLEKeyboard.h>

HijelHID_BLEKeyboard bleKeyboard("ESP32 TypePad", "ESP32", 100);
WebServer server(80);

// HTML page
```cpp
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>ESP32 TypePad</title>

<style>
*{
    margin:0;
    padding:0;
    box-sizing:border-box;
}

body{
    font-family:Arial, sans-serif;
    background:linear-gradient(135deg,#0f172a,#1e293b);
    color:white;
    min-height:100vh;
    display:flex;
    justify-content:center;
    align-items:center;
    padding:20px;
}

.container{
    width:100%;
    max-width:700px;
    background:rgba(255,255,255,0.08);
    backdrop-filter:blur(10px);
    border-radius:20px;
    padding:25px;
    box-shadow:0 8px 25px rgba(0,0,0,0.3);
}

h1{
    text-align:center;
    margin-bottom:10px;
    font-size:32px;
}

.subtitle{
    text-align:center;
    color:#cbd5e1;
    margin-bottom:25px;
}

textarea{
    width:100%;
    height:250px;
    border:none;
    outline:none;
    resize:none;
    border-radius:15px;
    padding:15px;
    font-size:16px;
    background:#f8fafc;
    color:#111827;
    box-shadow:inset 0 2px 5px rgba(0,0,0,0.1);
}

.controls{
    display:flex;
    gap:12px;
    margin-top:18px;
    flex-wrap:wrap;
}

button{
    flex:1;
    min-width:120px;
    border:none;
    border-radius:12px;
    padding:14px;
    font-size:16px;
    font-weight:bold;
    cursor:pointer;
    transition:0.3s;
}

.sendBtn{
    background:#22c55e;
    color:white;
}

.sendBtn:hover{
    background:#16a34a;
    transform:translateY(-2px);
}

.clearBtn{
    background:#ef4444;
    color:white;
}

.clearBtn:hover{
    background:#dc2626;
    transform:translateY(-2px);
}

.copyBtn{
    background:#3b82f6;
    color:white;
}

.copyBtn:hover{
    background:#2563eb;
    transform:translateY(-2px);
}

.status{
    margin-top:15px;
    text-align:center;
    font-size:15px;
    color:#93c5fd;
}

.footer{
    text-align:center;
    margin-top:20px;
    color:#94a3b8;
    font-size:13px;
}
</style>
</head>

<body>

<div class="container">

    <h1>ESP32 TypePad</h1>
    <p class="subtitle">Wireless Text Sender for ESP32</p>

    <textarea id="text" placeholder="Type or paste your text here..."></textarea>

    <div class="controls">
        <button class="sendBtn" onclick="sendText()">Send</button>
        <button class="clearBtn" onclick="clearText()">Clear</button>
        <button class="copyBtn" onclick="copyText()">Copy</button>
    </div>

    <div class="status" id="status">
        Ready to send...
    </div>

    <div class="footer">
        ESP32 Web Interface
    </div>

</div>

<script>

function sendText() {

    let data = document.getElementById("text").value;

    if(data.trim() === ""){
        updateStatus("Textbox is empty!");
        return;
    }

    fetch("/type", {
        method: "POST",
        headers: {
            "Content-Type": "text/plain"
        },
        body: data
    })
    .then(response => {
        updateStatus("Text sent successfully!");
    })
    .catch(error => {
        updateStatus("Failed to send text!");
    });
}

function clearText(){
    document.getElementById("text").value = "";
    updateStatus("Textbox cleared.");
}

function copyText(){

    let textArea = document.getElementById("text");

    textArea.select();
    textArea.setSelectionRange(0, 99999);

    navigator.clipboard.writeText(textArea.value);

    updateStatus("Text copied!");
}

function updateStatus(message){
    document.getElementById("status").innerText = message;
}

</script>

</body>
</html>
)rawliteral";
```


// Handle root
void handleRoot() {
  server.send(30, "text/html", htmlPage);
}

// Handle typing request
void handleType() {
  if (!bleKeyboard.isConnected()) {
    server.send(200, "text/plain", "BLE not connected");
    return;
  }

  String text = server.arg("plain");

  // OPTIONAL: clear existing text (Ctrl+A + Delete)
 

  // FAST typing (near paste)
  bleKeyboard.print(text);

  // Optional Enter
  // bleKeyboard.write(KEY_RETURN);

  server.send(30, "text/plain", "Typed");
}

void setup() {
  Serial.begin(115200);

  // Start BLE Keyboard
  bleKeyboard.begin();

  // Start WiFi AP
  WiFi.softAP("autotype", "autotype");
  Serial.println("WiFi started");
  Serial.println(WiFi.softAPIP());

  // Web routes
  server.on("/", handleRoot);
  server.on("/type", HTTP_POST, handleType);

  server.begin();
}

void loop() {
  server.handleClient();
}