// View - 명령 생성기 입력 폼: UELYSYS adcs2 (명령 번호 12300, 12310, 12311, 12315, 12320, 12328, 12340)
//
// 누리호 5차 GS(GS_nuri5 8a5a802) DrawCmdGeneratorBody 의 case 를 옮긴 것. 위젯 이름과 버튼 글자("Generate Cmd")는 그대로,
// 패킷 조립은 SendCfePayloadCommand5 / NoArgCommandForm 으로 (같은 바이트). ADCS2 의 MID 는 ACL 과 같은 0x1868.
#include <string.h>

#include "imgui.h"

#include "YonseiGS_config.h"
#include "mission_defs.h"
#include "cmdgen5_common.h"
#include "cmdgen_forms.h"
#include "noarg_form.h"

using mim::ui::NoArgCommandForm;

// 인자 없는 명령: { 명령 번호, 기본 MID, 기본 CC, 위젯 ID 꼬리표 } (GS_nuri5 는 꼬리표 없이 "msgid"/"fnccode")
static NoArgCommandForm kNoArgForms[] = {
    { 12300, ADCS2_CMD_ID, ADCS2_NOOP_CC,                          "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12310, ADCS2_CMD_ID, ADCS2_GET_ATTITUDE_CC,                  "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12311, ADCS2_CMD_ID, ADCS2_GET_ATTITUDE_HIRES_CC,            "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12315, ADCS2_CMD_ID, ADCS2_GET_CONTROLLER_CC,                "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12320, ADCS2_CMD_ID, ADCS2_GET_RAW_CALIBRATED_MAG_SENSOR_CC, "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12328, ADCS2_CMD_ID, ADCS2_GET_RAW_CALIBRATED_HSS_SENSOR_CC, "", NoArgCommandForm::kShort, "Generate Cmd" },
};

bool DrawUelysysAdcs2Forms(uint16_t fnccode_id)
{
    if (mim::ui::DrawNoArgForm(kNoArgForms, fnccode_id))
        return true;

    switch (fnccode_id)
    {
        case 12340: {
            static uint16_t msgid = ADCS2_CMD_ID;
            static uint8_t fnccode = ADCS2_LOG_CC;
            static ADCS2_LogCmd_Payload_t payload = {0};
            // GS_nuri5 그대로: 매 프레임 새로 비우는 지역 버퍼라 입력이 남지 않고 FileName 은 늘 0 으로 나간다
            // (CLAUDE.md Known defects)
            char filename[ADCS2_FILENAME_LEN] = {0};

            ImGui::InputScalar("msgid", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("Frame Mask", ImGuiDataType_U32, &payload.FrameMask);
            ImGui::InputScalar("Period Seconds", ImGuiDataType_U32, &payload.PeriodSeconds);
            ImGui::InputScalar("Duration Seconds", ImGuiDataType_U32, &payload.DurationSeconds);
            ImGui::InputText("FileName", filename, ADCS2_FILENAME_LEN);
            memcpy(payload.FileName, filename, ADCS2_FILENAME_LEN);

            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
    }
    return false;
}
