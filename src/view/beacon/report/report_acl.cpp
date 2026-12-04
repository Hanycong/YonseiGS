// View - Beacon 창 "Report" 탭: ACL 앱 리포트 (UELYSYS, GS_nuri5 1204)
//
// GS_nuri5 8a5a802 miman_imgui.cpp Report 탭의 REPORT_KIND_ACL_* case 를 옮긴 것 (행 이름/형식 그대로).
// NOOP / RESET_COUNTERS / DELETE_SESSION / SET_ROUTINE_HK_ENTRIES / SWITCH_INTERFACE / SET_DS_ROUTED_TLM_ID 는
// GS_nuri5 에도 화면 case 가 없어 기본 화면(원시 바이트)으로 간다 -> 여기서도 false.
// READ_TLM 은 받은 길이와 관계없이 sizeof(ACL_SampleTlm_Payload_t) 를 복사한다 (GS_nuri5 그대로, CLAUDE.md Known defects).
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "beacon_tabs.h"
#include "report_rows.h"

using namespace rpt5;

bool DrawAclReport(ReportCtx & c)
{
    ReportView_t & view = c.view;
    switch (view.kind)
    {
                case REPORT_KIND_ACL_GETSTATUS :
                {
                    ACL_StatusTlm_Payload_t p;
                    memcpy(&p, view.raw_bytes, sizeof(p));
                    RowFmt("Cmd Counter", "%" PRIu8, p.CmdCounter);
                    RowFmt("ErrCounter", "%" PRIu8, p.ErrCounter);
                    RowFmt("Interface", "%" PRIu8, p.Interface);
                    RowFmt("Routine Tlm Id 1", "%" PRIu8, p.RoutineTlmIds[0]);
                    RowFmt("Routine Tlm Id 2", "%" PRIu8, p.RoutineTlmIds[1]);
                    RowFmt("Routine Tlm Id 3", "%" PRIu8, p.RoutineTlmIds[2]);
                    RowFmt("Routed Tlm Id 1", "%" PRIu8, p.RoutedTlmIds[0]);
                    RowFmt("Routed Tlm Id 2", "%" PRIu8, p.RoutedTlmIds[1]);
                    RowFmt("Routine Cycles", "%" PRIu32, p.RoutineCycles);
                    RowFmt("Routine Fails", "%" PRIu32, p.RoutineFails);

                    int active = 0;
                    for (int i = 0; i < ACL_MISSION_MAX_SESSIONS; i++)
                        if (p.Session[i].SessionId != 0) active++;
                    RowFmt("Active Sessions", "%d / %d", active, ACL_MISSION_MAX_SESSIONS);

                    for (int i = 0; i < ACL_MISSION_MAX_SESSIONS; i++)
                    {
                        const ACL_SessionStatus_t &s = p.Session[i];
                        if (s.SessionId == 0) continue;   // 0 = free slot

                        char title[32];
                        snprintf(title, sizeof(title), "[Slot %d]", i);
                        HeaderRow(title);

                        RowFmt("Session Id",      "%" PRIu8,  s.SessionId);
                        RowFmt("Tlm Id",          "%" PRIu8,  s.TlmId);
                        RowFmt("Output",          "%" PRIu8,  s.Output);
                        RowFmt("Interval Ticks",  "%" PRIu16, s.IntervalTicks);
                        RowFmt("Count",           "%" PRIu16, s.Count);
                        RowFmt("Duration Ticks",  "%" PRIu32, s.DurationTicks);
                        RowFmt("Requests",        "%" PRIu32, s.Requests);
                        RowFmt("Fails",           "%" PRIu32, s.Fails);
                        RowFmt("Last Status",     "%" PRId32, s.LastStatus);
                        if (s.DurationTicks != 0)
                            RowFmt("Ticks Left",  "%" PRIu32, s.TicksLeft);
                        else
                            RowText("Ticks Left", "- (no duration)");
                    }

                    return true;
                }

                case REPORT_KIND_ACL_STARTSESSION :
                {
                    uint8_t p;
                    memcpy(&p, view.raw_bytes, sizeof(p));
                    RowFmt("Session Id", "%" PRIu8, p);
                    return true;
                }

                case REPORT_KIND_ACL_DELETEALLSESSION :
                {
                    uint8_t p;
                    memcpy(&p, view.raw_bytes, sizeof(p));
                    RowFmt("Count", "%" PRIu8, p);
                    return true;
                }

                case REPORT_KIND_ACL_READTLM :
                {
                    ACL_SampleTlm_Payload_t p;
                    memcpy(&p, view.raw_bytes, sizeof(p));

                    const uint16_t avail = (view.raw_size > sizeof(p.Head)) ? (uint16_t)(view.raw_size - sizeof(p.Head)) : 0;
                    const uint16_t n     = (p.Head.Length < avail) ? p.Head.Length : avail;

                    RowText("Type", "ACL READ_TLM report");
                    RowFmt("Session Id", "%" PRIu8 "%s", p.Head.SessionId, p.Head.SessionId == 0 ? " (READ_TLM)" : "");
                    RowFmt("Tlm Id",     "%" PRIu8, p.Head.TlmId);
                    RowFmt("Length",     "%" PRIu16 " B", p.Head.Length);
                    RowFmt("Seq",        "%" PRIu32, p.Head.Seq);
                    if (p.Head.Length != avail)
                        RowFmt("Warning", "Length mismatch (header %u B, received %u B)", (unsigned)p.Head.Length, (unsigned)avail);
                    if (n > 0)
                        RowArr_Hex("TLM Data", p.Data, n, 16);
                    else
                        RowText("TLM Data", "-");
                    return true;
                }

    default:
        return false;
    }
}
