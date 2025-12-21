from flask import Flask, render_template, request
import mimetypes
import time
from datetime import datetime

from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.chrome.options import Options


app = Flask(__name__)
app.static_folder = 'static'

@app.after_request
def after_request(response):
    response.headers["Content-Security-Policy"] = "default-src 'self'; script-src 'self' https://cdn.tailwindcss.com; style-src 'self' 'unsafe-inline';"
    return response

@app.route('/')
def home():
    return render_template("index.html")

@app.route('/upload', methods=['GET', 'POST'])
def upload():
    if request.method == 'GET':
        return render_template("upload.html")
    
    files = request.files['file']
    if not files:
        return "No file uploaded", 400
    
    if files.mimetype != 'text/plain':
        return "Only plain text files are allowed", 400
    
    if mimetypes.guess_type(files.filename)[0] != 'text/plain':
        return "File extension does not match MIME type", 400
    
    filename = files.filename[:files.filename.rindex(".")]
    ext = files.filename.split('.')[1]
    
    with open(f'static/{filename}.{ext}', 'wb') as f:
        f.write(files.read())
    
    return f"File uploaded. Access it at /static/{filename}.{ext}"

@app.route('/internal', methods=['GET','POST'])
def internal():
    if request.remote_addr != '127.0.0.1':
        return "Access denied", 403
    
    # if request.method == 'GET':
    #     return render_template('internal.html', ip_address=request.remote_addr, user_agent=request.user_agent.string, timestamp=datetime.now().strftime('%Y-%m-%d %H:%M:%S'), current_year=datetime.now().year)
    
    return render_template('internal.html', ip_address=request.remote_addr, user_agent=request.user_agent.string, timestamp=datetime.now().strftime('%Y-%m-%d %H:%M:%S'), current_year=datetime.now().year, file=request.args.get('file'))
    
    

def run_bot(url):
    options = Options()
    options.add_argument('--headless')
    options.add_argument('--no-sandbox')
    options.add_argument("--ignore-certificate-errors")
    options.add_argument('--disable-dev-shm-usage')
    options.add_argument('--disable-infobars')
    options.add_argument('--disable-background-networking')
    options.add_argument('--disable-default-apps')
    options.add_argument('--disable-extensions')
    options.add_argument('--disable-gpu')
    options.add_argument('--disable-sync')
    options.add_argument('--disable-translate')

    driver = webdriver.Chrome(options=options)
    try:
        print(f"Bot is visiting: {url}")
        driver.get(url)
        time.sleep(10)
        message = 'done.'
    except Exception as e:
        message = f"Error occurred: {e}"
        print(f"Error occurred: {e}")
    finally:
        driver.close()
    return message

@app.route('/report', methods=['GET', 'POST'])
def report():
    if request.method == 'GET':
        return render_template('report.html')
    
    url = request.form['url']
    if not url.startswith("http://127.0.0.1:9999/"):
        return "Url must starts with http://127.0.0.1:9999/", 400
    
    run_bot(url)
    return f"Report submitted! Our bot will visit url shortly."

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=9999)