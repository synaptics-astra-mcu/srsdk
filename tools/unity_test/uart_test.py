import serial
import time
import argparse
import sys

# --- Configuration ---
BAUD_RATES = [230400, 3000000, 3150000, 115200]
SERIAL_TIMEOUT = 2  # seconds
ECHO_DELAY = 2      # seconds between sending each packet
PRE_NONBLOCKING_DELAY = 0.5  # Delay before packet 9
EXTRA_PACKET_SIZE = 1892
NUM_EXTRA_PACKETS = 2
extra_packets = []

PACKET_SIZES = [
    1, 3, 3, 3, 10, 10, 10,
    1, 3, 3, 3, 10, 10, 10
]

def ascii_only_bytes(data):
    return ''.join(chr(b) for b in data if 32 <= b <= 126).encode('ascii')

def format_ascii(data):
    try:
        return data.decode('ascii', errors='backslashreplace')
    except:
        return repr(data)

def format_hex(data):
    return ' '.join(f"0x{b:02x}" for b in data)

def read_exact_bytes(ser, expected_size):
    buffer = b''
    start_time = time.time()
    while len(buffer) < expected_size:
        if ser.in_waiting > 0:
            byte = ser.read(1)
            if byte:
                buffer += byte
        else:
            time.sleep(0.001)
        if time.time() - start_time > SERIAL_TIMEOUT:
            break
    return buffer

def read_cleaned_bytes_exclude_nulls(ser, target_non_null_bytes):
    buffer = b''
    skipped_nulls = 0
    start_time = time.time()
    while len(buffer) < target_non_null_bytes:
        if ser.in_waiting > 0:
            byte = ser.read(1)
            if byte == b'\x00':
                skipped_nulls += 1
                continue
            buffer += byte
        else:
            time.sleep(0.001)
        if time.time() - start_time > SERIAL_TIMEOUT:
            break
    return buffer

def run_test_at_baud(COM_PORT, baud_rate):
    extra_packets = []
    print(f"\n========== Testing at {baud_rate} baud ==========")

    try:
        with serial.Serial(COM_PORT, baud_rate, timeout=SERIAL_TIMEOUT) as ser:
            print(f"Connected to {COM_PORT} at {baud_rate}. Listening for data...")

            while True:
                received_data_store = []
                sequence_complete = True

                print(f"\nWaiting for new sequence of {len(PACKET_SIZES)} packets...")

                for i, size in enumerate(PACKET_SIZES):
                    if i == 7:
                        print(f"\nDelaying for {PRE_NONBLOCKING_DELAY} seconds before reading non-blocking TX data...")
                        time.sleep(PRE_NONBLOCKING_DELAY)

                    if i < 7:
                        # Blocking read with 0x00 filtering and retry
                        while True:
                            packet_data_raw = read_exact_bytes(ser, size)
                            if len(packet_data_raw) < size:
                                print(f"Timeout at packet {i+1}: Expected {size}, got {len(packet_data_raw)}. Restarting sequence.")
                                sequence_complete = False
                                break

                            packet_data = packet_data_raw.replace(b'\x00', b'')

                            if len(packet_data) == 0:
                                print(f"  Ignored all-null Packet {i+1}, retrying...")
                                continue  # Retry reading this packet

                            received_data_store.append(packet_data)
                            print(f"  Packet {i+1} RAW: {format_hex(packet_data_raw)} (length: {len(packet_data_raw)})")
                            print(f"  Packet {i+1} (data): {format_ascii(packet_data)} (length: {len(packet_data)})")
                            break  # Exit retry loop
                        if not sequence_complete:
                            break  # Exit outer packet loop if timeout
                    else:
                        # Non-blocking cleaned read
                        packet_data = read_cleaned_bytes_exclude_nulls(ser, size)
                        if len(packet_data) < size:
                            sequence_complete = False
                            break
                        received_data_store.append(packet_data)
                        print(f"  Packet {i+1} HEX: {format_hex(packet_data)}")

                if sequence_complete:
                    for i in range(7):
                        ref_cleaned = received_data_store[i]
                        check_cleaned = received_data_store[i + 7]
                        # Uncomment to compare packets:
                        # if ref_cleaned == check_cleaned:
                        #     print(f"  MATCH: Packet {i+1} == Packet {i+8}")
                        # else:
                        #     print(f"  MISMATCH: Packet {i+1} != Packet {i+8}")

                    time.sleep(1)

                    print(f"\nSending echo: ")
                    try:
                        for i, pkt in enumerate(received_data_store):
                            time.sleep(ECHO_DELAY)
                            ascii_pkt = ascii_only_bytes(pkt)
                            ser.write(ascii_pkt)
                            printable = ascii_pkt.decode('ascii', errors='ignore')
                            print(f"  Sent packet {i+1}: {printable} (length: {len(ascii_pkt)})")
                        print("All packets sent.\n")

                        print(f"Waiting for {NUM_EXTRA_PACKETS} more packets of {EXTRA_PACKET_SIZE} bytes each...")
                        for i in range(NUM_EXTRA_PACKETS):
                            extra_data = read_cleaned_bytes_exclude_nulls(ser, EXTRA_PACKET_SIZE)
                            if len(extra_data) < EXTRA_PACKET_SIZE:
                                print(f"  Timeout or incomplete read on extra packet {i+1}: received {len(extra_data)} non-null bytes.")
                                break
                            extra_packets.append(extra_data)
                            print(f"  Extra Packet {i+1} (length: {len(extra_data)})")
                            print(f"  Extra Packet {i+1} HEX: {format_hex(extra_data)}")

                        for i, pkt in enumerate(extra_packets):
                            time.sleep(ECHO_DELAY)
                            ascii_pkt = ascii_only_bytes(pkt)
                            ser.write(ascii_pkt)
                            printable = ascii_pkt.decode('ascii', errors='ignore')
                            print(f"  Echoed Extra Packet {i+1}: {printable} (length: {len(ascii_pkt)})")

                        print("Finished processing extra packets.")
                        return

                    except serial.SerialException as e:
                        print(f"Error during sending: {e}")
                        return

    except serial.SerialException as e:
        print(f"Serial error: {e}")
    except KeyboardInterrupt:
        print("Terminated by user.")
        sys.exit(0)

def main():
    parser = argparse.ArgumentParser(description="UART Unity Test")
    parser.add_argument('--port', '-p', required=True, help="COM port name (e.g., COM26 or /dev/ttyUSB0)")
    args = parser.parse_args()
    com_port = args.port

    for baud in BAUD_RATES:
        run_test_at_baud(com_port, baud)
        print(f"\nFinished test at {baud} baud.\n")
        print("=" * 50)

if __name__ == "__main__":
    main()
