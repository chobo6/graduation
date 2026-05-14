
PyQt5와 Arduino 시리얼 통신을 사용한 주차장 관리 프로그램

## 폴더 구조

```text
.
├─ src/
│  └─ park.py
├─ ui/
│  └─ frame.ui
├─ assets/
│  ├─ 자동차.png
│  ├─ 장애인.png
│  └─ 주차장.jpg
├─ arduino/
│  ├─ sketch_may08a/
│  ├─ sketch_may10c/
│  ├─ sketch_may12a/
│  └─ sketch_may15a/
├─ requirements.txt
└─ README.md
```

## 실행 방법

필요한 Python 패키지를 설치합니다.

```bash
pip install -r requirements.txt
```

프로그램을 실행합니다.

```bash
python src/park.py
```

## 참고

현재 Python 코드는 Arduino가 연결된 COM 포트를 사용합니다. 실행 환경에 따라 `src/park.py`의 COM 포트 번호를 수정해야 할 수 있습니다.

Arduino가 연결되어 있지 않으면 프로그램은 자동으로 테스트 데이터를 사용해 실행됩니다.
