# C-BufSend: Socket-Based Buffered File Transfer 🤖📦

**C-BufSend** is a low-level networking project implemented in **C**. It demonstrates how to establish a client-server connection using sockets to exchange data through a controlled buffer. Originally developed as part of a Systems Programming lab, this project focuses on the reliability of data transmission between two independent executions.

## 🖼️ The Official Test Subject
Every great engineering feat needs a test subject. For this project, our "hello world" of file transfers was this specific image of **Wall-E**. If you managed to receive this robot intact on the client side, the buffer was working perfectly.

<p align="center">
  <img src="walle.jpg" width="300" alt="Wall-E Test Subject">
  <br>
  <em>"The legendary file we swapped back and forth to test the connection."</em>
</p>

## ⚙️ How it Works
The system follows a classic **Client-Server architecture** using TCP sockets:
1.  **Server**: Opens a port and waits for an incoming connection. It handles the reading/writing of the file into the stream.
2.  **Client**: Connects to the server's IP/Port and prepares the buffer to receive or send the data chunks.
3.  **Buffering**: Data is not sent all at once; it is fragmented into buffers to ensure memory efficiency and prevent data loss during transmission.

## 📁 Project Structure

* **`/code`**: The heart of the project.
    * `echo_server.c`: The server-side logic that manages the connection and data stream.
    * `echo_client.c`: The client-side logic to initiate communication.
    * `server.bat` & `cliente.bat`: Automated scripts to compile and run both sides quickly on Windows environments.
* **`Memorias_EPD7.pdf`**: Detailed technical documentation and memory analysis of the implementation.
* **`walle.jpg`**: Our beloved mascot and test file.

## 🛠️ Tech Stack & Requirements
* **Language**: C
* **API**: POSIX Sockets / Winsock (depending on the environment).
* **Compiler**: GCC / MinGW.
* **Scripts**: Batch (.bat) for execution automation.

## 🚀 Execution
To run the project, you can use the provided batch files:
1.  Run `server.bat` to start the listener.
2.  Run `cliente.bat` in a separate terminal to initiate the transfer.

## 👤 Author
* **Luis Carmona** - [eLeCe2611](https://github.com/eLeCe2611)

---
*Developed for academic purposes to explore low-level network communication and buffer management.*
