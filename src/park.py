import sys
from pathlib import Path
import time
try:
    import serial
except ImportError:
    serial = None
from PyQt5.QtWidgets import *
from PyQt5 import uic
from PyQt5.QtGui import *
from PyQt5.QtCore import *

PROJECT_DIR = Path(__file__).resolve().parent.parent
UI_DIR = PROJECT_DIR / "ui"
ASSET_DIR = PROJECT_DIR / "assets"
SERIAL_PORTS = ["COM9", "COM13", "COM8", "COM12"]
BAUD_RATE = 9600
MOCK_MESSAGES = ["0on", "0off", "1on", "1off", "0don", "0doff"]

#UI파일 연결
#단, UI파일은 Python 코드 파일과 같은 디렉토리에 위치해야한다.
form_class = uic.loadUiType(UI_DIR / "frame.ui")[0]
normal = 10
disa = 2
maxNum = normal + disa
flag = [False] * normal
dflag = [False] * disa

def open_serial_ports():
    if serial is None:
        print("pyserial is not installed. Running with mock data.")
        return []

    serial_ports = []
    for port in SERIAL_PORTS:
        try:
            serial_ports.append(serial.Serial(port, BAUD_RATE, timeout=1))
            print(f"Connected to {port}.")
        except serial.SerialException as error:
            print(f"{port} is not available: {error}")
    return serial_ports

ser = open_serial_ports()

class readdata(QThread):
    msg = pyqtSignal(str)
    def __init__(self, parent) :
        super().__init__(parent)
        self.parent = parent
        
    def run(self):
        while True:
            if not ser:
                for message in MOCK_MESSAGES:
                    self.msg.emit(message)
                    time.sleep(1)
                continue

            for i in range (len(ser)):
                if ser[i].readable():
                    veri = ser[i].readline()
                    self.msg.emit(str(veri))


#화면을 띄우는데 사용되는 Class 선언
class WindowClass(QMainWindow, form_class) :
    def __init__(self) :
        super().__init__()
        self.setupUi(self)
        self.clock()

        self.space_all.setText(str(maxNum))

        self.parkingimg = QPixmap()
        self.parkingimg.load(str(ASSET_DIR / "자동차.png"))
        self.disabledimg = QPixmap()
        self.disabledimg.load(str(ASSET_DIR / "장애인.png"))
        self.setImage()

        rd = readdata(self)
        rd.start()
        rd.msg.connect(self.funcEmit)

    def clock(self):
        self.timer = QTimer(self)
        self.timer.start(1000)
        self.timer.timeout.connect(self.getDateTime)

    def getDateTime(self):
        self.time = QTime.currentTime()
        self.date = QDate.currentDate()
        self.date_lbl.setText(self.date.toString(Qt.DefaultLocaleShortDate))
        self.time_lbl.setText(self.time.toString(Qt.DefaultLocaleLongDate))

    def setImage(self):
        for i in range(normal):
            lbl = self.findChild(QLabel, "imglbl_"+str(i))
            lbl.setPixmap(self.parkingimg)

        for i in range(disa):
            dislbl = self.findChild(QLabel, "dis_imglbl_"+str(i))
            dislbl.setPixmap(self.disabledimg)    

    @pyqtSlot(str)
    def funcEmit(self, data):
        self.data = data #emit을 통해 받은 값을 GUI 객체 변수에 저장
        global normal
        global disa
        global maxNum
        global flag
        self.space_normal.setText(str(normal))
        self.space_disa.setText(str(disa))
        for i in range(normal):
            carin = str(i)+"on"
            carout = str(i)+"off"
            if flag[i] == False:
                if carin in data:
                    normal -= 1
                    self.space_normal.setText(str(normal))
                    frame = self.findChild(QFrame, "frame_"+str(i));
                    txtlbl = self.findChild(QLabel, "textlbl_"+str(i));
                    frame.setStyleSheet("background-color: #ffff00;")
                    txtlbl.setText("주차중")
                    flag[i] = True                           
            if flag[i] == True:
                if carout in data:
                    normal += 1
                    self.space_normal.setText(str(normal))
                    frame = self.findChild(QFrame, "frame_"+str(i));
                    txtlbl = self.findChild(QLabel, "textlbl_"+str(i));
                    frame.setStyleSheet("background: transparent")
                    txtlbl.setText("주차가능")
                    flag[i] = False

        for i in range(disa):
            carin = str(i)+"don"
            carout = str(i)+"doff"
            if dflag[i] == False:
                if carin in data:
                    disa -= 1
                    self.space_disa.setText(str(disa))
                    frame = self.findChild(QFrame, "dis_frame_"+str(i));
                    txtlbl = self.findChild(QLabel, "dis_textlbl_"+str(i));
                    frame.setStyleSheet("background-color: #ffff00;")
                    txtlbl.setText("주차중")
                    dflag[i] = True                           
            if dflag[i] == True:
                if carout in data:
                    disa += 1
                    self.space_disa.setText(str(disa))
                    frame = self.findChild(QFrame, "dis_frame_"+str(i));
                    txtlbl = self.findChild(QLabel, "dis_textlbl_"+str(i));
                    frame.setStyleSheet("background: transparent")
                    txtlbl.setText("주차가능")
                    dflag[i] = False

        if maxNum == 0:
            self.space_full.setStyleSheet("background: red")
        elif maxNum != 0:
            self.space_full.setStyleSheet("background: transparent")

if __name__ == "__main__" :
    app = QApplication(sys.argv)
    myWindow = WindowClass()
    myWindow.show()
    app.exec_()
