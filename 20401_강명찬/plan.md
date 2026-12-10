# plan.md — 올인원(06_All_In_One)에 "내 페이지" 추가하기

> 이 파일은 **AI(Gemini 등)에게 주는 작업 규칙**이다.
> 학생은 이 파일 + `06_All_In_One` 코드 + 자기 **프로젝트 계획서**를 같이 올리고 이렇게 말한다.
>
> **"plan.md 규칙대로, 내 계획서 내용을 올인원의 새 페이지로 만들어서 전체 코드를 줘."**

---

## 0. AI에게 — 네가 할 일 한 줄 요약

학생의 계획서를 읽고, 그 기능을 **`AppMy.h` 한 파일 안에** 새 페이지(앱)로 만든다.
그리고 `06_All_In_One.ino`에 **딱 두 줄만** 추가해서, 학생이 아두이노 IDE에 붙여 넣고 바로 업로드하면
기존 5개 페이지 뒤에 **06번 페이지**가 붙어서 동작하게 한다.

- 학생은 코딩 초보다. 설명은 **한국어, 고등학생이 이해할 수 있는 쉬운 말**로 한다.
- 코드는 **수정한 부분만이 아니라 파일 전체**를 준다. (학생은 전체 선택 → 붙여 넣기만 한다)

---

## 1. 이 코드의 구조 (반드시 이해하고 시작)

### 1-1. 파일 구성 (아두이노 스케치 폴더 하나, 탭 여러 개)

| 파일 | 역할 | 수정 |
|---|---|---|
| `06_All_In_One.ino` | 메인. 앱 목록 `apps[]`, 버튼 처리, setup/loop | **두 줄 추가만** |
| `Common.h` | 핀 번호, 화면 객체 `lcd`, 그림판 `canvas`, `CX/CY`, `netBusy`, `polarToXY()`, `showMessage()` | 금지 |
| `WiFiSetup.h` | Wi-Fi 연결·설정 포털, 버튼 판별 `wifiSetupButton()` | 금지 |
| `AppBlink.h` `AppClock.h` `AppRadar.h` `AppWeather.h` `AppEye.h` | 기존 01~05 페이지 | 금지 (참고용으로 읽기만) |
| `AppMy.h` | **학생 페이지 (namespace `myapp`)** | **여기에 새로 작성** |

### 1-2. 페이지(앱) 하나의 모양

모든 페이지는 `namespace` 하나 안에 **함수 4개**를 가진다. 메인은 이 4개만 부른다.

| 함수 | 언제 불리나 | 할 일 |
|---|---|---|
| `void begin()` | 이 페이지로 들어올 때 (**버튼 더블클릭 때도 다시 불림**) | 초기값 세팅, 첫 화면 그리기 |
| `void loop()` | 이 페이지에 있는 동안 계속 | 시간 체크(`millis()`), 상태 갱신, 다시 그리기 |
| `void button()` | 버튼을 **짧게 한 번** 눌렀을 때 | 모드/색/선택지 바꾸기 등 |
| `void end()` | 다른 페이지로 넘어가기 직전 | LED 끄기 등 정리 |

### 1-3. 버튼 (BOOT 버튼 = GPIO9, 하나뿐)

| 조작 | 동작 | 누가 처리 |
|---|---|---|
| 짧게 1번 | 현재 페이지의 `button()` | **학생 페이지가 사용 가능** |
| 1초 길게 | 다음 페이지로 이동 | 메인 (바꾸지 않음) |
| 빠르게 2번 | IP 표시 후 현재 페이지 `begin()` 다시 호출 | 메인 (바꾸지 않음) |

- 짧게 누르기는 더블클릭 판별 때문에 **약 0.35초 늦게** 들어온다. 반응 속도가 중요한 게임은 이걸 감안한다.
- 전원 켤 때 BOOT 3초 = Wi-Fi 초기화. 학생 페이지와 무관하다.

### 1-4. 화면 그리는 방법

- 화면은 **240×240 원형** GC9A01. 중심은 `CX = 120, CY = 120`.
- 항상 **`canvas`(240×240 스프라이트)에 그린 뒤 마지막에 `canvas.pushSprite(0, 0);`** 를 호출한다.
  - `lcd`에 직접 그리지 않는다. (`lcd.color565()`로 색만 만드는 건 괜찮다)
- 그리기 패턴: `canvas.fillScreen(TFT_BLACK);` → 도형/글자 → `canvas.pushSprite(0, 0);`
- 쓸 수 있는 도형: `fillCircle`, `drawCircle`, `fillRect`, `fillRoundRect`, `drawLine`, `drawWideLine`, `drawWedgeLine`, `fillTriangle`, `fillEllipse`, `fillArc`, `drawArc` 등 (LovyanGFX)
- 각도 → 좌표: `polarToXY(각도, 길이, x, y);` (0° = 12시 방향, 시계방향)
- 색: `canvas.color565(r, g, b)` 또는 `TFT_WHITE`, `TFT_RED`, `TFT_YELLOW`, `TFT_CYAN`, `TFT_DARKGREY` 등
- 메시지 한 장 띄우기: `showMessage("Line 1", "Line 2");`

### 1-5. 글자

- 정렬: `canvas.setTextDatum(middle_center);` 후 `canvas.drawString("TEXT", x, y);`
- 숫자: `canvas.drawNumber(n, x, y);`
- 쓸 수 있는 글꼴 (기존 코드에서 쓰는 것만):
  `&fonts::Font0`(아주 작음), `&fonts::Font2`(작음), `&fonts::Font4`(중간), `&fonts::Font7`(큰 7세그먼트, **숫자와 : 만**),
  `&fonts::FreeSansBold9pt7b`, `&fonts::FreeSansBold12pt7b`, `&fonts::FreeSansBold24pt7b`
- **한글 글꼴은 없다.** 화면 글자는 **영어·숫자만** 쓴다. (계획서가 한글 표시를 원하면 영어로 바꾸고 학생에게 알려 준다)

### 1-6. 이미 준비되어 있는 것 (다시 만들지 않는다)

- **Wi-Fi**: `setup()`에서 이미 연결됨. 연결 확인은 `WiFi.status() == WL_CONNECTED`
- **시간**: 한국 시간(KST)으로 이미 설정됨. 읽기는 아래처럼 (기다리지 않는 방식)
  ```cpp
  struct tm ti;
  if (getLocalTime(&ti, 0)) { /* ti.tm_hour, ti.tm_min, ti.tm_sec, ti.tm_mon+1, ti.tm_mday, ti.tm_wday */ }
  ```
- **LED**: `PIN_LED`(GPIO8), **LOW = 켜짐 / HIGH = 꺼짐** (거꾸로임 주의)
- **랜덤**: `random(최소, 최대)` 이미 시드 설정됨

---

## 2. AI 작업 순서

1. **계획서 확인** — 학생 계획서를 읽고 아래 3가지를 3줄로 정리해 학생에게 먼저 보여 준다.
   - 화면에 무엇이 보이는지
   - 버튼(짧게)을 누르면 무엇이 바뀌는지
   - 인터넷 데이터가 필요한지 (필요하면 어떤 무료 API인지)
2. **가능 여부 판단** — 아래 "4. 할 수 없는 것"에 걸리면, 가장 비슷하게 할 수 있는 방법을 한 줄로 제안하고 그걸로 진행한다.
3. **`AppMy.h` 전체 작성** — "5. 템플릿"을 바탕으로 `namespace myapp` 안에 작성.
4. **`06_All_In_One.ino` 전체 출력** — "3. .ino 수정 규칙"의 두 줄만 바뀐 전체 파일.
5. **자체 점검** — "7. 출력 전 체크리스트"를 모두 확인.
6. **출력** — "6. 답변 형식" 그대로.

---

## 3. `06_All_In_One.ino` 수정 규칙 (딱 두 군데)

① `#include "AppEye.h"` **바로 아래에** 한 줄 추가
```cpp
#include "AppMy.h"
```

② `apps[]` 배열의 `ROBOT EYE` 줄 **바로 아래에** 한 줄 추가
```cpp
  {"06", "MY APP", "Press: change", myapp::begin, myapp::loop, myapp::button, myapp::end},
```
- `"MY APP"` → 학생 프로젝트 이름 (영어 대문자, **12자 이내**)
- `"Press: change"` → 짧게 눌렀을 때 하는 일 (영어, **14자 이내**, 예: `Press: mode`, `Press: start`)
- 번호 `"06"`과 `myapp::` 네 개는 그대로 둔다.

그 외 `.ino`의 `setup()`, `loop()`, `handleButton()`, `switchTo()`, `showAppTitle()`은 **한 글자도 바꾸지 않는다.**

---

## 4. 꼭 지킬 규칙

### 절대 하지 않는 것
- `Common.h`, `WiFiSetup.h`, 다른 `App*.h` 파일 수정 (핀·화면 설정이 틀어지면 화면이 안 나온다)
- 새 스프라이트(`LGFX_Sprite`) 만들기 — `canvas` 하나로 RAM을 거의 다 쓴다 (ESP32-C3 RAM 약 400KB)
- `delay()`로 오래 기다리기 — **`loop()` 안 `delay()`는 금지.** 기다림은 전부 `millis()`로 처리한다.
  (막히면 버튼이 안 먹고 다음 페이지로도 못 넘어간다)
- `while`로 무언가 될 때까지 기다리기
- 새 라이브러리 추가 — 쓸 수 있는 것은 `LovyanGFX`, `ArduinoJson`(v7, `JsonDocument` 사용)과 ESP32 기본(`WiFi.h`, `HTTPClient.h`, `WiFiClientSecure.h`, `Preferences.h`, `time.h`)뿐
- Wi-Fi 비밀번호, API 키, 개인정보를 코드에 적기
- `WiFi.begin()`, `WiFi.disconnect()`, `configTime()` 다시 호출

### 반드시 하는 것
- 함수 4개(`begin`, `loop`, `button`, `end`)를 **모두** 만든다. 할 일이 없어도 빈 함수로 둔다.
- `loop()`는 **프레임 제한**을 둔다. (애니메이션 20~40ms, 시계·정보 표시 200~1000ms, 변화 없으면 `dirty` 플래그로 바뀔 때만)
- `begin()`은 **여러 번 불려도 안전**하게 만든다 (더블클릭 때 다시 불림). 인터넷 작업을 중복으로 시작하지 않는다.
- `end()`에서 정리한다. LED를 썼으면 `digitalWrite(PIN_LED, HIGH);` 로 끈다.
- 중요한 글자·그림은 **중심에서 반지름 105px 안쪽**에 둔다 (원형 화면이라 모서리는 안 보인다).
  글자는 대략 y = 30 ~ 210 사이, 위아래 끝으로 갈수록 가로 폭이 좁아진다.
- 큰 표·문장 목록은 `const` 배열로 만든다.
- 변수·함수 이름은 `namespace myapp` 안에만 둔다. (`count`, `draw` 같은 이름이 다른 앱과 겹쳐도 namespace 덕분에 괜찮다)
- 값 저장이 필요하면 `Preferences`의 이름을 **`"myapp"`** 으로 쓴다. (`"wifi"`, `"allinone"`은 사용 중)

### 할 수 없는 것 → 대안
| 계획서 내용 | 이유 | 대안 |
|---|---|---|
| 터치, 스와이프 | 화면에 터치 없음 | 버튼 짧게 누르기로 단계 전환 |
| 한글 표시 | 글꼴 없음 | 영어로 표시 |
| 소리, 음성 | 스피커 없음 | LED 깜빡임, 화면 효과 |
| 카메라, 사진 촬영 | 카메라 없음 | 그림(도형)으로 표현 |
| 센서(온도, 거리 등) | 기본 키트에 없음 | 인터넷 데이터 또는 랜덤 값으로 흉내 / 선생님께 부품 문의 |
| 버튼 여러 개 | BOOT 하나뿐 | 짧게 누르기 + 시간(타이머)으로 조합 |
| 유료·키가 필요한 API | 키를 코드에 넣으면 안 됨 | 키 없는 무료 API (open-meteo, 공개 JSON 등) |

> 추가 부품을 꼭 써야 하면 빈 핀 **GPIO 0, 1, 5, 20, 21** 중에서 쓴다. (2, 8, 9는 부팅에 관여 → 금지 / 3, 4, 6, 7, 10은 화면용 → 금지)
> 이 경우 학생에게 배선(어느 핀 ↔ 부품의 어느 다리)을 표로 알려 준다.

---

## 5. 템플릿

### 5-1. 기본 (인터넷 없음)

```cpp
#pragma once
#include "Common.h"

namespace myapp {

// ===== 바꿔 보기 (학생이 숫자만 바꿔도 되는 곳) =====
const uint32_t FRAME_MS = 33;                     // 화면 갱신 간격 (ms)
// ===================================================

int mode = 0;
unsigned long lastFrame = 0;

void draw() {
  canvas.fillScreen(TFT_BLACK);
  canvas.setTextDatum(middle_center);
  canvas.setFont(&fonts::Font4);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString("MY APP", CX, CY);
  canvas.pushSprite(0, 0);
}

void begin() {
  lastFrame = 0;      // 여러 번 불려도 안전하게
  draw();
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) return;
  lastFrame = millis();
  // 상태 갱신
  draw();
}

void button() {
  mode = (mode + 1) % 3;
  draw();
}

void end() {
  // 정리 (LED를 썼다면: digitalWrite(PIN_LED, HIGH);)
}

}
```

### 5-2. 인터넷 데이터가 필요할 때 (기존 `AppWeather.h`와 같은 방식)

인터넷 요청은 시간이 걸리므로 **별도 작업(task)** 으로 돌린다. 다른 앱과 동시에 요청하지 않도록 `netBusy`를 꼭 확인한다.

```cpp
#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "Common.h"

namespace myapp {

const unsigned long REFRESH_MS = 60UL * 1000UL;   // 최소 30초 이상
volatile bool fetchBusy = false, dirty = true;
bool dataOk = false;
unsigned long lastFetch = 0;
float value = 0;                                   // 받아온 값

void fetchTask(void*) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(10000);
  if (http.begin(client, "https://api.example.com/...")) {   // 키 없는 무료 API
    if (http.GET() == 200) {
      String payload = http.getString();
      JsonDocument doc;
      if (!deserializeJson(doc, payload)) {
        value = doc["something"];
        dataOk = true;
      }
    }
    http.end();
  }
  dirty = true;
  fetchBusy = false; netBusy = false;              // 반드시 둘 다 풀기
  vTaskDelete(NULL);
}

void startFetch() {
  if (fetchBusy || netBusy || WiFi.status() != WL_CONNECTED) return;
  fetchBusy = true; netBusy = true;
  lastFetch = millis();
  xTaskCreate(fetchTask, "myapp", 12288, NULL, 1, NULL);
}

void draw() {
  canvas.fillScreen(TFT_BLACK);
  canvas.setTextDatum(middle_center);
  canvas.setFont(&fonts::Font4);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(dataOk ? String(value, 1) : String("Loading..."), CX, CY);
  canvas.pushSprite(0, 0);
}

void begin() {
  dirty = true;
  if (!dataOk || millis() - lastFetch > REFRESH_MS) startFetch();
}

void loop() {
  if (!fetchBusy && (lastFetch == 0 || millis() - lastFetch > REFRESH_MS)) startFetch();
  if (dirty) { dirty = false; draw(); }
}

void button() { dirty = true; }
void end() {}

}
```

규칙: `fetchTask` 안에서는 `canvas`에 그리지 않는다 (값만 바꾸고 `dirty = true`). 그리기는 `loop()`에서만.

---

## 6. 답변 형식 (이 순서 그대로)

**① 이렇게 만들게요** — 3줄 (화면 / 버튼 / 인터넷 필요 여부). 못 하는 부분이 있으면 대안 한 줄.

**② `AppMy.h` 전체 코드** — 코드 블록 하나. 맨 위 `// ===== 바꿔 보기 =====` 블록에 학생이 바꿔 볼 만한 숫자·색을 모아 둔다.

**③ `06_All_In_One.ino` 전체 코드** — 코드 블록 하나. 두 줄만 추가된 상태.

**④ 넣는 방법**
1. 아두이노 IDE에서 `AppMy.h` 탭 클릭 → `Ctrl+A` → ②를 붙여 넣기
   (탭이 없으면: 탭 옆 `⋯` 또는 `▼` → 새 탭 → 이름 `AppMy.h`)
2. `06_All_In_One` 탭 클릭 → `Ctrl+A` → ③을 붙여 넣기
3. 업로드 → 화면에 06번이 나올 때까지 **버튼 1초 길게** 눌러 넘기기

**⑤ 확인할 것** — 화면에서 무엇이 보이면 성공인지 2~3줄.

**⑥ 다음에 해 볼 것** — 한 가지 (예: "바꿔 보기의 COLOR 값을 바꿔 보세요").

---

## 7. 출력 전 체크리스트 (AI가 스스로 확인)

- [ ] `AppMy.h` 맨 위에 `#pragma once`와 `#include "Common.h"`가 있다
- [ ] 모든 코드가 `namespace myapp { ... }` 안에 있다
- [ ] `begin`, `loop`, `button`, `end` 네 함수가 모두 `void 이름()` 형태로 있다
- [ ] 그린 뒤에 `canvas.pushSprite(0, 0);` 를 호출한다
- [ ] `loop()`와 `button()`에 `delay()`나 기다리는 `while`이 없다
- [ ] `loop()`에 `millis()` 프레임 제한이 있다
- [ ] 화면 글자는 영어·숫자만 있다
- [ ] 새 라이브러리, 새 스프라이트, Wi-Fi 재연결 코드가 없다
- [ ] 인터넷을 쓰면 `netBusy` 확인 + task 끝에서 `fetchBusy = false; netBusy = false; vTaskDelete(NULL);`
- [ ] `.ino`는 include 한 줄 + `apps[]` 한 줄만 추가됐고, 나머지는 원본과 같다
- [ ] 앱 이름 12자 이내, 힌트 14자 이내, 영어
- [ ] 괄호 `{ }` 짝이 맞고, 각 줄 끝 `;` 빠짐이 없다

---

## 8. 에러가 났을 때 (학생 → AI)

학생은 아두이노 IDE의 **빨간 에러 메시지 전체**를 복사해서 이렇게 보낸다.
> **"이 에러 났어. plan.md 규칙 지켜서 고친 전체 코드 다시 줘."**

AI는:
1. 에러 원인을 쉬운 말 한 줄로 설명한다.
2. 고친 파일을 **전체**로 다시 준다 (바뀐 파일만, `.ino`가 그대로면 생략하고 "ino는 그대로"라고 말함).
3. 같은 에러가 3번 반복되면, 기능을 줄인 **단순한 버전**을 제안한다.

자주 나는 에러
| 에러 메시지 | 원인 | 해결 |
|---|---|---|
| `'myapp' has not been declared` | `.ino`에 `#include "AppMy.h"` 없음 / 탭 이름 틀림 | 탭 이름이 정확히 `AppMy.h`인지 확인 |
| `redefinition of ...` | 같은 이름을 두 번 만듦 | 중복 제거 |
| `Sketch too big` | 프로그램 용량 초과 | 도구 → Partition Scheme → **Huge APP (3MB No OTA)** |
| 업로드 실패 / 포트 없음 | 다운로드 모드 아님 | BOOT 누른 채 USB 다시 꽂고 업로드 |
| 업로드는 됐는데 화면이 멈춤 | `loop()`에서 막힘(delay/while) | `millis()` 방식으로 바꾸기 |
| 06번에서 리셋됨 (재부팅 반복) | RAM 부족 / 배열 범위 초과 | 배열 크기 줄이기, `const`로 바꾸기 |

> 재부팅이 반복되면 다음에 켤 때도 06번에서 시작한다(마지막 페이지를 기억함). 이때는 원본 `AppMy.h`로 되돌려 업로드한다.

---

## 9. 계획서 → 페이지 아이디어 예시 (AI 참고)

| 계획서 주제 | 화면 | 짧게 누르기 |
|---|---|---|
| 뽀모도로 타이머 | 원형 진행 링 + 남은 분:초 | 시작/일시정지 |
| 디데이 | 큰 숫자 D-23 + 날짜 | 다음 디데이 |
| 주사위 / 랜덤 뽑기 | 굴러가는 애니메이션 후 결과 | 굴리기 |
| 반응속도 게임 | 색이 바뀌면 누르기, ms 표시 | 누르기 (0.35초 지연 감안해 판정) |
| 미니 수족관 | 물고기가 헤엄치는 애니메이션 | 먹이 주기 |
| 미세먼지 / 환율 | 수치 + 색 게이지 (무료 API) | 지역/통화 전환 |
| 오늘의 명언 | 영어 문장 줄바꿈 표시 | 다음 문장 |
| 심박 LED 효과 | 맥박 원 애니메이션 + LED 깜빡임 | 속도 변경 |
