CONFIG_NAME					= NisseMCP
THORSANVIL_ROOT				?= $(realpath ../../)
TARGET						= NisseMCP.slib
COVERAGE_REQUIRED			= 40

LDLIBS_EXTERN_BUILD			+= MagicEnum
LINK_LIBS					+= ThorsSocket ThorSerialize ThorsLogging
LDLIBS_MSYS_NT				+= -lws2_32
LDLIBS_MINGW64_NT			+= -lws2_32
UNITTEST_LDLIBS				+= $(LDLIBS_$(PLATFORM))
FILE_WARNING_FLAGS			+= -Wno-missing-braces -Wno-missing-field-initializers
UNITTEST_LDLIBS_HEADERONLY	+= -lcrypto -lssl

include $(THORSANVIL_ROOT)/build/tools/Makefile
