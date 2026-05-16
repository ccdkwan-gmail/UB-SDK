import signal
import socket
import os
import sys
import threading
import PyWave
from scapy.all import *
import time

n = len(sys.argv)

host_ip = 0
wav_file = 0

if (n > 1):
    host_ip = sys.argv[1]
if (n > 2):
    wav_file = sys.argv[2]

host_name = socket.gethostname()
port = 60001
client_socket = socket.socket()


def ctrl_c_handler(signum, frame):
    print("\nExiting !")
    client_socket.close()
    exit(1)


def clear_line(n=1):
    LINE_UP = '\033[1A'
    LINE_CLEAR = '\x1b[2K'
    for i in range(n):
        print(LINE_UP, end=LINE_CLEAR)


def tcp_audio():
    count = 0
    socket_address = (host_ip, port)

    if (wav_file):
        wave_path = os.path.join(sys.path[0], wav_file)
        played_file = wav_file
    else:
        random_file = random.choice(os.listdir(
            os.path.join(sys.path[0], "samples")))
        wave_path = os.path.join(sys.path[0], "samples", random_file)
        played_file = random_file

    while True:
        try:
            client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            client_socket.settimeout(5)   # 5 seconds
        except socket.error as e:
            print(" > Error creating socket: %s" % e)
        else:
            try:
                ret = client_socket.connect_ex(socket_address)
            except socket.gaierror as e:
                print(" > Address-related error connecting to server: % s" % e)
            except socket.error as e:
                print(" > Connection error: %s" % e)
            except:
                print(" > Unknown error: %s" % e)
            else:
                if ret != 0:
                    a = 0
                    # print(" > Not Connected")
                else:
                    print(" > Connected")

                    file = open(wave_path, 'rb')
                    file_stats = os.stat(wave_path)
                    file_size_bytes = file_stats.st_size

                    print(" > Playing", played_file, file_size_bytes, "bytes")

                    pwv = PyWave.open(wave_path, 'r')
                    if (pwv.bits_per_sample == 24):
                        CHUNK = 6
                        PAD = 2
                    else:
                        CHUNK = 1440
                        PAD = 0

                    bytes_sent = 0
                    bytes_remn = file_size_bytes

                    # Send header first as is
                    try:
                        data = file.read(80)
                        print(" > Sending", len(data), "bytes")
                        # hexdump(data)
                        client_socket.sendall(data)
                        bytes_sent += 80
                        bytes_remn -= 80
                    except:
                        print(" > Failed")
                    else:
                        try:
                            # Send some silence
                            silence = [9] * 1440
                            client_socket.sendall(bytes(silence))
                        except:
                            print(" > Failed")
                        else:
                            try:
                                # Send the payload (may be padded)
                                while bytes_sent < file_size_bytes:
                                    buffer = bytearray()
                                    # Accumulate around 1400 bytes
                                    while len(buffer) < min(bytes_remn, 1440):
                                        data = bytearray(file.read(CHUNK))
                                        if not data:
                                            break
                                        for i in range(PAD):
                                            data.append(0)
                                        buffer += data
                                        bytes_sent += CHUNK
                                        bytes_remn -= CHUNK

                                    client_socket.sendall(buffer, len(buffer))
                                    clear_line(1)
                                    print(" > Sent", bytes_sent, "bytes", str(
                                        bytes_sent * 100 / file_size_bytes), "%")
                            except:
                                print(" > Failed")
                            else:
                                try:
                                    # Send some silence
                                    client_socket.sendall(bytes(silence))
                                    count += 1
                                    print("Done", count)
                                    if (wav_file):
                                        wave_path = os.path.join(
                                            sys.path[0], wav_file)
                                        played_file = wav_file
                                    else:
                                        random_file = random.choice(os.listdir(
                                            os.path.join(sys.path[0], "samples")))
                                        wave_path = os.path.join(
                                            sys.path[0], "samples", random_file)
                                        played_file = random_file
                                except:
                                    print(" > Failed")
                    pwv.close()
                    file.close()

            client_socket.close()
            time.sleep(0.5)


signal.signal(signal.SIGINT, ctrl_c_handler)
tcp_audio()
# t1 = threading.Thread(target=tcp_audio, args=())
# t1.start()
