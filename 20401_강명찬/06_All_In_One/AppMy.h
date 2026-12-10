#pragma once
#include <Preferences.h>
#include "Common.h"

namespace myapp {

// ===== 바꿔 보기 (학생이 숫자만 바꿔도 되는 곳) =====
const uint32_t FRAME_MS   = 33;        // 기본 재생 속도 (ms): 16=빠름, 33=보통(30fps), 60=느림
const uint8_t  BRIGHTNESS = 100;       // 화면 밝기 조절 (20 ~ 100 %)
const uint8_t  GIF_SCALE  = 95;        // 화면 크기 자동 맞춤 비율 (60 ~ 100 %)

// [기능 - GIF 1:1 매핑 설정] 각 기능(0~3)에 연결할 댄스 캣 GIF 모드를 지정하세요!
// 0: 기본 댄스 캣(DANCE CAT) / 1: 2배속 터보 캣(TURBO) / 2: 느린 힐링 캣(CHILL) / 3: 파티 조명 캣(PARTY)
const int MAPPED_GIF[4] = {0, 1, 2, 3};
// ===================================================

const int FUNC_COUNT = 4;
const char* const FUNC_NAMES[FUNC_COUNT] = {
  "DANCE CAT",
  "TURBO CAT",
  "CHILL CAT",
  "PARTY CAT"
};

Preferences prefs;
int currentFunc = 0;
uint32_t frameTick = 0;
unsigned long lastFrame = 0;

// 밝기(BRIGHTNESS)가 적용된 색상 생성 도우미
uint16_t scaledColor(uint8_t r, uint8_t g, uint8_t b) {
  uint8_t br = (BRIGHTNESS > 100) ? 100 : BRIGHTNESS;
  return canvas.color565((r * br) / 100, (g * br) / 100, (b * br) / 100);
}

// 무지개 색상(0~255) 변환 도우미 (PARTY 모드 조명용)
uint16_t wheelColor(uint8_t pos) {
  pos = 255 - pos;
  if (pos < 85) {
    return scaledColor(255 - pos * 3, 0, pos * 3);
  }
  if (pos < 170) {
    pos -= 85;
    return scaledColor(0, pos * 3, 255 - pos * 3);
  }
  pos -= 170;
  return scaledColor(pos * 3, 255 - pos * 3, 0);
}

// 음표(♪) 그리기 도우미
void drawMusicNote(int x, int y, float s, uint16_t col) {
  int r = max(2, (int)(3.5f * s));
  canvas.fillCircle(x, y, r, col);
  canvas.drawWideLine(x + r - 1, y, x + r - 1, y - (int)(12 * s), max(1.5f, 1.8f * s), col);
  canvas.drawWideLine(x + r - 1, y - (int)(12 * s), x + r + (int)(5 * s), y - (int)(9 * s), max(1.5f, 1.8f * s), col);
}

// 업로드한 Dance Cat GIF 장면을 8프레임 루프 애니메이션으로 재현
void drawDanceCatGif(int cx, int cy, int stageR, int gifMode) {
  float s = stageR / 74.0f;

  // 모드별 박자 속도 설정 (0: 기본, 1: 터보 2배속, 2: 칠 느린박자, 3: 파티 리듬)
  float speedMul = 0.24f;
  if (gifMode == 1) speedMul = 0.46f;
  else if (gifMode == 2) speedMul = 0.12f;
  else if (gifMode == 3) speedMul = 0.34f;

  float phase = frameTick * speedMul;
  float beat = sinf(phase);
  float bounce = fabsf(beat); // 0.0 ~ 1.0 점프 바운스

  // 1. 원형 배경 (사진 속 따뜻한 방 벽면 또는 파티 네온 배경)
  uint16_t wallCol = scaledColor(196, 148, 130);
  uint16_t rimCol  = scaledColor(95, 165, 235);
  if (gifMode == 3) {
    wallCol = wheelColor((frameTick * 6) & 0xFF);
    rimCol  = wheelColor((frameTick * 6 + 128) & 0xFF);
  }
  canvas.fillCircle(cx, cy, stageR, wallCol);

  // 왼쪽 커튼/침대 음영 (사진 좌측 배경)
  canvas.fillCircle(cx - (int)(36 * s), cy - (int)(6 * s), (int)(32 * s),
                    gifMode == 3 ? scaledColor(45, 25, 70) : scaledColor(172, 126, 112));

  // 2. 오른쪽 노트북 (사진 우측의 푸른 화면 노트북)
  int lapX = cx + (int)(12 * s);
  int lapY = cy - (int)(44 * s);
  int lapW = (int)(46 * s);
  int lapH = (int)(50 * s);
  // 노트북 검은 베젤
  canvas.fillRoundRect(lapX, lapY, lapW, lapH, (int)(4 * s), scaledColor(28, 32, 38));
  // 빛나는 하늘색 모니터 화면 (박자에 맞춰 은은하게 밝기 변화)
  int glow = (int)(15.0f * bounce);
  uint16_t screenCol = (gifMode == 3)
      ? wheelColor((frameTick * 10 + 60) & 0xFF)
      : scaledColor(145 + glow, 205 + glow, 238);
  canvas.fillRect(lapX + (int)(4 * s), lapY + (int)(4 * s), lapW - (int)(8 * s), lapH - (int)(9 * s), screenCol);
  // 노트북 화면 속 창/텍스트 디테일
  canvas.fillRect(lapX + (int)(8 * s), lapY + (int)(10 * s), lapW - (int)(16 * s), (int)(16 * s), scaledColor(235, 248, 255));
  canvas.drawFastHLine(lapX + (int)(8 * s), lapY + (int)(31 * s), lapW - (int)(18 * s), scaledColor(80, 130, 170));
  // 노트북 하단 키보드 본체
  canvas.fillTriangle(lapX, lapY + lapH,
                      lapX + lapW, lapY + lapH,
                      lapX - (int)(8 * s), lapY + lapH + (int)(10 * s),
                      scaledColor(55, 62, 72));

  // 3. 하단 체크무늬 담요/무릎 (사진 하단의 남색+빨강 체크 패턴)
  int floorY = cy + (int)(42 * s);
  canvas.fillEllipse(cx - (int)(4 * s), floorY + (int)(14 * s), (int)(54 * s), (int)(22 * s), scaledColor(26, 34, 62));
  // 체크무늬 빨간/하늘색 격자 선
  canvas.drawLine(cx - (int)(42 * s), floorY + (int)(8 * s), cx + (int)(36 * s), floorY + (int)(16 * s), scaledColor(145, 42, 52));
  canvas.drawLine(cx - (int)(36 * s), floorY + (int)(18 * s), cx + (int)(32 * s), floorY + (int)(24 * s), scaledColor(145, 42, 52));
  canvas.drawLine(cx - (int)(22 * s), floorY + (int)(2 * s), cx - (int)(32 * s), floorY + (int)(26 * s), scaledColor(65, 95, 145));
  canvas.drawLine(cx + (int)(6 * s),  floorY + (int)(4 * s), cx - (int)(4 * s),  floorY + (int)(28 * s), scaledColor(65, 95, 145));

  // 4. 댄싱 고양이 본체 좌표 계산 (리듬에 맞춰 상하 바운스 + 좌우 스웨이)
  int swayX   = (int)(sinf(phase * 0.5f) * 5.0f * s);
  int bounceY = (int)(bounce * 7.5f * s);
  int catX    = cx - (int)(12 * s) + swayX;
  int catY    = cy + (int)(8 * s) - bounceY;

  uint16_t furWhite = scaledColor(246, 240, 234);
  uint16_t furCream = scaledColor(228, 212, 198);
  uint16_t furDark  = scaledColor(44, 44, 50);
  uint16_t furGray  = scaledColor(78, 78, 86);
  uint16_t pinkCol  = scaledColor(232, 138, 150);

  // 뒷다리 (바닥에 딛고 리듬에 맞춰 무릎 굽혔다 펴기)
  int footY = floorY + (int)(6 * s);
  canvas.drawWideLine(catX - (int)(11 * s), catY + (int)(16 * s), catX - (int)(14 * s), footY, 5.5f * s, furCream);
  canvas.drawWideLine(catX + (int)(10 * s), catY + (int)(16 * s), catX + (int)(13 * s), footY, 5.5f * s, furCream);
  canvas.fillEllipse(catX - (int)(15 * s), footY, (int)(5 * s), (int)(3 * s), furWhite);
  canvas.fillEllipse(catX + (int)(14 * s), footY, (int)(5 * s), (int)(3 * s), furWhite);

  // 고양이 몸통 (통통한 흰색 배 + 왼쪽 엉덩이의 검은 무늬)
  canvas.fillEllipse(catX, catY + (int)(8 * s), (int)(19 * s), (int)(21 * s), furWhite);
  canvas.fillCircle(catX - (int)(12 * s), catY + (int)(12 * s), (int)(8 * s), furDark);
  canvas.fillCircle(catX + (int)(12 * s), catY + (int)(13 * s), (int)(5 * s), furGray);

  // 고양이 머리 & 뾰족한 두 귀
  int headX = catX + (int)(sinf(phase * 0.5f) * 2.0f * s);
  int headY = catY - (int)(18 * s);

  // 왼쪽/오른쪽 큰 뾰족 귀 (검은 털 + 분홍 귓속)
  canvas.fillTriangle(headX - (int)(24 * s), headY - (int)(20 * s),
                      headX - (int)(20 * s), headY - (int)(2 * s),
                      headX - (int)(6 * s),  headY - (int)(12 * s), furDark);
  canvas.fillTriangle(headX + (int)(24 * s), headY - (int)(20 * s),
                      headX + (int)(20 * s), headY - (int)(2 * s),
                      headX + (int)(6 * s),  headY - (int)(12 * s), furDark);
  canvas.fillTriangle(headX - (int)(20 * s), headY - (int)(16 * s),
                      headX - (int)(17 * s), headY - (int)(6 * s),
                      headX - (int)(10 * s), headY - (int)(11 * s), pinkCol);
  canvas.fillTriangle(headX + (int)(20 * s), headY - (int)(16 * s),
                      headX + (int)(17 * s), headY - (int)(6 * s),
                      headX + (int)(10 * s), headY - (int)(11 * s), pinkCol);

  // 얼굴 하단 흰색 볼 & 턱
  canvas.fillCircle(headX, headY + (int)(2 * s), (int)(18 * s), furWhite);
  // 머리 위쪽 검은 모자 무늬 (가운데 흰색 가르마 블레이즈 남기기!)
  canvas.fillEllipse(headX - (int)(9 * s), headY - (int)(8 * s), (int)(10 * s), (int)(8 * s), furDark);
  canvas.fillEllipse(headX + (int)(9 * s), headY - (int)(8 * s), (int)(10 * s), (int)(8 * s), furDark);
  canvas.fillTriangle(headX - (int)(3 * s), headY - (int)(14 * s),
                      headX + (int)(3 * s), headY - (int)(14 * s),
                      headX, headY - (int)(1 * s), furWhite);

  // 크고 동그란 까만 눈 + 반짝이는 하이라이트
  canvas.fillEllipse(headX - (int)(8 * s), headY + (int)(1 * s), (int)(3.5f * s), (int)(4.5f * s), scaledColor(18, 18, 22));
  canvas.fillEllipse(headX + (int)(8 * s), headY + (int)(1 * s), (int)(3.5f * s), (int)(4.5f * s), scaledColor(18, 18, 22));
  canvas.fillCircle(headX - (int)(9 * s), headY - (int)(1 * s), max(1, (int)(1.3f * s)), scaledColor(255, 255, 255));
  canvas.fillCircle(headX + (int)(7 * s), headY - (int)(1 * s), max(1, (int)(1.3f * s)), scaledColor(255, 255, 255));

  // 작은 분홍 코 & 고양이 입
  canvas.fillTriangle(headX - (int)(2 * s), headY + (int)(6 * s),
                      headX + (int)(2 * s), headY + (int)(6 * s),
                      headX, headY + (int)(8.5f * s), pinkCol);
  canvas.drawLine(headX, headY + (int)(8.5f * s), headX - (int)(3 * s), headY + (int)(11 * s), scaledColor(110, 90, 90));
  canvas.drawLine(headX, headY + (int)(8.5f * s), headX + (int)(3 * s), headY + (int)(11 * s), scaledColor(110, 90, 90));

  // 5. 핵심 댄스 동작! 양쪽 앞발을 번갈아 얼굴 옆으로 들어 올리며 춤추기
  int leftLift  = (int)(beat * 9.0f * s);   // -9 ~ +9
  int rightLift = (int)(-beat * 9.0f * s);  // 반대 박자로 교차

  // 왼쪽 앞발 (사진처럼 얼굴 왼쪽으로 톡 들어 올린 솜방망이)
  int pawLX = catX - (int)(15 * s);
  int pawLY = catY - (int)(4 * s) - leftLift;
  canvas.drawWideLine(catX - (int)(11 * s), catY + (int)(2 * s), pawLX, pawLY, 6.5f * s, furCream);
  canvas.fillCircle(pawLX, pawLY, (int)(6.5f * s), furWhite);
  canvas.drawCircle(pawLX, pawLY, (int)(6.5f * s), furCream);

  // 오른쪽 앞발 (리듬 맞춰 반대 박자로 톡톡)
  int pawRX = catX + (int)(16 * s);
  int pawRY = catY - (int)(2 * s) - rightLift;
  canvas.drawWideLine(catX + (int)(11 * s), catY + (int)(2 * s), pawRX, pawRY, 6.5f * s, furCream);
  canvas.fillCircle(pawRX, pawRY, (int)(6.5f * s), furWhite);
  canvas.drawCircle(pawRX, pawRY, (int)(6.5f * s), furCream);

  // 6. 리듬 음표 효과 (춤출 때 위쪽으로 둥실둥실)
  int noteOffset = (frameTick * 2) % 24;
  uint16_t noteCol = (gifMode == 3) ? scaledColor(255, 255, 255) : scaledColor(255, 225, 90);
  drawMusicNote(cx - (int)(44 * s), cy - (int)(18 * s) - (int)(noteOffset * 0.6f * s), s * 0.9f, noteCol);
  if (gifMode == 1 || gifMode == 3) {
    drawMusicNote(cx + (int)(44 * s), cy - (int)(26 * s) - (int)(((noteOffset + 12) % 24) * 0.6f * s), s * 0.9f, noteCol);
  }

  // 7. 원형 프레임 테두리 마감 (바깥 삐져나온 부분 깔끔히 정리)
  for (int r = stageR + 1; r <= stageR + 14; r++) {
    canvas.drawCircle(cx, cy, r, TFT_BLACK);
  }
  canvas.drawCircle(cx, cy, stageR, rimCol);
  canvas.drawCircle(cx, cy, stageR - 1, rimCol);

  // PARTY 모드일 때는 보드 내장 LED도 박자에 맞춰 깜빡임 (LOW=켜짐, HIGH=꺼짐)
  if (gifMode == 3) {
    digitalWrite(PIN_LED, (beat > 0.0f) ? LOW : HIGH);
  }
}

void draw() {
  canvas.fillScreen(TFT_BLACK);

  // 원형 화면(반지름 120) 안쪽에서 상단 텍스트와 하단 배지 공간을 제외한 중앙 영역 계산
  int animCY = 104;
  int stageR = (74 * GIF_SCALE) / 100;
  if (stageR < 42) stageR = 42;
  if (stageR > 76) stageR = 76;

  // 현재 기능에 1:1로 매핑된 댄스 캣 GIF 모드 선택
  int gifId = MAPPED_GIF[currentFunc] % 4;
  if (gifId < 0) gifId = 0;

  drawDanceCatGif(CX, animCY, stageR, gifId);

  // 상단 GIF 번호 및 순서 표시 (반지름 105px 안쪽)
  canvas.setTextDatum(middle_center);
  canvas.setFont(&fonts::Font2);
  canvas.setTextColor(scaledColor(180, 200, 225));
  char topBuf[22];
  snprintf(topBuf, sizeof(topBuf), "GIF %d (%d/%d)", gifId + 1, currentFunc + 1, FUNC_COUNT);
  canvas.drawString(topBuf, CX, 19);

  // 하단 현재 실행 중인 기능 이름 배지 (반지름 105px 안쪽에 맞춘 크기)
  canvas.fillRoundRect(CX - 58, 182, 116, 25, 12, scaledColor(28, 36, 52));
  canvas.drawRoundRect(CX - 58, 182, 116, 25, 12, scaledColor(95, 185, 255));
  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.setTextColor(scaledColor(255, 255, 255));
  canvas.drawString(FUNC_NAMES[currentFunc], CX, 194);

  canvas.pushSprite(0, 0);
}

void begin() {
  prefs.begin("myapp", true);
  currentFunc = prefs.getInt("func", 0) % FUNC_COUNT;
  prefs.end();

  if (currentFunc < 0) currentFunc = 0;
  lastFrame = 0;
  digitalWrite(PIN_LED, HIGH);
  draw();
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) return;
  lastFrame = millis();
  frameTick++;
  draw();
}

void button() {
  // 다음 기능으로 전환하고 매핑된 GIF로 즉시 변경 + 설정 저장
  currentFunc = (currentFunc + 1) % FUNC_COUNT;
  if ((MAPPED_GIF[currentFunc] % 4) != 3) {
    digitalWrite(PIN_LED, HIGH); // PARTY 모드가 아니면 LED 끄기
  }

  prefs.begin("myapp", false);
  prefs.putInt("func", currentFunc);
  prefs.end();

  frameTick = 0;
  draw();
}

void end() {
  digitalWrite(PIN_LED, HIGH); // 페이지 나갈 때 LED 반드시 끄기
}

}
