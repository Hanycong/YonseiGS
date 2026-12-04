// View - 명령 생성기 입력 폼: UELYSYS ACL (명령 번호 12400~12409)
//
// 누리호 5차 GS(GS_nuri5 8a5a802) DrawCmdGeneratorBody 의 case 를 옮긴 것. 위젯 이름과 버튼 글자("Generate Cmd")는 그대로,
// 패킷 조립은 SendCfePayloadCommand5 / NoArgCommandForm 으로 (같은 바이트). ACL 의 MID 는 ADCS2 와 같은 0x1868.
// GS_nuri5 는 ACL 을 "All" 목록에 넣지 않지만 이 저장소는 "All" 에도 보인다 (docs/NURI5_UPDATE_1204.md §7).
#include <string.h>

#include "imgui.h"

#include "YonseiGS_config.h"
#include "mission_defs.h"
#include "cmdgen5_common.h"
#include "cmdgen_forms.h"
#include "noarg_form.h"

using mim::ui::NoArgCommandForm;

static NoArgCommandForm kNoArgForms[] = {
    { 12400, ACL_CMD_ID, ACL_NOOP_CC,                "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12401, ACL_CMD_ID, ACL_RESET_COUNTERS_CC,      "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12402, ACL_CMD_ID, ACL_GET_STATUS_CC,          "", NoArgCommandForm::kShort, "Generate Cmd" },
    { 12405, ACL_CMD_ID, ACL_DELETE_ALL_SESSIONS_CC, "", NoArgCommandForm::kShort, "Generate Cmd" },
};

// MID/CC 입력 두 칸 (모든 ACL 폼 공통)
static void MidCcInputs(uint16_t & msgid, uint8_t & fnccode)
{
    ImGui::InputScalar("msgid", ImGuiDataType_U16, &msgid);
    ImGui::InputScalar("fnccode", ImGuiDataType_U8, &fnccode);
}

bool DrawUelysysAclForms(uint16_t fnccode_id)
{
    if (mim::ui::DrawNoArgForm(kNoArgForms, fnccode_id))
        return true;

    switch (fnccode_id)
    {
        case 12403: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_START_SESSION_CC;
            static ACL_StartSession_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("Session ID", ImGuiDataType_U8, &payload.SessionId);
            ImGui::InputScalar("TlmId", ImGuiDataType_U8, &payload.TlmId);
            ImGui::InputScalar("Output", ImGuiDataType_U8, &payload.Output);
            ImGui::InputScalar("Interval Ticks", ImGuiDataType_U16, &payload.IntervalTicks);
            ImGui::InputScalar("Count", ImGuiDataType_U16, &payload.Count);
            ImGui::InputScalar("Duration Ticks", ImGuiDataType_U32, &payload.DurationTicks);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
        case 12404: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_DELETE_SESSION_CC;
            static ACL_DeleteSession_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("Session Id", ImGuiDataType_U8, &payload.SessionId);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
        case 12406: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_SET_ROUTINE_HK_ENTRIES_CC;
            static ACL_SetRoutineHkEntries_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("TlmId 1", ImGuiDataType_U8, &payload.TlmIds[0]);
            ImGui::InputScalar("TlmId 2", ImGuiDataType_U8, &payload.TlmIds[1]);
            ImGui::InputScalar("TlmId 3", ImGuiDataType_U8, &payload.TlmIds[2]);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
        case 12407: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_SWITCH_INTERFACE_CC;
            static ACL_SwitchInterface_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("Interface", ImGuiDataType_U8, &payload.Interface);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
        case 12408: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_READ_TLM_CC;
            static ACL_ReadTlm_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("TlmId", ImGuiDataType_U8, &payload.TlmId);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
        case 12409: {
            static uint16_t msgid = ACL_CMD_ID;
            static uint8_t fnccode = ACL_SET_DS_ROUTED_TLM_ID_CC;
            static ACL_SetDsRoutedTlmId_Payload_t payload = {0};
            MidCcInputs(msgid, fnccode);
            ImGui::InputScalar("Index", ImGuiDataType_U8, &payload.Index);
            ImGui::InputScalar("TlmId", ImGuiDataType_U8, &payload.TlmId);
            if (ImGui::Button("Generate Cmd"))
                SendCfePayloadCommand5(msgid, fnccode, &payload, sizeof(payload));
            return true;
        }
    }
    return false;
}
