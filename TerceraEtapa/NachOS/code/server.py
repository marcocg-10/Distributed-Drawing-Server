import socket
from http.server import HTTPServer, SimpleHTTPRequestHandler

class MyHandler(SimpleHTTPRequestHandler):
  def do_GET(self):
    if self.path == '/ip':
      self.send_response(200)
      self.send_header('Content-type', 'text/html')
      self.end_headers()
      self.wfile.write(f'Your IP address is {self.client_address[0]}'.encode())
    else:
      return SimpleHTTPRequestHandler.do_GET(self)

def main():
  ip_address = "192.168.100.34"
  port = 80
  server = HTTPServer((ip_address, port), MyHandler)
  print(f"Serving on http://{ip_address}:{port}")
  server.serve_forever()

if __name__ == '__main__':
  main()