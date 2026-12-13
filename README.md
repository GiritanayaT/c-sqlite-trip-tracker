# ✈️ Travel Journal & Trip Log (C + SQLite3 + Web UI)

A full-stack personal travel archive built with a **C + SQLite3** storage engine and a responsive HTML/CSS/JS web interface supporting full CRUD operations (Create, Read, Update, Delete).

## 🛠️ Architecture & Tech Stack
* **Database & Core Logic (`main.c`):** Native C (`clang`) using the `sqlite3` C API with parameterized SQL queries (`INSERT`, `SELECT`, `UPDATE`, `DELETE`) and JSON serialization.
* **Local API Bridge (`server.py`):** Lightweight Python HTTP server routing REST endpoints (`GET`, `POST`, `PUT`, `DELETE`) to the compiled C binary.
* **Frontend (`index.html`):** Clean glassmorphism UI with inline SVG scenery and interactive trip cards.

## 🚀 How to Run Locally
1. Clone this repository:
   git clone https://github.com
2. Compile the C + SQLite3 engine and start the local server:
   clang main.c -lsqlite3 -o trip_tracker && python3 server.py
3. Open http://localhost:8080 in your browser (SQLite will automatically initialize a fresh local database on first run).
