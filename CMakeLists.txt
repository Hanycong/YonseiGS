CMAKE_MINIMUM_REQUIRED( VERSION 3.0.0 )
CMAKE_POLICY(SET CMP0072 OLD)

PROJECT(BEE-1000)

SET(CMAKE_VERBOSE_MAKEFILE TRUE)
# SET( CMAKE_C_FLAGS_DEBUG "-DDEBUG -DC_FLAGS" )
# SET( CMAKE_EE_LINKER_FLAGS_DEBUG "-DDEBUG -DLINKER_FLAGS" )

SET(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ./cmake)

SET(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
SET(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
SET(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
SET(OPENGL_GL_PREFERENCE LEGACY)
SET(CMAKE_CXX_STANDARD 17)

# add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
# add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

FIND_PACKAGE(Threads REQUIRED)
INCLUDE_DIRECTORIES( ${THREADS_INCLUDE_DIRS} )
LINK_LIBRARIES( Threads::Threads )

FIND_PACKAGE(CURL REQUIRED)
INCLUDE_DIRECTORIES(${CURL_INCLUDE_DIRS})
LINK_LIBRARIES(${CURL_LIBRARIES})

FIND_PACKAGE(glfw3 REQUIRED)
INCLUDE_DIRECTORIES( ${glfw3_INCLUDE_DIRS} )
LINK_LIBRARIES(glfw)

FIND_PACKAGE(OpenGL REQUIRED)
INCLUDE_DIRECTORIES( ${OpenGL_INCLUDE_DIRS} )
LINK_LIBRARIES(${OpenGL_LIBRARIES})

FIND_PACKAGE(GLEW REQUIRED)
INCLUDE_DIRECTORIES( ${GLEW_INCLUDE_DIRS} )
LINK_LIBRARIES(${GLEW_LIBRARIES})

FIND_PACKAGE(GLUT REQUIRED)
INCLUDE_DIRECTORIES( ${GLUT_INCLUDE_DIRS} )
LINK_LIBRARIES(${GLUT_LIBRARIES})

FIND_PACKAGE(glbinding REQUIRED)
INCLUDE_DIRECTORIES( ${glbinding_INCLUDE_DIRS} )
LINK_LIBRARIES(${glbinding_LIBRARIES})

#FIND_PACKAGE(Freetype2 REQUIRED)
#INCLUDE_DIRECTORIES( ${Freetype2_INCLUDE_DIRS} )
#LINK_LIBRARIES(${Freetype2_LIBRARIES})

#FIND_PACKAGE(SSH REQUIRED)
#INCLUDE_DIRECTORIES( ${SSH_INCLUDE_DIRS} )
#LINK_LIBRARIES(${SSH_LIBRARIES})


SET(MIMAN_BIN ${CMAKE_CURRENT_SOURCE_DIR}/bin)
SET(MIMAN_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src)
SET(MIMAN_LIB ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# Ryu FTP 엔진 (누리호 5차 GS, FTP_Ryu::client). lib/gscsp/build/libmimancsp.a 가 있어야 한다.
# FTP 창에서 V3(Ryu) 를 고를 때만 쓴다 (기본은 V2 libftp_client)
ADD_SUBDIRECTORY(${MIMAN_LIB}/libftp_client_ryu)

INCLUDE_DIRECTORIES (/usr/local/include)
INCLUDE_DIRECTORIES (/usr/include)

INCLUDE_DIRECTORIES (${CMAKE_CURRENT_SOURCE_DIR}/config)
INCLUDE_DIRECTORIES (${MIMAN_LIB})
INCLUDE_DIRECTORIES (${MIMAN_LIB}/libsgp4)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/imgui)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/build)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libparam_client/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libutil/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libgscsp/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libgscsp/lib/libcsp/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libgscsp/lib/libcsp/src)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/build/lib/libgscsp/lib/libcsp/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libfp_client/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libftp_client/include)
INCLUDE_DIRECTORIES (${MIMAN_LIB}/gscsp/lib/libgosh_client/include)
INCLUDE_DIRECTORIES (${MIMAN_SRC})
INCLUDE_DIRECTORIES (${MIMAN_SRC}/app)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/common)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/service)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/telecommand)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/device)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/orbit)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/telemetry)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/missions/cosmic)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/model/missions)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view/beacon)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view/beacon/report)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view/control)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view/cmdgen)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/view/popups)
INCLUDE_DIRECTORIES (${MIMAN_SRC}/viewmodel)

ADD_EXECUTABLE(BEE-1000 ${MIMAN_SRC}/common/YonseiGS_config.cpp ${MIMAN_SRC}/model/device/YonseiGS_coms.cpp ${MIMAN_SRC}/model/device/YonseiGS_csp.cpp ${MIMAN_SRC}/model/service/YonseiGS_ftprdp.cpp ${MIMAN_SRC}/view/YonseiGS_imgui.cpp ${MIMAN_SRC}/model/orbit/YonseiGS_orbital.cpp ${MIMAN_SRC}/model/device/YonseiGS_radial.cpp ${MIMAN_SRC}/view/YonseiGS_model.cpp ${MIMAN_SRC}/model/device/YonseiGS_s_control.cpp ${MIMAN_SRC}/model/service/YonseiGS_autopilot.cpp ${MIMAN_SRC}/app/main.cpp
${MIMAN_SRC}/app/YonseiGS_theme.cpp ${MIMAN_SRC}/app/main_menu.cpp ${MIMAN_SRC}/app/workspace.cpp ${MIMAN_SRC}/app/YonseiGS_satcontext.cpp
${MIMAN_SRC}/model/service/svc_thread.cpp ${MIMAN_SRC}/model/service/svc_tx.cpp ${MIMAN_SRC}/model/service/svc_tracking.cpp ${MIMAN_SRC}/model/service/svc_radio.cpp ${MIMAN_SRC}/model/service/svc_ftp.cpp ${MIMAN_SRC}/model/service/svc_station.cpp ${MIMAN_SRC}/model/service/pass_script.cpp
${MIMAN_SRC}/model/telecommand/command_catalog.cpp ${MIMAN_SRC}/model/telecommand/raw_commands.cpp
${MIMAN_SRC}/model/missions/sat_mode.cpp ${MIMAN_SRC}/model/service/tc_log.cpp
${MIMAN_SRC}/model/missions/bee1000/bee1000_commands.cpp ${MIMAN_SRC}/model/missions/cosmic/cosmic_commands.cpp
${MIMAN_SRC}/view/frequency_view.cpp ${MIMAN_SRC}/view/rotator_view.cpp ${MIMAN_SRC}/view/track_view.cpp ${MIMAN_SRC}/view/beacon_view.cpp ${MIMAN_SRC}/view/control_view.cpp ${MIMAN_SRC}/view/ftp_view.cpp ${MIMAN_SRC}/view/ui_kit.cpp ${MIMAN_SRC}/view/file_dialog.cpp
${MIMAN_SRC}/view/popups/setup_popup.cpp ${MIMAN_SRC}/view/popups/param_table0_popup.cpp ${MIMAN_SRC}/view/popups/param_table1_popup.cpp ${MIMAN_SRC}/view/popups/param_table5_popup.cpp ${MIMAN_SRC}/view/popups/load_popup.cpp ${MIMAN_SRC}/view/popups/tle_popup.cpp ${MIMAN_SRC}/view/popups/fds_popup.cpp ${MIMAN_SRC}/view/popups/satinfo_popup.cpp ${MIMAN_SRC}/view/popups/s_band_popup.cpp
${MIMAN_SRC}/view/cmdgen/cmdgen_view.cpp ${MIMAN_SRC}/view/cmdgen/noarg_form.cpp
${MIMAN_SRC}/view/cmdgen/raw/forms_raw.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_eps.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_adcs.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_sc.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_to_lab.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_uant.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_sp.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_payuzuc.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_fm.cpp ${MIMAN_SRC}/view/cmdgen/cosmic/forms_ftp.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_unknown.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_utrx.cpp ${MIMAN_SRC}/view/cmdgen/cosmic/forms_to_lab.cpp ${MIMAN_SRC}/view/cmdgen/cosmic/forms_eps.cpp ${MIMAN_SRC}/view/cmdgen/cosmic/forms_sp.cpp ${MIMAN_SRC}/view/cmdgen/cosmic/forms_uel_pi.cpp ${MIMAN_SRC}/view/cmdgen/bee1000/forms_es.cpp ${MIMAN_SRC}/view/control/ping_node_popup.cpp ${MIMAN_SRC}/view/control/switch_satellite_popup.cpp ${MIMAN_SRC}/view/control/custom_rparam_popup.cpp
${MIMAN_SRC}/view/beacon/beacon_tabs.cpp ${MIMAN_SRC}/view/beacon/beacon_tab.cpp ${MIMAN_SRC}/view/beacon/mission_beacon_tab.cpp ${MIMAN_SRC}/view/beacon/report_tab.cpp ${MIMAN_SRC}/view/beacon/event_tab.cpp ${MIMAN_SRC}/view/beacon/response_tab.cpp ${MIMAN_SRC}/view/beacon/ax100_rparam_tab.cpp
${MIMAN_SRC}/viewmodel/frequency_vm.cpp ${MIMAN_SRC}/viewmodel/rotator_vm.cpp ${MIMAN_SRC}/viewmodel/track_vm.cpp ${MIMAN_SRC}/viewmodel/beacon_vm.cpp ${MIMAN_SRC}/viewmodel/ax100_vm.cpp ${MIMAN_SRC}/viewmodel/shell_vm.cpp ${MIMAN_SRC}/viewmodel/control_vm.cpp ${MIMAN_SRC}/viewmodel/ftp_vm.cpp ${MIMAN_SRC}/viewmodel/cmdgen_vm.cpp
${MIMAN_SRC}/model/device/gs100_radio.cpp ${MIMAN_SRC}/model/device/switch_box.cpp ${MIMAN_SRC}/model/device/gs_link.cpp ${MIMAN_SRC}/model/device/rotator.cpp
${MIMAN_SRC}/model/orbit/track_target.cpp
${MIMAN_SRC}/model/device/ax100_radio.cpp ${MIMAN_SRC}/model/telemetry/telemetry_store.cpp ${MIMAN_SRC}/model/telecommand/direct_shell.cpp
${MIMAN_SRC}/model/telecommand/obc_ping.cpp ${MIMAN_SRC}/model/telecommand/command_queue.cpp ${MIMAN_SRC}/model/telecommand/ftp_client.cpp ${MIMAN_SRC}/model/telecommand/downlink_request.cpp
${MIMAN_SRC}/model/telecommand/ccsds_cmd.cpp ${MIMAN_SRC}/model/telecommand/telecommand_sender.cpp
${MIMAN_SRC}/model/missions/cosmic/cosmic_procedures.cpp ${MIMAN_SRC}/model/telecommand/scheduled_command.cpp
${MIMAN_SRC}/viewmodel/setup_vm.cpp ${MIMAN_SRC}/viewmodel/gs100_param_vm.cpp ${MIMAN_SRC}/viewmodel/tle_vm.cpp
${MIMAN_SRC}/viewmodel/fds_vm.cpp ${MIMAN_SRC}/viewmodel/satinfo_vm.cpp ${MIMAN_SRC}/viewmodel/s_band_vm.cpp
${MIMAN_SRC}/model/service/console_log.cpp ${MIMAN_SRC}/view/console_view.cpp ${MIMAN_SRC}/view/autopilot_view.cpp ${MIMAN_SRC}/viewmodel/autopilot_vm.cpp
${MIMAN_SRC}/model/telemetry/report_parser.cpp ${MIMAN_SRC}/model/telemetry/telemetry_logger.cpp
${MIMAN_SRC}/model/telemetry/telemetry_files.cpp ${MIMAN_SRC}/model/telemetry/n5_beacon.cpp
${MIMAN_SRC}/model/telemetry/n5_report_decoder.cpp ${MIMAN_SRC}/model/telemetry/n5_report_assembler.cpp ${MIMAN_SRC}/model/telemetry/n5_report_logger.cpp
${MIMAN_SRC}/model/telecommand/cmd_generator_gs.cpp ${MIMAN_SRC}/model/telecommand/packet_codec.cpp
${MIMAN_SRC}/view/beacon/report/report_eps.cpp ${MIMAN_SRC}/view/beacon/report/report_adcs.cpp ${MIMAN_SRC}/view/beacon/report/report_uant.cpp
${MIMAN_SRC}/view/beacon/report/report_app.cpp ${MIMAN_SRC}/view/beacon/report/report_uelysys.cpp ${MIMAN_SRC}/view/beacon/report/report_bee1012.cpp ${MIMAN_SRC}/view/beacon/report/report_sd1sat.cpp ${MIMAN_SRC}/view/beacon/report/report_eps_p80.cpp ${MIMAN_SRC}/view/beacon/report/report_adcs_get.cpp ${MIMAN_SRC}/view/beacon/report/report_roma_lgpm.cpp ${MIMAN_SRC}/view/beacon/report/report_acl.cpp
${MIMAN_SRC}/view/beacon/beacon_bee1012.cpp ${MIMAN_SRC}/view/beacon/beacon_uelysys.cpp ${MIMAN_SRC}/view/beacon/beacon_sd1sat.cpp
${MIMAN_SRC}/model/orbit/satellite_object.cpp ${MIMAN_SRC}/model/orbit/tle_loader.cpp ${MIMAN_SRC}/model/orbit/doppler.cpp ${MIMAN_SRC}/model/device/rotator_io.cpp ${MIMAN_SRC}/model/device/gs100_param_tables.cpp ${MIMAN_SRC}/model/device/remote_param.cpp ${MIMAN_SRC}/model/device/csp_diagnostics.cpp
${MIMAN_SRC}/app/ui_state.cpp ${MIMAN_SRC}/model/service/ftp_state.cpp ${MIMAN_SRC}/model/service/autopilot_state.cpp ${MIMAN_SRC}/model/device/rotator_state.cpp ${MIMAN_SRC}/model/device/link_state.cpp ${MIMAN_SRC}/model/orbit/orbit_state.cpp)

# TARGET_LINK_LIBRARIES(MIMAN curl pthread GL GLEW glut glbinding libssh)
TARGET_LINK_LIBRARIES(BEE-1000 curl pthread GL GLEW glut glbinding ssh)

# libsgp4 는 소스에서 빌드한다 (Tle.cc 의 Alpha-5 위성 번호 지원 등 수정이 반영되도록).
# lib/libsgp4/libsgp4.a 는 예전 빌드 산출물로 더 이상 링크하지 않는다.
FILE(GLOB SGP4_SRCS ${MIMAN_LIB}/libsgp4/*.cc)
ADD_LIBRARY(sgp4_src STATIC ${SGP4_SRCS})
TARGET_LINK_LIBRARIES(BEE-1000 sgp4_src)

# 누리호 5차 위성(BEE1012/UELYSYS/SD1-SAT) 명령 생성기 폼: 위성 폴더의 파일을 모두 빌드한다
FILE(GLOB CMDGEN5_SRCS ${MIMAN_SRC}/view/cmdgen/bee1012/*.cpp ${MIMAN_SRC}/view/cmdgen/uelysys/*.cpp ${MIMAN_SRC}/view/cmdgen/sd1sat/*.cpp)
TARGET_SOURCES(BEE-1000 PRIVATE ${CMDGEN5_SRCS}
    ${MIMAN_SRC}/model/missions/bee1012/bee1012_commands.cpp ${MIMAN_SRC}/model/missions/uelysys/uelysys_commands.cpp ${MIMAN_SRC}/model/missions/sd1sat/sd1sat_commands.cpp ${MIMAN_SRC}/view/cmdgen/raw/forms_generic5.cpp ${MIMAN_SRC}/view/cmdgen/cmdgen5_common.cpp)
TARGET_LINK_LIBRARIES(BEE-1000 ${MIMAN_LIB}/imgui/libimgui.a)
TARGET_LINK_LIBRARIES(BEE-1000 ${MIMAN_LIB}/gscsp/build/libmimancsp.a)
TARGET_LINK_LIBRARIES(BEE-1000 FTP_Ryu::client)
