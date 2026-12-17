open_project -reset project
set_top agent_region_000
add_files design.cpp
open_solution -reset sol -flow_target vivado
set_part {xcu55c-fsvh2892-2L-e}
create_clock -period 5.0
csynth_design
exit
