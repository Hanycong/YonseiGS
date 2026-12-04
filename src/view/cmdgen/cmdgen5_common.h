// View - 명령 생성기 5차 위성(BEE1012/UELYSYS/SD1-SAT) 폼 공용
//
// 누리호 5차 GS(GS_nuri5) 명령 생성기에서 여러 폼이 같이 쓰던 것:
//   Command5     : 폼이 입력값을 담는 명령 구조체 버퍼 (GS_nuri5 의 Command 와 같은 구성).
//                  BEE-1000 폼의 command 와 따로 두어 위성끼리 입력값이 섞이지 않게 한다
//   crc32_compute / BuildAIOBCDataChunkCommand : BEE1012 AIOBC
//   UelysysCopyHexBytes : 16진수 문자열 -> 바이트 (TTC 내장 명령, MEOW, ROMA SHOUT)
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>

#include "YonseiGS_config.h"
#include "mission_defs.h"

typedef struct {
    UELYSYS_NoArgCmd_t                            uelysys_noargcmd;
    UELYSYS_U32ArgCmd_t                           uelysys_u32argcmd;
    UELYSYS_TTC_InsertAbsCmdEntryCmd_t            uelysys_ttc_insertabscmd;
    UELYSYS_TTC_InsertRelCmdEntryCmd_t            uelysys_ttc_insertrelcmd;
    UELYSYS_TTC_DeleteEntryCmd_t                  uelysys_ttc_deleteentrycmd;
    UELYSYS_TTC_DeleteGroupCmd_t                  uelysys_ttc_deletegroupcmd;
    UELYSYS_TTC_ExecuteEntryCmd_t                 uelysys_ttc_executeentrycmd;
    UELYSYS_TTC_ExecuteGroupCmd_t                 uelysys_ttc_executegroupcmd;
    UELYSYS_TTC_PlumbEntryWriteCmd_t              uelysys_ttc_plumbwritecmd;
    UELYSYS_TTC_PlumbEntryFinalizeCmd_t           uelysys_ttc_plumbfinalizecmd;
    UELYSYS_MEOW_ShellExecSyncCmd_t               uelysys_meow_shellexecsynccmd;
    SD1SAT_MEOW_ShellExecSyncCmd_t                sd1sat_meow_shellexecsynccmd;
    UELYSYS_MEOW_ShellExecAsyncCmd_t              uelysys_meow_shellexecasynccmd;
    UELYSYS_MEOW_ShellPollCmd_t                   uelysys_meow_shellpollcmd;
    UELYSYS_MEOW_ShellKillCmd_t                   uelysys_meow_shellkillcmd;
    UELYSYS_MEOW_ShellExecSyncForceCmd_t          uelysys_meow_shellexecsyncforcecmd;
    UELYSYS_MEOW_ShellExecAsyncForceCmd_t         uelysys_meow_shellexecasyncforcecmd;
    UELYSYS_MEOW_FileReadCmd_t                    uelysys_meow_filereadcmd;
    UELYSYS_MEOW_FileWriteCmd_t                   uelysys_meow_filewritecmd;
    SD1SAT_MEOW_FileWriteCmd_t                    sd1sat_meow_filewritecmd;
    UELYSYS_MEOW_FilePathCmd_t                    uelysys_meow_filepathcmd;
    UELYSYS_MEOW_FileSrcDstCmd_t                  uelysys_meow_filesrcdstcmd;
    UELYSYS_MEOW_FileTailCmd_t                    uelysys_meow_filetailcmd;
    UELYSYS_MEOW_SysShutdownCmd_t                 uelysys_meow_sysshutdowncmd;
    UELYSYS_MEOW_SysForceKillCmd_t                uelysys_meow_sysforcekillcmd;
    UELYSYS_MEOW_SysTimeSetCmd_t                  uelysys_meow_systimesetcmd;
    SD1SAT_MEOW_SysTimeSetCmd_t                   sd1sat_meow_systimesetcmd;
    UELYSYS_MEOW_CspSetReadTimeoutCmd_t           uelysys_meow_cspsetreadtimeoutcmd;
    UELYSYS_MEOW_CspHandlerLoadCmd_t              uelysys_meow_csphandlerloadcmd;
    UELYSYS_MEOW_CspHandlerClearCmd_t             uelysys_meow_csphandlerclearcmd;
    UELYSYS_MEOW_CspSendCmd_t                     uelysys_meow_cspsendcmd;
    UELYSYS_MEOW_CspFtpCmd_t                      uelysys_meow_cspftpcmd;
    UELYSYS_MEOW_CspIfstatsCmd_t                  uelysys_meow_cspifstatscmd;
    UELYSYS_MEOW_CspRouteSetCmd_t                 uelysys_meow_csproutesetcmd;
    UELYSYS_MEOW_CspRerouteSetCmd_t               uelysys_meow_cspreroutesetcmd;
    UELYSYS_MEOW_CspRerouteClearCmd_t             uelysys_meow_csprerouteclearcmd;
    UELYSYS_UANT_AddrCmd_t                        uelysys_uant_addrcmd;
    UELYSYS_UANT_BurnChannelCmd_t                 uelysys_uant_burnchannelcmd;
    UELYSYS_STX_SetModuleIdCmd_t                  uelysys_stx_setmoduleidcmd;
    UELYSYS_STX_CREATEFILE_t                      uelysys_stx_createfilecmd;
    UELYSYS_STX_WRITEFILE_t                       uelysys_stx_writefilecmd;
    UELYSYS_STX_SENDFILE_t                        uelysys_stx_sendfilecmd;
    UELYSYS_PAYUEL_OBC_CamImageCmd_t              uelysys_obc_camimagecmd;
    UELYSYS_PAYUEL_OBC_ChunkDownloadCmd_t         uelysys_obc_chunkdownloadcmd;
    UELYSYS_PAYUEL_CAM_ShotCmd_t                  uelysys_cam_shotcmd;
    UELYSYS_PAYUEL_CAM_ImageCmd_t                 uelysys_cam_imagecmd;
    UELYSYS_PAYUEL_CAM_ChunkDownloadCmd_t         uelysys_cam_chunkdownloadcmd;
    UELYSYS_LGBAT_RequestDataCmd_t                uelysys_lgbat_requestdatacmd;
    UELYSYS_PAYUEL_AOS_WriteRegisterCmd_t         uelysys_aos_writeregistercmd;
    UELYSYS_PAYUEL_AOS_ReadRegisterCmd_t          uelysys_aos_readregistercmd;
    TO_DeleteCmd_t                                todeletecmd;
    TO_RenameCmd_t                                torenamecmd;
    EPS_NoopCmd_t                                 epsnoopcmd;
    EPS_ResetCountersCmd_t                        epsresetcounterscmd;
    EPS_P80_Power_If_Get_Cmd_t                    epsp80powerifgetcmd;
    EPS_P80_Power_If_Set_Cmd_t                    epsp80powerifsetcmd;
    EPS_P80_Power_If_List_Cmd_t                   epsp80poweriflistcmd;
    EPS_Get_HK_Cmd_t                              epsgethkcmd;
    EPS_Get_HK_All_Cmd_t                          epsgethkallcmd;
    EPS_P80_Gnd_Watchdog_Clear_Cmd_t              epsp80gndwatchdogclearcmd;
    EPS_P80_Gnd_Watchdog_Clear_All_Cmd_t          epsp80gndwatchdogclearallcmd;
    EPS_RParam_Get_Cmd_t                          epsrparamgetcmd;
    EPS_RParam_Set_Cmd_t                          epsrparamsetcmd;
    EPS_RParam_Get_Full_Table_Cmd_t               epsrparamgetfulltablecmd;
    EPS_RParam_Save_All_Cmd_t                     epsrparamsaveallcmd;
    EPS_RParam_Table_Save_Cmd_t                   epsrparamtablesavecmd;
    EPS_RParam_Table_Load_Cmd_t                   epsrparamtableloadcmd;
    EPS_RParam_Save_To_Store_Cmd_t                epsrparamsavetostorecmd;
    EPS_RParam_Load_From_Store_Cmd_t              epsrparamloadfromstorecmd;
    EPS_ReportBcnCmd_t                            epsreportbcncmd;
    EPS_CSP_Ping_Cmd_t                            epscsppingcmd;
    EPS_CSP_Reboot_Cmd_t                          epscsprebootcmd;
    EPS_CSP_PS_Cmd_t                              epscsppscmd;
    EPS_CSP_MemFree_Cmd_t                         epscspmemfreecmd;
    EPS_CSP_BufFree_Cmd_t                         epscspbuffreecmd;
    EPS_CSP_Uptime_Cmd_t                          epscspuptimecmd;
    GPIO_Dep1EnOnCmd_t                            gpiodep1enoncmd;
    GPIO_Dep1EnOffCmd_t                           gpiodep1enoffcmd;
    GPIO_Dep2EnOnCmd_t                            gpiodep2enoncmd;
    GPIO_Dep2EnOffCmd_t                           gpiodep2enoffcmd;
    GPIO_SpInRead5sCmd_t                          gpiospinread5scmd;
    ADCS_NoopCmd_t                                adcsnoopcmd;
    ADCS_ResetCountersCmd_t                       adcsresetcounterscmd;
    ADCS_InterfaceTransportCmd_t                  adcsinterfacetransportcmd;
    ADCS_GpioEnHighCmd_t                          adcsgpioenhighcmd;
    ADCS_GpioEnLowCmd_t                           adcsgpioenlowcmd;
    ADCS_GpioBootHighCmd_t                        adcsgioboothighcmd;
    ADCS_GpioBootLowCmd_t                         adcsgiobootlowcmd;
    ADCS_ExitBootLoaderCmd_t                      adcsexitbootloadercmd;
    ADCS_ResetCmd_t                               adcsresetcmd;
    ADCS_CurrentUnixTimeCmd_t                     adcscurrentunixtimecmd;
    ADCS_ErrorLogSettingCmd_t                     adcserrorlogsettingcmd;
    ADCS_PersistConfigCmd_t                       adcspersistconfigcmd;
    ADCS_ControlEstimationModeCmd_t               adcscontrolestimationmodecmd;
    ADCS_DisableMagRwlMntMngCmd_t                 adcsdisablemagrwlmntmngcmd;
    ADCS_ReferenceIRCVectorCmd_t                  adcsreferenceircvectorcmd;
    ADCS_ReferenceLLHTargetCmd_t                  adcsreferencellhtargetcmd;
    ADCS_OrbitModeCmd_t                           adcsorbitmodecmd;
    ADCS_MagDeployCmd_t                           adcsmagdeploycmd;
    ADCS_ReferenceRPYvaluesCmd_t                  adcsreferencerpyvaluescmd;
    ADCS_OpenLoopCmdMTQCmd_t                      adcsopenloopcmdmtqcmd;
    ADCS_PowerStateCmd_t                          adcspowerstatecmd;
    ADCS_RunModeCmd_t                             adcsrunmodecmd;
    ADCS_ControlModeCmd_t                         adcscontrolmodecmd;
    ADCS_WhlConfigCmd_t                           adcswhlconfigcmd;
    ADCS_SatConfigCmd_t                           adcssatconfigcmd;
    ADCS_ControllerConfig_t                       adcscontrollerconfigcmd;
    ADCS_Mag0MMTCalibConfigCmd_t                  adcsmag0mmtcalibconfigcmd;
    ADCS_DefaultModeConfigCmd_t                   adcsdefaultmodeconfigcmd;
    ADCS_MountingConfigCmd_t                      adcsmountingconfigcmd;
    ADCS_Mag1MMTCalibConfigCmd_t                  adcsmag1mmtcalibconfigcmd;
    ADCS_EstimatorConfigCmd_t                     adcsestimatorconfigcmd;
    ADCS_SatOrbitParamConfigCmd_t                 adcssatorbitparamconfigcmd;
    ADCS_NodeSelectionConfigCmd_t                 adcsnodeselectionconfigcmd;
    ADCS_MTQConfigCmd_t                           adcsmtqconfigcmd;
    ADCS_EstimationModeCmd_t                      adcsestimationmodecmd;
    ADCS_OperationalStateCmd_t                    adcsoperationalstatecmd;
    ADCS_MagSensingElmConfigCmd_t                 adcsmagsensingelmconfigcmd;
    ADCS_UnsolicitTlmMsgSetupCmd_t                adcsunsolicittlmmsgsetupcmd;
    ADCS_UnsolicitEventMsgSetupCmd_t              adcsunsoliciteventmsgsetupcmd;
    ADCS_InitiateEventLogTransferCmd_t            adcsinitiateeventlogtransfercmd;
    ADCS_GetErrorLogSettingCmd_t                  adcsgeterrorlogsettingcmd;
    ADCS_GetCurrentUnixTimeCmd_t                  adcsgetcurrentunixtimecmd;
    ADCS_GetPersistConfigDiagnosticCmd_t          adcsgetpersistconfigdiagnosticcmd;
    ADCS_GetCommunicationStatusCmd_t              adcsgetcommunicationstatuscmd;
    ADCS_GetControlEstimationModeCmd_t            adcsgetcontrolestimationmodecmd;
    ADCS_GetReferenceIRCVectorCmd_t               adcsgetreferenceircvectorcmd;
    ADCS_GetReferenceLLHTargetCmd_t               adcsgetreferencellhtargetcmd;
    ADCS_GetOrbitModeCmd_t                        adcsgetorbitmodecmd;
    ADCS_GetHealthTlmMMTCmd_t                     adcsgethealthtlmmmtcmd;
    ADCS_GetRawCubeSenseSunCmd_t                  adcsgetrawcubesensesuncmd;
    ADCS_GetReferenceRPYvaluesCmd_t               adcsgetreferencerpyvaluescmd;
    ADCS_GetOpenLoopCmdMTQCmd_t                   adcsgetopenloopcmdmtqcmd;
    ADCS_GetPowerStateCmd_t                       adcsgetpowerstatecmd;
    ADCS_GetRunModeCmd_t                          adcsgetrunmodecmd;
    ADCS_GetControlModeCmd_t                      adcsgetcontrolmodecmd;
    ADCS_GetWhlConfigCmd_t                        adcsgetwhlconfigcmd;
    ADCS_GetSatelliteConfigCmd_t                  adcsgetsatelliteconfigcmd;
    ADCS_GetControllerConfigCmd_t                 adcsgetcontrollerconfigcmd;
    ADCS_GetMag0MMTCalibConfigCmd_t               adcsgetmag0mmtcalibconfigcmd;
    ADCS_GetDefaultModeConfigCmd_t                adcsgetdefaultmodeconfigcmd;
    ADCS_GetMountingConfigCmd_t                   adcsgetmountingconfigcmd;
    ADCS_GetMag1MMTCalibConfigCmd_t               adcsgetmag1mmtcalibconfigcmd;
    ADCS_GetEstimatorConfigCmd_t                  adcsgetestimatorconfigcmd;
    ADCS_GetSatOrbitParamConfigCmd_t              adcsgetsatorbitparamconfigcmd;
    ADCS_GetNodeSelectionConfigCmd_t              adcsgetnodeselectionconfigcmd;
    ADCS_GetMTQConfigCmd_t                        adcsgetmtqconfigcmd;
    ADCS_GetEstimationModeCmd_t                   adcsgetestimationmodecmd;
    ADCS_GetOperationalStateCmd_t                 adcsgetoperationalstatecmd;
    ADCS_GetRawCSSSensorCmd_t                     adcsgetrawcsssensorcmd;
    ADCS_GetRawGYRSensorCmd_t                     adcsgetrawgyrsensorcmd;
    ADCS_GetCalibratedGYRSensorCmd_t              adcsgetcalibratedgyrsensorcmd;
    ADCS_GetMagSensingElmConfigCmd_t              adcsgetmagsensingelmconfigcmd;
    ADCS_GetTlmLogInclMaskCmd_t                   adcsgettlmloginclmaskcmd;
    ADCS_GetUnsolicitTlmMsgSetupCmd_t             adcsgetunsolicittlmmsgsetupcmd;
    ADCS_GetUnsolicitEventMsgSetupCmd_t           adcsgetunsoliciteventmsgsetupcmd;
    ADCS_GetEventLogStatusReponseCmd_t            adcsgeteventlogstatusresponsecmd;
    ADCS_GetPortMapCmd_t                          adcsgetportmapcmd;
    ADCS_SequenceCmdDetumblingCmd_t               adcsseqdetumblingcmd;
    ADCS_SequenceCmdGNDpointingCmd_t              adcsseqgndpointingcmd;
    ADCS_SequenceCmdVpointingCmd_t                adcsseqvpointingcmd;
    ADCS_SequenceCmdKSCpointingCmd_t              adcsseqkscpointingcmd;
    ADCS_SequenceCmdLGCpointingCmd_t              adcsseqlgcpointingcmd;
    ADCS_SequenceCmdRPYpointingCmd_t              adcsseqrpypointingcmd;
    ADCS_ErrorLogClearCmd_t                       adcserrorlogclearcmd;
    ADCS_GetCurrentUnixTimeCmd_t                  adcsgetcurrentunixtimeinternalcmd;
    ADCS_SendHkCmd_t                              adcssendhkcmd;
    ADCS_SendBcnCmd_t                             adcssendbcncmd;
    TO_LAB_NoopCmd_t                              tolabnoopcmd;
    TO_LAB_ResetCountersCmd_t                     tolabresetcounterscmd;
    TO_LAB_AddPacket5Cmd_t                        tolabaddpacketcmd;
    TO_LAB_SendDataTypesCmd_t                     tolabsenddatatypescmd;
    TO_LAB_RemovePacketCmd_t                      tolabremovepacketcmd;
    TO_LAB_RemoveAllCmd_t                         tolabremoveallcmd;
    TO_LAB_EnableOutputIpCmd_t                    tolabenableoutputcmd;
    FTP_sendfileCmd_t                             ftpsendfilecmd;
    FTP_filenameCmd_t                             ftpfilenamecmd;
    FTP_dirlistpktCmd_t                           ftpdirlistpktcmd;
    PAYBEE_KISSCAM_NoopCmd_t                      paybee_kisscamnoopcmd;
    PAYBEE_KISSCAM_ResetCountersCmd_t             paybee_kisscamresetcounterscmd;
    PAYBEE_KISSCAM_PingCmd_t                      paybee_kisscampingcmd;
    PAYBEE_KISSCAM_SetModeCmd_t                   paybee_kisscamsetmodecmd;
    PAYBEE_KISSCAM_MemoryStatusCmd_t              paybee_kisscammemorystatuscmd;
    PAYBEE_KISSCAM_SetExposureCmd_t               paybee_kisscamsetexposurecmd;
    PAYBEE_KISSCAM_CaptureCmd_t                   paybee_kisscamcapturecmd;
    PAYBEE_KISSCAM_DownloadCmd_t                  paybee_kisscamdownloadcmd;
    PAYBEE_KISSCAM_ReadRegisterCmd_t              paybee_kisscamreadregistercmd;
    PAYBEE_KISSCAM_WriteRegisterCmd_t             paybee_kisscamwriteregistercmd;
    PAYBEE_KISSCAM_DownloadAllCmd_t               paybee_kisscamdownloadallcmd;
    PAYBEE_KISSCAM_ImageCompressCmd_t             paybee_kisscamimagecompresscmd;
    AIOBC_HealthChckCmd_t                         aiobchealthchckcmd;
    AIOBC_DataChunkCmd_t                          aiobcdatachunkcmd;
    AIOBC_AIModeCmd_t                             aiobcaimodecmd;
    AIOBC_DataEndCmd_t                            aiobcdataend;
    AIOBC_FDIRCmd_t                               aiobcfdircmd;
    PAYUEL_ROMA_NoopCmd_t                         romanoopcmd;
    PAYUEL_ROMA_ResetCountersCmd_t                romaresetcountercmd;
    PAYUEL_ROMA_CommTestCmd_t                     romacommtestcmd;
    PAYUEL_ROMA_GetSpecificLineCmd_t              romagetspcificlinecmd;
    PAYUEL_ROMA_GetMultipleLinesCmd_t             romagetmultiplelinescmd;
    PAYUEL_ROMA_GetLatestLineCmd_t                romagetlatestlinecmd;
    PAYUEL_ROMA_GetLatestNLinesCmd_t              romagetlatestNlinescmd;
    PAYUEL_ROMA_ClearAllLinesCmd_t                romaclearalllinescmd;
    PAYUEL_ROMA_SetRouteDefaultCmd_t              romasetroutedefaultcmd;
    PAYUEL_ROMA_ResetRouteCmd_t                   romaresetroutecmd;
    PAYUEL_ROMA_LoadRouteCmd_t                    romaloadroutecmd;
    PAYUEL_ROMA_SaveRouteCmd_t                    romasaveroutecmd;
    PAYUEL_ROMA_SendRouteCmd_t                    romasendroutecmd;
    PAYUEL_ROMA_SetRouteCmd_t                     romasetroutecmd;
    PAYUEL_ROMA_ParGetCmd_t                       romapargetcmd;
    PAYUEL_ROMA_ParSetCmd_t                       romaparsetcmd;
    PAYUEL_ROMA_ParDefaultsCmd_t                  romapardefaultscmd;
    PAYUEL_ROMA_ParSaveCmd_t                      romaparsavecmd;
    PAYUEL_ROMA_ParRestoreCmd_t                   romaparrestorecmd;
    PAYUEL_ROMA_ParLoadCmd_t                      romaparloadcmd;
    PAYUEL_ROMA_ParSetOOBCmd_t                    romaparsetOOBcmd;
    PAYUEL_ROMA_SendCommandCmd_t                  romasendcommandcmd;
    PAYUEL_ROMA_SendMsgCmd_t                      romasendmsgcmd;
    PAYUEL_ROMA_SyncRxCmd_t                       romasyncrxcmd;
    PAYUEL_ROMA_SyncTxCmd_t                       romasynctxcmd;
    PAYUEL_ROMA_PayInitCmd_t                      romapayinitcmd;
    PAYUEL_LGPM_NoopCmd_t                         lgpmnoopcmd;
    PAYUEL_LGPM_ResetCountersCmd_t                lgpmresetcountercmd;
    PAYUEL_LGPM_MCU_ALIVE_CHECK_Cmd_t             lgpmmcualivecheckcmd;
    PAYUEL_LGPM_3V3_PWR_ON_Cmd_t                  lgpm3v3pwroncmd;
    PAYUEL_LGPM_3V3_PWR_OFF_Cmd_t                 lgpm3v3pwroffcmd;
    PAYUEL_LGPM_MAIN_BOOST_SW_ON_Cmd_t            lgpmmainboostswoncmd;
    PAYUEL_LGPM_MAIN_BOOST_SW_OFF_Cmd_t           lgpmmainboostswoffcmd;
    PAYUEL_LGPM_SUB_BOOST_SW_ON_Cmd_t             lgpmsubboostswoncmd;
    PAYUEL_LGPM_SUB_BOOST_SW_OFF_Cmd_t            lgpmsubboostswoffcmd;
    PAYUEL_LGPM_V28_MAIN_ON_Cmd_t                 lgpmv28mainoncmd;
    PAYUEL_LGPM_V28_MAIN_OFF_Cmd_t                lgpmv28mainoffcmd;
    PAYUEL_LGPM_V28_SUB_ON_Cmd_t                  lgpmv28suboncmd;
    PAYUEL_LGPM_V28_SUB_OFF_Cmd_t                 lgpmv28suboffcmd;
    PAYUEL_LGPM_V12_MAIN_ON_Cmd_t                 lgpmv12mainoncmd;
    PAYUEL_LGPM_V12_MAIN_OFF_Cmd_t                lgpmv12mainoffcmd;
    PAYUEL_LGPM_PWR_SENSE_INFO_Cmd_t              lgpmpwrsenseinfocmd;
    PAYUEL_LGPM_PWR_SEQ_ON_Cmd_t                  lgpmpwrseqoncmd;
    PAYUEL_LGPM_PWR_SEQ_OFF_Cmd_t                 lgpmpwrseqoffcmd;
    PAYUEL_LGPM_RWA_CONTROL_idx1_Cmd_t            lgpmrwacontrolidx1cmd;
    PAYUEL_LGPM_RWA_CONTROL_idx2_Cmd_t            lgpmrwacontrolidx2cmd;
    PAYUEL_LGPM_RWA_CONTROL_idx3_Cmd_t            lgpmrwacontrolidx3cmd;
    PAYUEL_LGPM_RWA_PWR_ON_Cmd_t                  lgpmrwapwroncmd;
    PAYUEL_LGPM_RWA_PWR_OFF_Cmd_t                 lgpmrwapwroffcmd;
    PAYUEL_LGPM_RWA_SENSE_INFO_Cmd_t              lgpmrwasenseinfocmd;
    PAYUEL_LGPM_INTERVAL_PWR_SENSE_INFO_Cmd_t     lgpmintervalpwrsenseinfocmd;
} __attribute__((packed)) Command5;

extern Command5 * command5;

uint32_t crc32_compute(const uint8_t* data, std::size_t len);
bool BuildAIOBCDataChunkCommand(AIOBC_DataChunkCmd_t &cmd, uint16_t msgid, uint8_t fnccode,
                                uint16_t envelope_magic, uint16_t flags, uint16_t raw_data_length,
                                uint16_t chunk_seq, uint16_t total_chunks,
                                const std::vector<float> &row, uint32_t &chunk_crc32);
// AIOBC DATA CHUNK CSV (줄마다 float 34개)
std::vector<std::vector<float>> AIOBC_datachunk_parser(std::string path);
size_t UelysysCopyHexBytes(uint8_t *dst, size_t dst_size, const char *hex_text);
// 머리 8 B + payload 명령을 조립해 보낸다 (TC 로그에 앱 이름, 2바이트 길이, MIM_PT_TMTC_TEST).
// GS_nuri5 1204 의 ADCS2/ACL 폼이 case 마다 적던 조립 코드와 같은 바이트
void SendCfePayloadCommand5(uint16_t msgid, uint8_t fnccode, const void *payload, size_t payload_size);

// BEE1012/UELYSYS cFE 코어·THRUST·PAYYONSEI·SDR 표 기반 명령 (forms_cfe_table.cpp). 처리한 번호면 true
bool DrawBee1012CfeCommandEditor(int gui_index);
