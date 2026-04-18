import socket, time, flatbuffers
import sys, os

sys.path.append(os.path.join(os.path.dirname(__file__), '..'))
import HFT.Tick as Tick

def main():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind(("127.0.0.1", 12345))
    print("Python Baseline Listening...")
    
    count = 0
    lats = []
    try:
        while True:
            data, _ = sock.recvfrom(1024)
            t0 = time.time_ns()
            tick = Tick.Tick.GetRootAsTick(data, 0)
            _ = tick.Symbol() # Trigger parse
            t1 = time.time_ns()
            lats.append(t1 - t0)
            count += 1
            if count % 1000 == 0:
                print(f"Avg Latency: {sum(lats[-1000:])/1000:.0f} ns")
    except KeyboardInterrupt:
        pass

if __name__ == "__main__":
    main()
