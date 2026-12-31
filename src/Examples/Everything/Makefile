THORSANVIL_ROOT				?= $(realpath ../../../)
TARGET						= Everything.prog
COVERAGE_REQUIRED			= 5

LINK_LIBS					+= NisseMCP NisseClient Nisse ThorsSocket ThorSerialize ThorsLogging
LDLIBS						+= -lboost_iostreams -lz
FILE_WARNING_FLAGS			+= -Wno-missing-braces

include $(THORSANVIL_ROOT)/build/tools/Makefile
