from http.server import SimpleHTTPRequestHandler, HTTPServer
import subprocess, json

class TripHandler(SimpleHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/api/trips":
            out = subprocess.check_output(["./trip_tracker", "--json"])
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(out)
        else:
            super().do_GET()

    def do_POST(self):
        if self.path == "/api/trips":
            length = int(self.headers["Content-Length"])
            data = json.loads(self.rfile.read(length))
            subprocess.run([
                "./trip_tracker", "--add",
                data["destination"], data["date"], data["highlights"], str(data["rating"])
            ], check=True)
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(b'{"status":"saved"}')

    def do_PUT(self):
        if self.path.startswith("/api/trips/"):
            trip_id = self.path.split("/")[-1]
            length = int(self.headers["Content-Length"])
            data = json.loads(self.rfile.read(length))
            subprocess.run([
                "./trip_tracker", "--edit", trip_id,
                data["destination"], data["date"], data["highlights"], str(data["rating"])
            ], check=True)
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(b'{"status":"updated"}')

    def do_DELETE(self):
        if self.path.startswith("/api/trips/"):
            trip_id = self.path.split("/")[-1]
            subprocess.run(["./trip_tracker", "--delete", trip_id], check=True)
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(b'{"status":"deleted"}')

print("Trip Tracker running at http://localhost:8080")
HTTPServer(("localhost", 8080), TripHandler).serve_forever()
