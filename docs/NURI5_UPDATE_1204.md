# GS_nuri5 1204 업데이트 비교 (5ad9f91 → 8a5a802)

- **이전 이식 기준**: GS_nuri5 `5ad9f91` ("1103", 2026-11-03). [NURI5_FEATURE_DIFF.md](NURI5_FEATURE_DIFF.md)의 기능은 모두 이 버전 기준으로 옮겼다.
- **새 버전**: GS_nuri5 `8a5a802` ("1204", 2026-12-04, 커밋 1개). 로컬 경로 `~/GS/GS_nuri5`
- **원칙**: 이전 이식과 같다. YonseiGS의 구조(view / viewmodel / model, 공용 인코더, 카탈로그)는 유지하고 **내용만** 새 버전으로 맞춘다.
  이번 업데이트에서는 GS_nuri5의 결함도 그대로 옮긴다(7절의 결정). BEE-1000 모드의 동작은 바꾸지 않는다.

## 0. 비교 방법

| 방법 | 대상 |
|---|---|
| `git diff -w --ignore-cr-at-eol 5ad9f91 8a5a802 -- src` | 소스 diff (CRLF 변경 제외) |
| `tools/nuri5_reference.sh`를 두 버전에 각각 실행해 `picker.txt` / `packets.txt` 비교 | 명령 메뉴, 라벨, "Generate CMD" 패킷 바이트 |
| `case N:` 본문 단위 비교 (스크립트) | TC 생성기 폼 추가/변경 |

소스 변경 파일은 5개다: `miman_imgui.cpp` +4,974/−1,761, `miman_coms.cpp` +456, `miman_config.h` +332, `miman_coms.h` +28, `miman_csp.cpp` +4.
나머지 변경(바이너리, 로그, TLE, `build/`)은 GS 코드가 아니다(7절).

**FTP 엔진 설정과 AMP on/off 코드는 이번 커밋에서 바뀌지 않았다.** FTP 쪽 변경은 CSP RDP 기본값(1절) 하나뿐이다.

---

## 1. CSP / RDP 설정

| 항목 | 이전 (5ad9f91, 현재 YonseiGS) | 새 버전 (8a5a802) | YonseiGS 위치 |
|---|---|---|---|
| `csp_rdp_set_opt` window size | 6 | **3** | `model/device/YonseiGS_csp.cpp` `k_rdp_default_window_size` |
| conn timeout / packet timeout / delayed acks / ack timeout | 30000 / 16000 / 1 / 8000 | 같음 | 같은 파일 |
| ack delay count | 3 | **2** | `k_rdp_default_ack_delay_count` |

GS_nuri5 주석은 "revised for FTP Upload"다. YonseiGS에는 FTP 전용 RDP 프로필(`miman_begin_ftp_rdp_profile`, 연결 timeout 120 s)이 따로 있다.
여기서는 **기본값 상수만** 바꾼다. FTP 프로필은 window/ack 값을 기본값에서 가져오므로 FTP 중에도 새 값(3/2)이 쓰인다.

## 2. 명령(TC) 정의 — `miman_config.h` → YonseiGS `common/mission_defs.h`

| 추가/변경 | 내용 | 비고 |
|---|---|---|
| `UELYSYS_TTC_BEACON_BURST` | `0x1884` | 정의만 있고 아직 쓰는 곳이 없다 |
| `PAYUEL_OBC_ObcBcn_Report_Payload_t` | OBC 비콘 리포트(InitError, BootCount/Time a·b, ShutterCount a·b, 온도 4개, SdMountState), packed | 리포트 화면(4절)에서 쓴다 |
| **ACL 앱** (`ACL_CMD_ID 0x1868`, CC 0–9) | `ACL_StartSession/DeleteSession/SetRoutineHkEntries/SwitchInterface/ReadTlm/SetDsRoutedTlmId` 명령 payload, `ACL_StatusTlm_Payload_t`(세션 8개), `ACL_SampleHead_t`/`ACL_SampleTlm_Payload_t`(최대 277 B), `ACL_EstLite_t`, 파일 헤더 구조체 | 새 앱. **MID가 ADCS2와 같다**(7절 N4) |
| `PAYUEL_CAM_*_Report_Payload_t` 7개 | Bcn, Shot, ProcessBinning, ImageMeta, ImageChunk 헤더, DownloadImage, DownloadRange (`PAYUEL_CAM_REPORT_PATH_LEN 96`) | CAM 리포트 검증(3절)에 쓰인다 |
| **ADCS2** (`ADCS2_CMD_ID 0x1868`, CC 0/10/11/15/20/28/40) | `ADCS2_LogCmd_Payload_t`(FrameMask, Period, Duration, FileName[64]) | UELYSYS용. YonseiGS에 이미 있는 `BEE1012_ADCS2_CMD_ID 0x1865`와 이름이 겹치지 않는다 |
| `BEE1012_TTC_InsertAbs/InsertRel/PlumbEntryWrite` | BEE1012 전용 TTC 구조체. 명령 최대 157 B(UELYSYS는 더 작다), chunk 162 B | 4절의 BEE1012 TTC 폼이 쓴다 |
| LGPM 리포트 구조체 22개 | `typedef struct NAME {...}` → `typedef struct __attribute__((packed)) {...}`. 필드는 같다 | **크기와 필드 위치가 바뀐다**: 22개 중 10개(McuAliveCheck 24→22, MainBoostSwOn 36→33, PwrSenseInfo 196→195, PwrSeqOn 92→89 등). 끝/중간의 정렬 padding이 사라져 실제 전송 레이아웃과 맞게 된다. 3절의 가변 길이 해석과 같은 커밋에서 바꾼다 |

`miman_coms.h` → YonseiGS `model/device/YonseiGS_coms.h`:

| 추가/변경 | 내용 |
|---|---|
| `ReportKind_t` | `REPORT_KIND_ACL_{NOOP, RESETCOUNTERS, GETSTATUS, STARTSESSION, DELETESESSION, DELETEALLSESSION, SETROUTINEHKENTRIES, SWITCHINTERFACE, READTLM, SETDSROUTEDTLMID}` 10개 |
| `DetermineReportKind` | reflected MID가 `ACL_CMD_ID` 또는 `0x6818`이면 CC 0–9를 위의 ACL 종류로 분류 |
| `module_id_t` | `typedef uint16_t` (STX 리포트 앞에 붙는 모듈 ID) |
| `STX_DIR_Report_t` | `__attribute__((packed))` 제거 (`esup_ret_t` + `stx_dir_entry_t[32]`) |
| 리포트 union | `lgpm_mcualivecheck` 멤버 타입 이름만 `PAYUEL_LGPM_McuAliveCheck_tlm_payload_t`로 바뀜 |

## 3. 리포트 해석 — `miman_coms.cpp` → YonseiGS `model/telemetry/n5_report_decoder.cpp`, `n5_report_assembler.cpp`

| 항목 | 이전 | 새 버전 |
|---|---|---|
| **UELYSYS STX 리포트 길이 검증** (PARAM_INIT, GET_FILEHANDLE, SET_*/GET_* 약 40개 CC) | `payload_len == sizeof(X_Report_t)` | `== sizeof(X_Report_t) + sizeof(module_id_t)` (앞에 모듈 ID 2 B). DIR/DIR_NEXT/READ_FILE의 범위 검사도 같은 방식으로 2 B를 더한다 |
| **PAYUEL OBC / CAM 리포트 검증** | OBC·CAM 공용 블록이 CC별 길이를 확인 | 공용 블록 삭제. **CAM만** 새 블록: NOOP/RESET = 0 B, SHOT = `sizeof(Shot)`, HEALTH_CHECK ≥ 1 B, PROCESS_BINNING = `sizeof(ProcessBinning)`, DOWNLOAD_META = `sizeof(ImageMeta)`, CHUNK_DOWNLOAD ≥ `sizeof(ImageChunk 헤더)`. OBC와 나머지 CAM CC는 뒤쪽 공용 경로(바이트 그대로 복사)로 간다 |
| UELYSYS STX | TTC/MEOW 등과 함께 뒤쪽 공용 바이트 복사 경로에도 있었다 | 공용 경로 목록에서 빠짐 (위의 CC별 검증만 쓴다) |
| **ACL 리포트 검증** (신규) | — | GETSTATUS = `sizeof(ACL_StatusTlm_Payload_t)`, STARTSESSION / DELETEALLSESSION = 1 B, READTLM = `sizeof(Head) + Head.Length`(Length ≤ 277), 나머지는 길이 제한 없음 |
| **LGPM 리포트 22종** (MCU_ALIVE_CHECK ~ RWA_SENSE_INFO) | 고정 길이 `sizeof(struct)` | **가변 길이**: 3 B 이상이면 `PWR 헤더(3) + header.length + CRC(2)`와 같아야 한다. Reply Message 길이 = `header.length − 5`, CRC16은 메시지 바로 뒤 |
| **리포트 chunk 원본 저장** (신규) | 콘솔 printf hex 덤프만 | 리포트 포트 chunk를 받을 때마다 `<raw_save_dir>/report_chunk/reportchunk-YYYY-MM-DD-hh-mm-ss-mmm--.bin`으로 저장하고 콘솔에 "Saved N-byte report chunk: …" 로그 |
| 업링크 | — | `task_uplink_onorbit`가 보낼 때 콘솔에 "Packet send to node %u" 로그 |

## 4. 화면 — `miman_imgui.cpp`

### 4.1 비콘 / 리포트 창 → YonseiGS `view/beacon/report_tab.cpp`, `view/beacon/report/report_uelysys.cpp`, `report_roma_lgpm.cpp`

| 항목 | 이전 | 새 버전 |
|---|---|---|
| 해석하지 못한 리포트의 Payload 행 | "See hex dump below" (표가 창을 다 차지해서 hex dump가 보이지 않음) | 표 안에 `Payload (Hex)` 행으로 원본 바이트를 16개씩 표시. 비어 있으면 "(empty)" |
| UELYSYS STX 리포트 약 40종 | 처음부터 구조체로 읽음 | 앞 2 B를 **Module ID** 행으로 표시하고, 그 뒤를 구조체로 읽는다. READ_FILE 데이터는 `STX_READFILE_REPLY_DATA_MAX`로 자른다 |
| STX INITIALIZE | `ret[2]` (배열 밖) | `ret[1]` (**YonseiGS는 이미 고쳐져 있음**) |
| PAYUEL OBC `REPORT_BCN` | hex dump | `PAYUEL_OBC_ObcBcn` 필드별 행 (big-endian 변환) |
| PAYUEL CAM `REPORT_BCN` | hex dump | `PAYUEL_CAM_Bcn` 필드별 행 (PI Boot State/Count, CAM Detect, Shutter Count, CPU Temp×100, Free Disk MB) |
| ACL GETSTATUS / STARTSESSION / DELETEALLSESSION / READTLM (신규) | — | 카운터, 인터페이스, 루틴·라우트 TLM ID, 사용 중인 세션 슬롯별 상태 / 세션 ID / 삭제 개수 / 샘플 헤더 + TLM hex (길이 불일치 경고) |
| LGPM 리포트 22종 | Reply Message 12 B 고정, `CRC16` 필드 | `[PWR Header]`(CMD Code, Sync, Length) 행 추가, Reply Message는 `length − 5` 바이트, CRC는 메시지 뒤에서 읽음 |

### 4.2 TC 생성기 → YonseiGS `model/missions/<sat>/<sat>_commands.cpp`(라벨 + 필터), `view/cmdgen/<sat>/forms_*.cpp`(폼)

**라벨**: 기존 명령 895개의 라벨 앞에 CC 번호가 붙었다 (`"fm NOOP"` → `"0_fm NOOP"`, `"ds SET_DEST_EXT"` → `"10_ds SET_DEST_EXT"`).
BEE1012 cFE 표(`Bee1012CfeCommands`) 라벨도 `"%u_%s %s"`(CC_모듈 이름)으로 바뀌었다. 지워진 라벨이나 다른 식으로 바뀐 라벨은 없다.

**새 명령 40개**

| 위성 | 콤보 | 명령 번호 | 명령 | 송신 |
|---|---|---|---|---|
| BEE1012 | ttc | 1100–1102, 1110–1128 (22개) | `ttc NOOP` ~ `PLUMB_DELETE_RESERVED_ENTRY`. MID `0x1880`. INSERT_ABS/REL, PLUMB_WRITE는 BEE1012 구조체를 써서 패킷이 더 길다 (178 / 176 / 144 B, UELYSYS 3015는 149 B) | `MIM_PT_TMTC_TEST` |
| BEE1012 | ttc | 3000–3028 제거 | BEE1012 ttc 콤보에서 UELYSYS TTC 명령(3000번대)이 빠지고 1100번대로 바뀜. 3000번대는 UELYSYS에 그대로 남음 | |
| UELYSYS | ttc | 3002 | `2_ttc REPORT` (MID 0x1880, CC 2, 인자 없음) | `MIM_PT_TMTC_TEST` |
| UELYSYS | **adcs2** (새 콤보, 3번째) | 12300, 12310, 12311, 12315, 12320, 12328, 12340 | ADCS2 NOOP, GET_ATTITUDE(_HIRES), GET_CONTROLLER, GET_RAW_CALIBRATED_MAG/HSS_SENSOR, LOG(FrameMask/Period/Duration/FileName) | `MIM_PT_TMTC_TEST` |
| UELYSYS | **ACL** (새 콤보, Generic 바로 앞) | 12400–12409 | ACL NOOP ~ SET_DS_ROUTED_TLM_ID | `MIM_PT_TMTC_TEST` |
| SD1SAT | **CFE_TIME** (새 콤보, Generic 바로 앞) | 9400–9415, 9490–9494 | BEE1012/UELYSYS의 cFE TIME 명령을 SD1SAT 메뉴에도 노출 (폼은 기존 것을 재사용) | 기존과 같음 |

UELYSYS 콤보는 `adcs2`(3번)가 끼어들어 뒤 항목의 번호가 하나씩 밀린다. 대상 노드 UI가 바뀌는 범위(PAYYONSEI_OBC / SDR_CONTROLLER)도 26–33에서 27–34로 바뀌었다.

**기존 명령 변경 4개**

| 명령 | 이전 | 새 버전 | 패킷 변화 |
|---|---|---|---|
| 6609 `payuel_cam DOWNLOAD_IMAGE_RANGE` | CC = `DOWNLOAD_IMAGE_CC`(8) | CC = `DOWNLOAD_RANGE_CC`(9) | 7번째 바이트 08→09, 체크섬 eb→ea |
| 12010 SD1SAT `GPS OEM CMD LOG` | CC = `SD1SAT_GPS_GET_APPDATA_CC`(3) | CC = `SD1SAT_GPS_OEM_CMD_LOG_CC`(10) | 03→0a, 체크섬 91→98 |
| 3015 UELYSYS `ttc INSERT_ABS_CMD_ENTRY` | 매 프레임 `CommandSize > hex 바이트 수`이면 조용히 줄임 | Generate를 누를 때만 줄이고 "Cmd Size Mismatch : Correct size to N" 로그 | 같음 |
| 4015 SD1SAT `ttc INSERT_ABS_CMD_ENTRY` | 위와 같음 | Generate를 누를 때 `!=`이면 hex 바이트 수로 맞추고 "Command Size mismatch…" 로그 (늘리는 경우도 맞춤) | 같음 |

## 5. YonseiGS 반영 계획 (작은 커밋 단위)

각 단계는 빌드 + 해당 하네스로 확인한 뒤 따로 커밋한다.

| # | 커밋 | 바꾸는 파일 | 바꾸지 않는 것 | 확인 |
|---|---|---|---|---|
| 1 | `test: nuri5_reference 를 GS_nuri5 1204 메뉴에 맞춤` | `tools/nuri5_reference/n5_main.cpp` (UELYSYS/SD1SAT 콤보 이름 목록, "Generate Cmd" 버튼) | 프로그램 코드 | 새 덤프로 1204 기준값 생성 |
| 2 | `feat(csp): RDP 기본값 window 3, ack delay 2 (GS_nuri5 1204)` | `YonseiGS_csp.cpp` 상수 2개 | FTP 프로필 timeout | 빌드, `ops_test.sh` |
| 3 | `feat(defs): ACL / ADCS2 / CAM·OBC 리포트 / BEE1012 TTC 정의 추가` | `mission_defs.h`, `YonseiGS_coms.h` (정의, ReportKind, DetermineReportKind, module_id_t, STX_DIR packed 제거 — 크기 1156 B 그대로) | 해석/화면 로직, LGPM 구조체 | 빌드, 구조체 크기 비교, golden 전부 동일 |
| 4 | `feat(telemetry): STX module_id / CAM / LGPM 가변 길이 / ACL 리포트 해석` | `n5_report_decoder.cpp`, `mission_defs.h`(LGPM packed) | BEE-1000 리포트 경로 | `n5_downlink_test.sh` vs GS_nuri5 1204 |
| 5 | `feat(report): STX Module ID, OBC·CAM 비콘, ACL, LGPM 헤더 행` | `report_uelysys.cpp`, `report_roma_lgpm.cpp`, `report_tab.cpp`(Payload Hex 행) | 다른 위성 리포트 | `beacon_report_golden.sh` vs GS_nuri5 1204 |
| 6 | `feat(telemetry): 리포트 chunk 원본 .bin 저장, 업링크 노드 로그` | `n5_report_assembler.cpp`, 업링크 태스크 | 조립 로직 | `n5_downlink_test.sh` |
| 7 | `fix(cmdgen): CAM DOWNLOAD_RANGE CC 9, SD1SAT GPS OEM CMD LOG CC 10, TTC CommandSize 보정` | `forms_payuel_cam.cpp`, `sd1sat/forms_gps.cpp`, TTC 폼 2개, 카탈로그 CC | 다른 폼 | `cmdgen_golden.sh` golden5 vs 1204 packets (이 4개만 달라야 함) |
| 8 | `feat(cmdgen): 5세대 명령 라벨에 CC 번호 붙이기` | `bee1012/uelysys/sd1sat_commands.cpp`, cFE 표 라벨 | BEE-1000 / COSMIC 라벨 | picker5 vs 1204 picker |
| 9 | `feat(cmdgen): BEE1012 TTC 1100번대, UELYSYS ttc REPORT(3002)` | 카탈로그, `view/cmdgen/bee1012/forms_ttc.cpp`(기존 파일에 1100번대 추가) | | picker5 / golden5 / golden5f |
| 10 | `feat(cmdgen): UELYSYS ADCS2 / ACL 콤보, SD1SAT CFE_TIME 콤보` | 카탈로그, `view/cmdgen/uelysys/forms_adcs2.cpp`·`forms_acl.cpp`(신규) | | picker5 / golden5 / golden5f |
| 11 | `docs: CLAUDE.md, NURI5_FEATURE_DIFF.md 에 1204 반영` | 문서 | | |

폼은 이전 이식과 같이 공용 인코더(`EncodeCfeCommand16` / `SendTelecommand`)와 `kNoArgForms[]` 표를 쓴다. 인자 없는 BEE1012 TTC와 ADCS2·ACL 명령은 표의 한 줄로 들어간다.

## 6. 이식하지 않는 것

| 항목 | 이유 |
|---|---|
| `build/BEE-1000`, `build/CMakeFiles/*.o`, `build/imgui.ini`, `log/**`, `build/log/**` | 빌드 산출물과 운용 로그 |
| `bin/tle/active.dat`, `cubesat.dat` | TLE는 실행할 때 내려받는다 |
| `SD1_FTP/cfs_minimal`, `UYS_ftp_up/acl.so`, `ds_file_tbl.tbl`, `ds_filter_tbl.tbl`, `build/run.sh` | 위성에 FTP로 올리는 파일(SD1-SAT 위성 쪽 실행 스크립트 `/mnt/sdcard/arbalabs/run.sh` 등). GS 코드가 아니다. 필요하면 `data/` 아래에 따로 복사 |

## 7. GS_nuri5 1204의 결함

**결정 (2026-12-04)**: N1–N3, N6, N7은 **GS_nuri5와 똑같이** 옮기고 CLAUDE.md Known defects에 기록한다(이전 이식과 달리 고치지 않음).
N5는 고친다: ACL 명령을 UELYSYS "All"에도 표시한다(picker 비교에서 이 차이만 예외). N4는 FSW 확인 전까지 GS_nuri5와 같게 둔다.

| # | 위치 | 문제 | 처리 |
|---|---|---|---|
| N1 | LGPM 해석 22곳 | `memcpy(&v.u.lgpm_x, payload, payload_len)`: 길이를 확인하기 전에 받은 길이만큼 구조체에 복사한다(구조체 22 B보다 긴 응답이면 union 다른 멤버까지 덮음). `else false;`는 아무 일도 하지 않는 문장이라 3 B 미만 응답이 다음 검사로 넘어간다 | 그대로 옮김 |
| N2 | LGPM 화면 | `len = header.length − 5`가 0보다 작거나 12보다 크면 Reply Message / CRC를 구조체 밖에서 읽는다 | 그대로 옮김 |
| N3 | OBC 비콘 화면 | `BootTime_a/b`(uint32)를 `csp_htobe16` + `PRIu16`으로 표시 → 상위 16비트를 잃는다 | 그대로 옮김 |
| N4 | `DetermineReportKind` | `ACL_CMD_ID`와 `ADCS2_CMD_ID`가 모두 `0x1868`이다. ACL 검사가 먼저라 ADCS2 응답(CC 0, 그리고 ACL CC 0–9와 겹치는 CC)이 ACL 리포트로 표시된다 | 동작은 GS_nuri5와 같게 두고, MID가 맞는지 FSW 확인 필요 (CLAUDE.md Known defects) |
| N5 | UELYSYS "All" 필터 | `IsUelysysCommandIndex`가 `sub_index <= 34`까지만 돌아서 ACL(35) 명령이 "All"에 나오지 않는다 | "All"에도 표시 (고침) |
| N6 | ACL READTLM 화면 | `memcpy(&p, view.raw_bytes, sizeof(p))`: 받은 길이와 관계없이 285 B를 읽는다 | 그대로 옮김 |
| N7 | ACL/ADCS2 폼 | 버튼 이름이 모두 `"Generate Cmd"`(ID 태그 없음). 한 번에 한 폼만 그려서 지금은 충돌하지 않는다 | 그대로 옮김 (`NoArgCommandForm` 에 버튼 글자 인자를 추가해 인자 없는 명령도 "Generate Cmd") |
| N8 | ADCS2 LOG(12340) 폼 | `char filename[64] = {0};` 이 static 이 아니라 매 프레임 비워진다 → 입력이 남지 않고 FileName 은 늘 0 으로 나간다 | 그대로 옮김 |
| N9 | STX READFILE 화면 | 초기화하지 않은 구조체에 `p + 2` 부터 `ret_val_size`(최대 512) 바이트를 복사한다. 받은 길이가 짧으면 나머지는 쓰레기 값, 길면 구조체(510 B) 밖까지 쓰고 받은 버퍼 밖 2 B 를 읽는다 | 그대로 옮김 |

## 8. 반영 결과 (2026-12-04)

| # | 커밋 | 확인 결과 |
|---|---|---|
| 1 | `905de3b` test: nuri5_reference 1204 메뉴 | 1204 기준값(`picker.txt`/`packets.txt`) 생성 |
| 2 | `29b6912` feat(csp): RDP window 3, ack delay 2 | 빌드, `ops_test.sh` 실패 0 |
| 3 | `da45562` feat(defs) | golden 7개 파일 모두 이전과 같음, 구조체 크기 같음 |
| 4 | `66e0a55` feat(telemetry): 리포트 해석 | `n5_downlink_test.sh` 공통 부분: 아래 "남은 차이"만 다름 |
| 5 | `4613a27` feat(report): 리포트 화면 | `beacon_report_golden.sh` BEE1012/UELYSYS/SD1SAT 모드 128,223 사례 같음 (예외는 아래) |
| 6 | `b7b5f8d` feat(telemetry): chunk 저장, 노드 로그 | `n5_downlink_test.sh`: GS_nuri5 chunk 25개가 모두 같은 바이트로 있음, ours-only 실패 0 |
| 7 | `eb71512` fix(cmdgen): CC 2건, CommandSize | golden5 는 6609/12010 만 바뀜, 1204 기준과 패킷 차이 0 |
| 8 | `01d54f5` feat(catalog): 라벨 | 패킷 변화 없음, 라벨 1204 와 모두 같음 |
| — | `e603a1e` test: cmdgen_golden 이 "Generate Cmd" 도 누름 | 기존 결과 같음 |
| 9 | `4eb8c07` feat(cmdgen): BEE1012 ttc 1100번대, 3002 | BEE1012 콤보 같음, 패킷 차이 0 |
| 10 | `cafc891` feat(cmdgen): adcs2 / ACL / CFE_TIME | 패킷 차이 0, 콤보 차이는 UELYSYS All 의 124xx(N5)뿐. BEE-1000 golden/forms/catalog 그대로 |

순서는 5절 계획과 조금 다르다(7–10을 5–6보다 먼저 커밋, 11은 이 문서 커밋). 파일이 겹치지 않아 각 커밋은 따로 빌드된다.

**남은 차이 (모두 의도했거나 이전부터 있던 것)**

| 하네스 | 차이 | 이유 |
|---|---|---|
| `cmdgen_golden` | 6400–6405, 6800–6804 패킷이 GS_nuri5 에만 있음 | 메뉴에 없는 숨은 명령. 1204 이전부터 같음 |
| `n5_downlink_test` | 포트 10 + MID 0x1870 리포트 128 CC | 이 저장소는 포트 10 의 0x1870 을 PAYYONSEI I2C 로 본다 (`8cdf17a`, 1204 이전부터) |
| `n5_downlink_test` | 리포트 chunk `.bin` 이 이 저장소에 더 많음 | GS_nuri5 는 ms 단위 이름을 `"wb"` 로 열어 같은 ms 의 chunk 를 덮어쓴다. 여기는 `OpenTelemetryFile`(겹치면 번호를 붙임)이라 chunk 마다 1개 |
| `beacon_report_golden` | 비콘 "데이터 없음" 화면 4개 | 1204 이전부터 다름 (GS_nuri5 비콘 화면 코드는 1204 에서 바뀌지 않음) |
| `beacon_report_golden` | STX 파일 이름 문자열(54/55/56/58/64), SD1SAT EPS cc 3 | 이 저장소는 문자열 필드를 `%.*s` 로 필드 길이까지만 찍는다 (이전부터) |
| `beacon_report_golden` | STX READFILE(57) | N9: 초기화하지 않은 바이트라 두 빌드의 값이 다르다 |
| `beacon_report_golden` | GS_nuri5 가 STX DIR/DIRNEXT, SD1SAT EPS cc 21, SD1SAT UTRX cc 10/12/13/20–22/30/31 에서 죽음 | GS_nuri5 쪽 메모리 오류. 이 저장소는 범위를 제한해 읽어 죽지 않는다 (비교에서 그 사례만 뺌). 한 프로세스에서 계속 돌리면 앞 사례가 망가뜨린 메모리 때문에 엉뚱한 곳에서 죽으므로, 하네스는 죽은 사례 다음부터 다시 돌려야 한다 |

