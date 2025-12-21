from flask import Flask, request, render_template, redirect, url_for, flash, session
from markupsafe import Markup
import os
import secrets
from jinja2 import Template

app = Flask(__name__)
app.secret_key = os.urandom(24)

ROOMS = {}

DEFAULT_ADMIN_MSG = {
    "username": "Dxrie",
    "message": "Do you have what it takes to tackle my challenge? Btw pls solve my pwn challenges",
}


def create_room():
    room_id = secrets.token_urlsafe(8)
    ROOMS[room_id] = [DEFAULT_ADMIN_MSG.copy()]
    return room_id


@app.route("/")
def home():
    return render_template("index.html")


@app.route("/start", methods=["POST"])
def start():
    room_id = create_room()

    return redirect(url_for("chat", room_id=room_id))


@app.route("/chat/<room_id>", methods=["GET", "POST"])
def chat(room_id):
    if room_id not in ROOMS:
        flash("Room not found or expired.")
        return redirect(url_for("home"))

    if request.method == "POST":
        username = request.form.get("username", "guest")[:32]
        message = request.form.get("message", "")[:500]

        try:
            t = Template(message)
            rendered = t.render(username=username)
        except Exception:
            rendered = Markup("<i>Template rendering error</i>")

        ROOMS[room_id].append({"username": username, "message": Markup(rendered)})
        flash("Message posted")
        return redirect(url_for("chat", room_id=room_id))

    return render_template("chat.html", room_id=room_id, messages=ROOMS[room_id])


@app.route("/chat/<room_id>/view")
def view(room_id):
    if room_id not in ROOMS:
        flash("Room not found or expired.")
        return redirect(url_for("home"))

    return render_template("view.html", room_id=room_id, messages=ROOMS[room_id])


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=80, debug=False)
