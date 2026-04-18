import socket, time, random, requests, flatbuffers
import os, sys

# Path hack for generated flatbuffers
sys.path.append(os.path.join(os.path.dirname(__file__), '..'))

try:
    import HFT.Tick as Tick
    import HFT.Side as Side
except ImportError:
    print("Run: flatc --python flatc_schema.fbs")
    exit(1)

def fetch_binance():
    try:
        r = requests.get("https://api.binance.com/api/v3/aggTrades?symbol=BTCUSDT&limit=100")
        return r.json()
    except:
        return []

def send_burst(sock, trades, addr):
    builder = flatbuffers.Builder(1024)
    for t in trades:
        sym = builder.CreateString("BTCUSDT")
        Tick.Start(builder)
        Tick.AddSymbol(builder, sym)
        Tick.AddPrice(builder, float(t['p']))
        Tick.AddVolume(builder, float(t['q']))
        Tick.AddTimestamp(builder, int(t['T']) * 1000000)
        Tick.AddSide(builder, Side.Side.Ask if t['m'] else Side.Side.Bid)
        pkt = Tick.End(builder)
        builder.Finish(pkt)
        sock.sendto(builder.Output(), addr)

def main():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    addr = ("127.0.0.1", 12345)
    print("Fetching Binance trades and blasting UDP...")
    trades = fetch_binance()
    if not trades: trades = [{'p': '50000', 'q': '1', 'T': '0', 'm': True}] * 100
    
    while True:
        send_burst(sock, trades, addr)
        time.sleep(0.001) # Small gap between bursts

if __name__ == "__main__":
    main()
