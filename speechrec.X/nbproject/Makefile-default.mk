#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=../firmware/adc.c ../firmware/features.c ../firmware/uart.c ../firmware/lcd.c ../firmware/main.c ../firmware/classifier.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/1111421654/adc.o ${OBJECTDIR}/_ext/1111421654/features.o ${OBJECTDIR}/_ext/1111421654/uart.o ${OBJECTDIR}/_ext/1111421654/lcd.o ${OBJECTDIR}/_ext/1111421654/main.o ${OBJECTDIR}/_ext/1111421654/classifier.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/1111421654/adc.o.d ${OBJECTDIR}/_ext/1111421654/features.o.d ${OBJECTDIR}/_ext/1111421654/uart.o.d ${OBJECTDIR}/_ext/1111421654/lcd.o.d ${OBJECTDIR}/_ext/1111421654/main.o.d ${OBJECTDIR}/_ext/1111421654/classifier.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/1111421654/adc.o ${OBJECTDIR}/_ext/1111421654/features.o ${OBJECTDIR}/_ext/1111421654/uart.o ${OBJECTDIR}/_ext/1111421654/lcd.o ${OBJECTDIR}/_ext/1111421654/main.o ${OBJECTDIR}/_ext/1111421654/classifier.o

# Source Files
SOURCEFILES=../firmware/adc.c ../firmware/features.c ../firmware/uart.c ../firmware/lcd.c ../firmware/main.c ../firmware/classifier.c

# Pack Options 
PACK_COMPILER_OPTIONS=-I "${DFP_DIR}/include"
PACK_COMMON_OPTIONS=-B "${DFP_DIR}/gcc/dev/atmega32"



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=ATmega32
# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assembleWithPreprocess
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/_ext/1111421654/adc.o: ../firmware/adc.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/adc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/adc.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/adc.o.d" -MT "${OBJECTDIR}/_ext/1111421654/adc.o.d" -MT ${OBJECTDIR}/_ext/1111421654/adc.o  -o ${OBJECTDIR}/_ext/1111421654/adc.o ../firmware/adc.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/features.o: ../firmware/features.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/features.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/features.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/features.o.d" -MT "${OBJECTDIR}/_ext/1111421654/features.o.d" -MT ${OBJECTDIR}/_ext/1111421654/features.o  -o ${OBJECTDIR}/_ext/1111421654/features.o ../firmware/features.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/uart.o: ../firmware/uart.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/uart.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/uart.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/uart.o.d" -MT "${OBJECTDIR}/_ext/1111421654/uart.o.d" -MT ${OBJECTDIR}/_ext/1111421654/uart.o  -o ${OBJECTDIR}/_ext/1111421654/uart.o ../firmware/uart.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/lcd.o: ../firmware/lcd.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/lcd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/lcd.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/lcd.o.d" -MT "${OBJECTDIR}/_ext/1111421654/lcd.o.d" -MT ${OBJECTDIR}/_ext/1111421654/lcd.o  -o ${OBJECTDIR}/_ext/1111421654/lcd.o ../firmware/lcd.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/main.o: ../firmware/main.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/main.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/main.o.d" -MT "${OBJECTDIR}/_ext/1111421654/main.o.d" -MT ${OBJECTDIR}/_ext/1111421654/main.o  -o ${OBJECTDIR}/_ext/1111421654/main.o ../firmware/main.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/classifier.o: ../firmware/classifier.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/classifier.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/classifier.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS} -g -DDEBUG  -gdwarf-2  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/classifier.o.d" -MT "${OBJECTDIR}/_ext/1111421654/classifier.o.d" -MT ${OBJECTDIR}/_ext/1111421654/classifier.o  -o ${OBJECTDIR}/_ext/1111421654/classifier.o ../firmware/classifier.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
else
${OBJECTDIR}/_ext/1111421654/adc.o: ../firmware/adc.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/adc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/adc.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/adc.o.d" -MT "${OBJECTDIR}/_ext/1111421654/adc.o.d" -MT ${OBJECTDIR}/_ext/1111421654/adc.o  -o ${OBJECTDIR}/_ext/1111421654/adc.o ../firmware/adc.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/features.o: ../firmware/features.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/features.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/features.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/features.o.d" -MT "${OBJECTDIR}/_ext/1111421654/features.o.d" -MT ${OBJECTDIR}/_ext/1111421654/features.o  -o ${OBJECTDIR}/_ext/1111421654/features.o ../firmware/features.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/uart.o: ../firmware/uart.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/uart.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/uart.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/uart.o.d" -MT "${OBJECTDIR}/_ext/1111421654/uart.o.d" -MT ${OBJECTDIR}/_ext/1111421654/uart.o  -o ${OBJECTDIR}/_ext/1111421654/uart.o ../firmware/uart.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/lcd.o: ../firmware/lcd.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/lcd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/lcd.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/lcd.o.d" -MT "${OBJECTDIR}/_ext/1111421654/lcd.o.d" -MT ${OBJECTDIR}/_ext/1111421654/lcd.o  -o ${OBJECTDIR}/_ext/1111421654/lcd.o ../firmware/lcd.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/main.o: ../firmware/main.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/main.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/main.o.d" -MT "${OBJECTDIR}/_ext/1111421654/main.o.d" -MT ${OBJECTDIR}/_ext/1111421654/main.o  -o ${OBJECTDIR}/_ext/1111421654/main.o ../firmware/main.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
${OBJECTDIR}/_ext/1111421654/classifier.o: ../firmware/classifier.c  nbproject/Makefile-${CND_CONF}.mk 
	@${MKDIR} "${OBJECTDIR}/_ext/1111421654" 
	@${RM} ${OBJECTDIR}/_ext/1111421654/classifier.o.d 
	@${RM} ${OBJECTDIR}/_ext/1111421654/classifier.o 
	 ${MP_CC}  $(MP_EXTRA_CC_PRE) -mmcu=atmega32 ${PACK_COMPILER_OPTIONS} ${PACK_COMMON_OPTIONS}  -x c -c -D__$(MP_PROCESSOR_OPTION)__  -funsigned-char -funsigned-bitfields -Os -ffunction-sections -fdata-sections -fpack-struct -fshort-enums -DF_CPU=11059200UL -Wall -MD -MP -MF "${OBJECTDIR}/_ext/1111421654/classifier.o.d" -MT "${OBJECTDIR}/_ext/1111421654/classifier.o.d" -MT ${OBJECTDIR}/_ext/1111421654/classifier.o  -o ${OBJECTDIR}/_ext/1111421654/classifier.o ../firmware/classifier.c  -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD) 
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compileCPP
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -mmcu=atmega32 ${PACK_COMMON_OPTIONS}   -gdwarf-2 -D__$(MP_PROCESSOR_OPTION)__  -Wl,-Map="${DISTDIR}\speechrec.X.${IMAGE_TYPE}.map"    -o ${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}      -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__ICD2RAM=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1 -Wl,--gc-sections -Wl,--start-group  -Wl,-lm -Wl,--end-group  -Wl,--gc-sections
	
	
	
	
	
	
else
${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -mmcu=atmega32 ${PACK_COMMON_OPTIONS}  -D__$(MP_PROCESSOR_OPTION)__  -Wl,-Map="${DISTDIR}\speechrec.X.${IMAGE_TYPE}.map"    -o ${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}      -DXPRJ_default=$(CND_CONF)  $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION) -Wl,--gc-sections -Wl,--start-group  -Wl,-lm -Wl,--end-group  -Wl,--gc-sections
	${MP_CC_DIR}\\avr-objcopy -O ihex "${DISTDIR}/speechrec.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}" "${DISTDIR}/speechrec.X.${IMAGE_TYPE}.hex"
	
	
	
	
	
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
