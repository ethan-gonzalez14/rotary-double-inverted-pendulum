
import sys
import serial

from PySide6.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout, QPushButton, QLabel, QTextEdit)
from PySide6.QtCore import QTimer


PORT = "COM11"
BAUD = 115200


class RDIPWindow(QMainWindow):

    def __init__(self):
        super().__init__()

        self.setWindowTitle("RDIP Control Dashboard")
        self.resize(700, 500)

        self.ser = None
        self.rx_buffer = b""

        # open serial connection
        self.ser = serial.Serial(PORT, BAUD, timeout=0)
        self.ser.dtr = True
        self.ser.rts = True
        self.rx_buffer = b""

        # create interface
        central = QWidget()
        self.setCentralWidget(central)

        layout = QVBoxLayout(central)

        self.status = QLabel("CONNECTED")
        self.status.setStyleSheet("font-size: 20px; font-weight: bold; color: green;")
        layout.addWidget(self.status)

        self.enabled = QLabel("Enabled: FALSE")
        self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: red;")
        layout.addWidget(self.enabled)


        self.enable_button = QPushButton("ENABLE")
        self.disable_button = QPushButton("DISABLE")

        layout.addWidget(self.enable_button)
        layout.addWidget(self.disable_button)

        self.logger = QTextEdit()
        self.logger.setReadOnly(True)
        layout.addWidget(self.logger)

        # Connect button clicks to functions
        self.enable_button.clicked.connect(self.enable)
        self.disable_button.clicked.connect(self.disable)

        # Check serial every 20 ms
        self.timer = QTimer()
        self.timer.timeout.connect(self.receive)
        self.timer.start(50)

    def enable(self):
        self.ser.write(b"\nSET_LED_ON\n")

    def disable(self):
        self.ser.write(b"\nSET_LED_OFF\n")

    def receive(self):

        self.rx_buffer += self.ser.read(self.ser.in_waiting)

        while b"\n" in self.rx_buffer:

            raw, self.rx_buffer = self.rx_buffer.split(b"\n", 1)
            line = raw.decode("utf-8", errors="replace").strip()

            if not line:
                continue

            self.logger.append(line)

            fields = line.split(",")

            if len(fields) == 3 and fields[0] == "FLAG":
                if fields[1] == "ENABLED":
                    self.enabled.setText(
                        f"Enabled: {fields[2] == '1'}"
                    )

    def closeEvent(self, event):
        self.disable()
        self.timer.stop()
        self.ser.close()
        event.accept()


app = QApplication(sys.argv)
window = RDIPWindow()
window.show()
sys.exit(app.exec())
