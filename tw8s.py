import socket

server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
server_address = ('localhost', 12345)
server_socket.bind(server_address)
server_socket.listen(5)
print('TCP Server is waiting for connections...')

while True:
    client_socket, client_address = server_socket.accept()
    print(f'Connected to {client_address}')
    try:
        data = client_socket.recv(1024)
        if data:
            print(f'Received Data: {data.decode()}')
    finally:
        client_socket.close()