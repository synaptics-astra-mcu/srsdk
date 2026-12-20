# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

import serial
import sys
import getopt

def main():
    port = None
    baud_rate = None
    message_to_send = None

    try:
        # Define command-line options: h (help), c (COM port), b (baud rate), m (message)
        opts, args = getopt.getopt(sys.argv[1:], "hc:b:m:", ["help", "port=", "baud=", "message="])
    except getopt.GetoptError:
        print("Error: Invalid arguments. Use -h for help.")
        sys.exit(2)

    for opt, arg in opts:
        if opt in ("-h", "--help"):
            print("Usage: python serial_sender.py -c <COM_PORT> -b <BAUD_RATE> -m <MESSAGE>")
            print("Options:")
            print("  -c, --port    Specify the serial port (e.g., COM4 or /dev/ttyUSB0)")
            print("  -b, --baud    Specify the baud rate (e.g., 9600, 115200, 230400)")
            print("  -m, --message Message string to send over serial (e.g., 'Hello world!')")
            sys.exit()
        elif opt in ("-c", "--port"):
            port = arg
        elif opt in ("-b", "--baud"):
            try:
                baud_rate = int(arg)
            except ValueError:
                print("Error: Baud rate must be an integer.")
                sys.exit(2)
        elif opt in ("-m", "--message"):
            message_to_send = arg

    # Validate required arguments
    if not all([port, baud_rate, message_to_send]):
        print("Error: All arguments (-c <COM_PORT>, -b <BAUD_RATE>, -m <MESSAGE>) are required.")
        print("Use -h for help.")
        sys.exit(2)

    try:
        # Open the serial port
        # Use 'with' statement for proper resource management (ensures port is closed)
        with serial.Serial(port, baud_rate, timeout=1) as ser:
            print(f"Connected to {port} at {baud_rate} baud.")

            # Encode the message to bytes before sending, append \r\n for line ending
            # Adjust line ending based on your device's expectation (\n, \r, or \r\n)
            message_bytes = (message_to_send + "\r\n").encode('utf-8')
            ser.write(message_bytes)
            print(f"Sent: '{message_to_send}'")

            # Read the response (adjust byte count as needed)
            # You might need a loop here if the response is longer or comes in chunks
            response = ser.read(100)
            if response:
                print("Response:", response.decode('utf-8', errors='ignore').strip())
            else:
                print("No response received within timeout.")

    except serial.SerialException as e:
        print(f"Error: Could not open or communicate with serial port '{port}'.")
        print(f"Details: {e}")
    except Exception as e:
        print(f"An unexpected error occurred: {e}")

if __name__ == "__main__":
    main()