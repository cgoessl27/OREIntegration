
library(ORER)
# remove.packages("ORER")

OI_Function_R("INIT_ORE", list(DUMMY=""))
OI_Function_R("RUN_ORE", list(HANDLE="ORE", ORE_XML="C:/Library/ORE/Examples/20260106/Input/ore.xml"))

npv = OI_Query_R("ORE", "NPV", list(HANDLE="ORE"))

