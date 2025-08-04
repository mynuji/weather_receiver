#include <RH_ASK.h>
#include <SPI.h> // 컴파일에 필요할 수 있으므로 포함합니다.

// 송신기와 반드시 동일한 구조체를 정의해야 합니다.
struct DataPacket {
  char startMarker;
  char message[120];
  char endMarker;
};

// RadioHead 드라이버 객체 생성
// RH_ASK driver(속도, RX핀, TX핀);
// 수신만 하므로 TX핀은 사용 안함(255), RX핀은 7번으로 지정
RH_ASK driver(2000, 7, 255);

void setup() {
  Serial.begin(115200);
  if (!driver.init()) {
    Serial.println("RadioHead 드라이버 초기화 실패");
    while (1);
  }
  Serial.println("수신기 초기화 완료. 메시지 대기 중...");
}

void loop() {
  // 수신할 데이터를 담을 버퍼
  uint8_t buf[sizeof(DataPacket)];
  uint8_t buflen = sizeof(buf);

  // 1. 새로운 메시지를 수신했는지 확인
  // driver.recv()는 CRC 검사를 통과한 유효한 패킷이 있을 때만 true를 반환합니다.
  if (driver.recv(buf, &buflen)) {
    
    // 2. 수신된 바이트 배열(buf)을 DataPacket 구조체 포인터로 변환
    DataPacket *receivedData = (DataPacket *)buf;

    // 3. 시작 마커와 끝 마커가 일치하는지 추가로 확인 (데이터 무결성 강화)
    if (receivedData->startMarker == '<' && receivedData->endMarker == '>') {
      // 4. 모든 검증 통과! 내용 출력
      Serial.print("수신 성공 [CRC OK]: ");
      Serial.println(receivedData->message);
    } else {
      // 마커가 일치하지 않으면 손상된 데이터로 간주
      Serial.println("수신 실패: 패킷 포맷 오류 (마커 불일치)");
    }
  }
}