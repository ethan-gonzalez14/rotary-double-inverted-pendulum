import re
import sys
import serial

from PySide6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QGridLayout,
    QPushButton, QLabel, QTextEdit
)
from PySide6.QtCore import Qt, QTimer
from PySide6.QtGui import QTextCursor



PORT = "COM11"
BAUD = 115200

FIELDS = [
    ("Motor Angle", 0, 0),
    ("Motor Velocity", 0, 1),
    ("Pendulum 1 Angle", 1, 0),
    ("Pendulum 1 Velocity", 1, 1),
    ("Pendulum 2 Angle", 2, 0),
    ("Pendulum 2 Velocity", 2, 1),
    ("Commanded Torque", 3, 0, 2),
]


class RDIPWindow(QMainWindow):

    def __init__(self):
        super().__init__()

        self.setWindowTitle("RDIP Control Dashboard")
        self.resize(700, 650)

        self.ser = None

        central = QWidget()
        self.setCentralWidget(central)
        layout = QVBoxLayout(central)

        self.status = QLabel("DISCONNECTED")
        self.status.setStyleSheet("font-size: 20px; font-weight: bold; color: red;")
        layout.addWidget(self.status)

        self.enabled = QLabel("DISABLED")
        self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: red;")
        layout.addWidget(self.enabled)

        self.enable_button = QPushButton("ENABLE")
        self.disable_button = QPushButton("DISABLE")
        layout.addWidget(self.enable_button)
        layout.addWidget(self.disable_button)

        grid = QGridLayout()
        self.value_boxes = {}
        box_style = (
            "background-color: #6b7f94; color: white; border-radius: 10px;"
            "padding: 12px; font-size: 16px; font-weight: bold;"
        )
        for name, row, col, *colspan in FIELDS:
            box = QLabel(f"{name}\n0.0")
            box.setAlignment(Qt.AlignCenter)
            box.setMinimumSize(180, 90)
            box.setStyleSheet(box_style)
            grid.addWidget(box, row, col, 1, colspan[0] if colspan else 1)
            self.value_boxes[name] = box
        layout.addLayout(grid)

        self.logger = QTextEdit()
        self.logger.setReadOnly(True)
        layout.addWidget(self.logger)

        self.enable_button.clicked.connect(self.enable)
        self.disable_button.clicked.connect(self.disable)

        self.timer = QTimer()
        self.timer.timeout.connect(self.receive)
        self.timer.start(50)

    def enable(self):
        if self.ser:
            self.ser.write(b"\nSET_LED_ON\n")
            self.enabled.setText("ENABLED")
            self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: green;")
            

    def disable(self):
        if self.ser:
            self.ser.write(b"\nSET_LED_OFF\n")
            self.enabled.setText("DISABLED")
            self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: red;")

    def receive(self):
        try:
            if self.ser is None:
                self.ser = serial.Serial(PORT, BAUD, timeout=0)
                self.ser.dtr = True
                self.ser.rts = True
                self.status.setText("CONNECTED")
                self.status.setStyleSheet("font-size: 20px; font-weight: bold; color: green;")
                self.enabled.setText("ENABLED")
                self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: green;")

            text = self.ser.read(self.ser.in_waiting).decode(errors="ignore")
        except Exception:
            self.ser = None
            self.status.setText("DISCONNECTED")
            self.status.setStyleSheet("font-size: 20px; font-weight: bold; color: red;")
            self.enabled.setText("DISABLED")
            self.enabled.setStyleSheet("font-size: 20px; font-weight: bold; color: green;")
            return

        if not text:
            return

        self.logger.moveCursor(QTextCursor.End)
        self.logger.insertPlainText(text)
        self.logger.ensureCursorVisible()

        for name, box in self.value_boxes.items():
            matches = re.findall(rf"{name}:\s*(-?\d+(?:\.\d+)?)", text)
            if matches:
                box.setText(f"{name}\n{matches[-1]}")


    def closeEvent(self, event):
        self.disable()
        self.timer.stop()
        if self.ser:
            self.ser.close()
        event.accept()


app = QApplication(sys.argv)
window = RDIPWindow()
window.show()
sys.exit(app.exec())
