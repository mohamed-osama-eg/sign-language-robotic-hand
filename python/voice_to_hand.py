"""Arabic voice commands for the five-servo Arduino robotic hand.

Supports spoken digits 1-3, OPEN, CLOSE, and EXIT. Google Speech Recognition
is used for Arabic speech-to-text, so an internet connection is required.
"""
import argparse
import re
import sys
import time

import serial
from serial.tools import list_ports
import speech_recognition as sr

BAUD_RATE = 9600
LANGUAGE = "ar-EG"
DIGIT_ALIASES = {
    "1": ("1", "١", "واحد", "واحدة", "رقم واحد", "الرقم واحد", "الرقم هو واحد"),
    "2": ("2", "٢", "اتنين", "اثنين", "إثنين", "رقم اتنين", "رقم اثنين", "الرقم اتنين", "الرقم اثنين"),
    "3": ("3", "٣", "تلاتة", "ثلاثة", "رقم تلاتة", "رقم ثلاثة", "الرقم تلاتة", "الرقم ثلاثة"),
}
OPEN_PHRASES = ("افتح", "فتح", "open")
CLOSE_PHRASES = ("اقفل", "اغلق", "إغلاق", "قفل", "close", "صفر", "0", "٠")
EXIT_PHRASES = ("خروج", "انهاء", "إنهاء", "exit", "quit")


def clean_text(text: str) -> str:
    text = text.translate(str.maketrans("٠١٢٣٤٥٦٧٨٩", "0123456789"))
    text = text.replace("أ", "ا").replace("إ", "ا").replace("آ", "ا")
    text = re.sub(r"[،؛,.!?؟:]+", " ", text.lower())
    return " ".join(text.split())


def contains_phrase(text: str, phrase: str) -> bool:
    escaped = re.escape(clean_text(phrase))
    return re.search(rf"(?<!\w){escaped}(?!\w)", text, flags=re.UNICODE) is not None


def command_from_text(text: str) -> str | None:
    normalized = clean_text(text)
    for command, aliases in DIGIT_ALIASES.items():
        if any(contains_phrase(normalized, alias) for alias in aliases):
            return command
    if any(contains_phrase(normalized, phrase) for phrase in OPEN_PHRASES):
        return "OPEN"
    if any(contains_phrase(normalized, phrase) for phrase in CLOSE_PHRASES):
        return "CLOSE"
    if any(contains_phrase(normalized, phrase) for phrase in EXIT_PHRASES):
        return "EXIT"
    return None


def find_port(requested_port: str | None) -> str:
    ports = list(list_ports.comports())
    if requested_port:
        return requested_port
    if not ports:
        raise RuntimeError("No serial ports found. Connect the Arduino Uno and try again.")
    uno_ids = {(0x2341, 0x0043), (0x2341, 0x0001), (0x2A03, 0x0043)}
    for port in ports:
        if (port.vid, port.pid) in uno_ids:
            return port.device
    if len(ports) == 1:
        return ports[0].device
    print("Available serial ports:")
    for index, port in enumerate(ports, start=1):
        print(f"  {index}. {port.device} — {port.description}")
    while True:
        choice = input("Choose the Arduino port number: ").strip()
        if choice.isdigit() and 1 <= int(choice) <= len(ports):
            return ports[int(choice) - 1].device
        print("Invalid choice. Try again.")


def send_command(connection: serial.Serial, command: str) -> None:
    connection.write((command + "\n").encode("ascii"))
    connection.flush()
    deadline = time.monotonic() + 1.5
    while time.monotonic() < deadline:
        response = connection.readline().decode("utf-8", errors="replace").strip()
        if response:
            print(f"Arduino: {response}")
            return
    print("Command sent; no Arduino reply. Check USB, baud rate, and sketch.")


def main() -> int:
    parser = argparse.ArgumentParser(description="Control the robotic hand using Arabic voice commands.")
    parser.add_argument("--port", help="Arduino port, for example COM3 or /dev/ttyACM0")
    parser.add_argument("--list-ports", action="store_true", help="List serial ports and exit")
    args = parser.parse_args()
    if args.list_ports:
        for port in list_ports.comports():
            print(f"{port.device} — {port.description}")
        return 0

    recognizer = sr.Recognizer()
    try:
        port_name = find_port(args.port)
        print(f"Connecting to Arduino on {port_name} at {BAUD_RATE} baud...")
        with serial.Serial(port_name, BAUD_RATE, timeout=0.5, write_timeout=2) as connection:
            time.sleep(2)  # An Uno commonly resets when its serial port opens.
            connection.reset_input_buffer()
            print("Speak: واحد، اتنين، تلاتة، افتح، اقفل. Say خروج to quit.")
            with sr.Microphone() as microphone:
                print("Calibrating microphone noise level...")
                recognizer.adjust_for_ambient_noise(microphone, duration=0.8)
                while True:
                    try:
                        audio = recognizer.listen(microphone, timeout=5, phrase_time_limit=4)
                    except sr.WaitTimeoutError:
                        print("No speech detected; listening again.")
                        continue
                    try:
                        transcript = recognizer.recognize_google(audio, language=LANGUAGE)
                    except sr.UnknownValueError:
                        print("I could not understand that. Please try again.")
                        continue
                    except sr.RequestError as error:
                        print(f"Speech recognition service error: {error}")
                        print("Check your internet connection and try again.")
                        continue
                    print(f"Heard: {transcript}")
                    command = command_from_text(transcript)
                    if command == "EXIT":
                        print("Exiting voice control.")
                        break
                    if command is None:
                        print("Unsupported phrase. Try 1, 2, 3, open, or close.")
                        continue
                    send_command(connection, command)
    except (serial.SerialException, OSError, RuntimeError) as error:
        print(f"Connection/audio setup error: {error}", file=sys.stderr)
        return 1
    except KeyboardInterrupt:
        print("\nStopped by user.")
    except Exception as error:
        print(f"Could not start voice control: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
