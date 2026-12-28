CONFIG_NAME					= NisseMCP
THORSANVIL_ROOT				?= $(realpath ../../)
TARGET						= NisseClient.slib
COVERAGE_REQUIRED			= 40

LINK_LIBS					+= Nisse ThorsSocket ThorsLogging
LDLIBS_MSYS_NT				+= -lws2_32
LDLIBS_MINGW64_NT			+= -lws2_32
UNITTEST_LDLIBS				+= $(LDLIBS_$(PLATFORM))
FILE_WARNING_FLAGS			+= -Wno-missing-braces
UNITTEST_LDLIBS_HEADERONLY	+= -lcrypto -lssl

include $(THORSANVIL_ROOT)/build/tools/Makefile
