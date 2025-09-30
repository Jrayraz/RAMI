from flask import Flask, Response, send_from_directory
from metrics_endpoint import get_metrics
import os

# Correctly determine the web_ui path relative to the server.py file
web_ui_path = os.path.join(os.path.dirname(__file__), '..', 'web_ui')
app = Flask(__name__, static_folder=web_ui_path)


@app.route('/')
def index():
    return send_from_directory(app.static_folder, 'index.html')


@app.route('/<path:filename>')
def static_files(filename):
    return send_from_directory(app.static_folder, filename)

@app.route("/api/metrics")
def metrics():
    return Response(get_metrics(), mimetype="text/plain")

if __name__ == "__main__":
    app.run(port=8081)
