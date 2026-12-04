// View - 명령 생성기 입력 폼: BEE1012 ttc (명령 번호 1100~1128: BEE1012, 3000~3028: UELYSYS 와 공용, 3000, 3001, 3010, 3011, 3012, 3013, 3014, 3015, 3016, 3017, 3018, 3019, 3020, 3021, 3022, 3023, 3024, 3025, 3026, 3027, 3028)
//
// 누리호 5차 GS(GS_nuri5) DrawCmdGeneratorBody 의 case 를 내용 그대로 옮긴 것.
// 송신은 svc_tx(WaitTx/SendUplink), TC 패킷 기록은 업링크 스레드가 한다. 처리한 명령이면 true.
#include <pthread.h>
#include <arpa/inet.h>
#include <math.h>
#include <stdlib.h>
#include <fstream>
#include <sstream>
#include <inttypes.h>
#include <string.h>
#include <string>
#include <vector>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "YonseiGS_config.h"
#include "mission_defs.h"
#include "YonseiGS_imgui.h"
#include "YonseiGS_coms.h"
#include "svc_tx.h"
#include "telecommand_sender.h"
#include "ccsds_cmd.h"
#include "sat_mode.h"
#include "cmdgen5_common.h"
#include "cmdgen_forms.h"
#include "noarg_form.h"

using namespace std;

extern StateCheckUnit State;
extern Console console;
extern Command * command;
extern Setup * setup;
extern uint16_t gen_fnccode;
extern bool raw_data;

// 인자 없는 명령 (머리 8바이트뿐): { 명령 번호, 기본 MID, 기본 CC, 위젯 ID 꼬리표 }. 폼은 noarg_form 이 그린다
static mim::ui::NoArgCommandForm kNoArgForms[] = {
    // BEE1012 ttc (GS_nuri5 1204: BEE1012 메뉴의 ttc 는 3000번대 대신 1100번대, MID 는 UELYSYS 와 같은 0x1880)
    {  1100, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_NOOP_CC,                      "##direct_1000" },
    {  1101, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESET_COUNTERS_CC,            "##direct_1001" },
    {  1102, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_REPORT_CC,                    "##direct_1002" },
    {  1110, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_TIMELINE_HK_CC,           "##direct_1010" },
    {  1111, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESET_TIMELINE_HK_CC,         "##direct_1011" },
    {  1112, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_PENDING_ENTRY_COUNT_CC,   "##direct_1112" },
    {  1113, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_NEXT_ENTRY_ID_CC,         "##direct_1113" },
    {  1114, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_NEXT_EXEC_TIME_CC,        "##direct_1114" },
    {  1119, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_DELETE_ALL_ENTRIES_CC,        "##direct_1119" },
    {  1122, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_PAUSE_TIMELINE_PROCESSING_CC, "##direct_1122" },
    {  1123, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESUME_TIMELINE_PROCESSING_CC, "##direct_1123" },
    {  1127, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_PLUMB_PURGE_TIMELINE_CC,      "##direct_1127" },
    // UELYSYS ttc
    {  3000, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_NOOP_CC,                       "##direct_3000" },
    {  3001, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESET_COUNTERS_CC,             "##direct_3001" },
    {  3002, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_REPORT_CC,                     "##direct_3002" },   // GS_nuri5 1204
    {  3010, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_TIMELINE_HK_CC,            "##direct_3010" },
    {  3011, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESET_TIMELINE_HK_CC,          "##direct_3011" },
    {  3012, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_PENDING_ENTRY_COUNT_CC,    "##direct_3012" },
    {  3013, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_NEXT_ENTRY_ID_CC,          "##direct_3013" },
    {  3014, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_GET_NEXT_EXEC_TIME_CC,         "##direct_3014" },
    {  3019, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_DELETE_ALL_ENTRIES_CC,         "##direct_3019" },
    {  3022, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_PAUSE_TIMELINE_PROCESSING_CC,  "##direct_3022" },
    {  3023, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_RESUME_TIMELINE_PROCESSING_CC, "##direct_3023" },
    {  3027, UELYSYS_TTC_CMD_ID, UELYSYS_TTC_PLUMB_PURGE_TIMELINE_CC,       "##direct_3027" },
};

bool DrawBee1012TtcForms(uint16_t fnccode)
{
    if (mim::ui::DrawNoArgForm(kNoArgForms, fnccode))
        return true;

    switch (fnccode)
    {
        // ---- BEE1012 ttc 1100번대 (GS_nuri5 1204). 3000번대 UELYSYS 폼과 같고 1115/1116/1125 만 BEE1012 구조체 ----
        case 1115: {
            static BEE1012_TTC_InsertAbsCmdEntryCmd_t cmd = {0};   // BEE1012 구조체 (명령 최대 157 B)
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_INSERT_ABS_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1115", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1115", ImGuiDataType_U8, &fnccode);
            static char command_hex[2048] = {};
            ImGui::InputScalar("ExecutionTimeAbsolute", ImGuiDataType_U32, &cmd.ExecutionTimeAbsolute);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            ImGui::InputScalar("CommandSize", ImGuiDataType_U16, &cmd.CommandSize);
            ImGui::InputTextMultiline("Command hex", command_hex, sizeof(command_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Command, sizeof(cmd.Command), command_hex);
            if (ImGui::Button("Generate CMD##direct_1115")) {
                // GS_nuri5 1204: CommandSize 는 누를 때만 hex 바이트 수로 줄이고 알린다
                if (cmd.CommandSize > copied) {
                    cmd.CommandSize = (uint16_t)copied;
                    console.AddLog("Cmd Size Mismatch : Correct size to %d", (int)copied);
                }
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1116: {
            static BEE1012_TTC_InsertRelCmdEntryCmd_t cmd = {0};   // BEE1012 구조체 (명령 최대 157 B)
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_INSERT_REL_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1116", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1116", ImGuiDataType_U8, &fnccode);
            static char command_hex[2048] = {};
            ImGui::InputScalar("ExecutionTimeRelative", ImGuiDataType_U16, &cmd.ExecutionTimeRelative);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            ImGui::InputScalar("CommandSize", ImGuiDataType_U16, &cmd.CommandSize);
            ImGui::InputTextMultiline("Command hex", command_hex, sizeof(command_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Command, sizeof(cmd.Command), command_hex);
            if (ImGui::Button("Generate CMD##direct_1116")) {
                if (cmd.CommandSize > copied) {
                    cmd.CommandSize = (uint16_t)copied;
                    console.AddLog("Cmd Size Mismatch : Correct size to %d", (int)copied);
                }
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1117: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_DELETE_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1117", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1117", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_1117")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1118: {
            UELYSYS_TTC_DeleteGroupCmd_t &cmd = command5->uelysys_ttc_deletegroupcmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_DELETE_CMD_GROUP_CC);
            ImGui::InputScalar("msgid##direct_1118", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1118", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_1118")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1120: {
            UELYSYS_TTC_ExecuteEntryCmd_t &cmd = command5->uelysys_ttc_executeentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_EXECUTE_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1120", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1120", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::Checkbox("PersistentExecution", &cmd.PersistentExecution);
            if (ImGui::Button("Generate CMD##direct_1120")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1121: {
            UELYSYS_TTC_ExecuteGroupCmd_t &cmd = command5->uelysys_ttc_executegroupcmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_EXECUTE_CMD_GROUP_CC);
            ImGui::InputScalar("msgid##direct_1121", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1121", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::Checkbox("PersistentExecution", &cmd.PersistentExecution);
            if (ImGui::Button("Generate CMD##direct_1121")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1124: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_INIT_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1124", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1124", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_1124")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1125: {
            static BEE1012_TTC_PlumbEntryWriteCmd_t cmd = {0};   // BEE1012 구조체 (명령 최대 157 B)
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_WRITE_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3025", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3025", ImGuiDataType_U8, &fnccode);
            static char data_hex[1024] = {};
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("Offset", ImGuiDataType_U16, &cmd.Offset);
            ImGui::InputScalar("ChunkSize", ImGuiDataType_U16, &cmd.ChunkSize);
            ImGui::InputTextMultiline("Data hex", data_hex, sizeof(data_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Data, sizeof(cmd.Data), data_hex);
            if (cmd.ChunkSize > copied) {
                cmd.ChunkSize = (uint16_t)copied;
                console.AddLog("Chunk Size Mismatch : Correct size to %d", (int)copied);
            }
            if (ImGui::Button("Generate CMD##direct_3025")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1126: {
            UELYSYS_TTC_PlumbEntryFinalizeCmd_t &cmd = command5->uelysys_ttc_plumbfinalizecmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_FINALIZE_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1126", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1126", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("TimeTag", ImGuiDataType_U32, &cmd.TimeTag);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("CmdSize", ImGuiDataType_U16, &cmd.CmdSize);
            ImGui::InputScalar("TimeTagType", ImGuiDataType_U8, &cmd.TimeTagType);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            if (ImGui::Button("Generate CMD##direct_1126")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 1128: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_DELETE_RESERVED_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_1128", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_1128", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_1128")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }

        // ---- UELYSYS ttc 3000번대 ----
        case 3015: {
            UELYSYS_TTC_InsertAbsCmdEntryCmd_t &cmd = command5->uelysys_ttc_insertabscmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_INSERT_ABS_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3015", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3015", ImGuiDataType_U8, &fnccode);
            static char command_hex[2048] = {};
            ImGui::InputScalar("ExecutionTimeAbsolute", ImGuiDataType_U32, &cmd.ExecutionTimeAbsolute);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            ImGui::InputScalar("CommandSize", ImGuiDataType_U16, &cmd.CommandSize);
            ImGui::InputTextMultiline("Command hex", command_hex, sizeof(command_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Command, sizeof(cmd.Command), command_hex);
            if (ImGui::Button("Generate CMD##direct_3015")) {
                // GS_nuri5 1204: CommandSize 는 누를 때만 hex 바이트 수로 줄이고 알린다
                if (cmd.CommandSize > copied) {
                    cmd.CommandSize = (uint16_t)copied;
                    console.AddLog("Cmd Size Mismatch : Correct size to %d", (int)copied);
                }
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3016: {
            UELYSYS_TTC_InsertRelCmdEntryCmd_t &cmd = command5->uelysys_ttc_insertrelcmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_INSERT_REL_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3016", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3016", ImGuiDataType_U8, &fnccode);
            static char command_hex[2048] = {};
            ImGui::InputScalar("ExecutionTimeRelative", ImGuiDataType_U16, &cmd.ExecutionTimeRelative);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            ImGui::InputScalar("CommandSize", ImGuiDataType_U16, &cmd.CommandSize);
            ImGui::InputTextMultiline("Command hex", command_hex, sizeof(command_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Command, sizeof(cmd.Command), command_hex);
            if (cmd.CommandSize > copied) cmd.CommandSize = (uint16_t)copied;
            if (ImGui::Button("Generate CMD##direct_3016")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3017: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_DELETE_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3017", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3017", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_3017")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3018: {
            UELYSYS_TTC_DeleteGroupCmd_t &cmd = command5->uelysys_ttc_deletegroupcmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_DELETE_CMD_GROUP_CC);
            ImGui::InputScalar("msgid##direct_3018", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3018", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_3018")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3020: {
            UELYSYS_TTC_ExecuteEntryCmd_t &cmd = command5->uelysys_ttc_executeentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_EXECUTE_CMD_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3020", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3020", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::Checkbox("PersistentExecution", &cmd.PersistentExecution);
            if (ImGui::Button("Generate CMD##direct_3020")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3021: {
            UELYSYS_TTC_ExecuteGroupCmd_t &cmd = command5->uelysys_ttc_executegroupcmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_EXECUTE_CMD_GROUP_CC);
            ImGui::InputScalar("msgid##direct_3021", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3021", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::Checkbox("PersistentExecution", &cmd.PersistentExecution);
            if (ImGui::Button("Generate CMD##direct_3021")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3024: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_INIT_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3024", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3024", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_3024")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3025: {
            UELYSYS_TTC_PlumbEntryWriteCmd_t &cmd = command5->uelysys_ttc_plumbwritecmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_WRITE_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3025", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3025", ImGuiDataType_U8, &fnccode);
            static char data_hex[1024] = {};
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("Offset", ImGuiDataType_U16, &cmd.Offset);
            ImGui::InputScalar("ChunkSize", ImGuiDataType_U16, &cmd.ChunkSize);
            ImGui::InputTextMultiline("Data hex", data_hex, sizeof(data_hex), ImVec2(0, ImGui::GetTextLineHeight() * 4));
            size_t copied = UelysysCopyHexBytes(cmd.Data, sizeof(cmd.Data), data_hex);
            if (cmd.ChunkSize > copied) cmd.ChunkSize = (uint16_t)copied;
            if (ImGui::Button("Generate CMD##direct_3025")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }
        case 3026: {
            UELYSYS_TTC_PlumbEntryFinalizeCmd_t &cmd = command5->uelysys_ttc_plumbfinalizecmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_FINALIZE_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3026", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3026", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            ImGui::InputScalar("TimeTag", ImGuiDataType_U32, &cmd.TimeTag);
            ImGui::InputScalar("StalenessThreshold", ImGuiDataType_U16, &cmd.StalenessThreshold);
            ImGui::InputScalar("CmdSize", ImGuiDataType_U16, &cmd.CmdSize);
            ImGui::InputScalar("TimeTagType", ImGuiDataType_U8, &cmd.TimeTagType);
            ImGui::InputScalar("ExecutionType", ImGuiDataType_U8, &cmd.ExecutionType);
            if (ImGui::Button("Generate CMD##direct_3026")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(cmd), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, (sizeof(cmd)), MIM_PT_TMTC_TEST);
            }
            break;
        }

        case 3028: {
            UELYSYS_TTC_DeleteEntryCmd_t &cmd = command5->uelysys_ttc_deleteentrycmd;
            static uint16_t msgid = (uint16_t)(UELYSYS_TTC_CMD_ID);
            static uint8_t fnccode = (uint8_t)(UELYSYS_TTC_PLUMB_DELETE_RESERVED_ENTRY_CC);
            ImGui::InputScalar("msgid##direct_3028", ImGuiDataType_U16, &msgid);
            ImGui::InputScalar("fnccode##direct_3028", ImGuiDataType_U8, &fnccode);
            ImGui::InputScalar("EntryId", ImGuiDataType_U16, &cmd.EntryId);
            ImGui::InputScalar("GroupId", ImGuiDataType_U16, &cmd.GroupId);
            if (ImGui::Button("Generate CMD##direct_3028")) {
                WriteSystemName(msgid);
                mim::tc::EncodeCfeCommand16(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), msgid, fnccode);
                mim::tc::SendTelecommand(&cmd, sizeof(UELYSYS_TTC_DeleteEntryCmd_t), MIM_PT_TMTC_TEST);
            }
            break;
        }
        // ==================== meow ====================
    default:
        return false;
    }
    return true;
}
