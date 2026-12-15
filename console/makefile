# Regular use
CFLAGS=-O3 -s -flto

# Common files used for everything
CFILES=main_console.cpp nii_foreign.cpp nii_dicom.cpp jpg_0XC3.cpp ujpeg.cpp nifti1_io_core.cpp nii_ortho.cpp nii_dicom_batch.cpp reproin.cpp dicom_fragments.cpp -o dcm2niix

# Universal files used for almost everything
UFILES=$(CFILES) -DmyDisableOpenJPEG
# Debugging
#CFLAGS=-g

# issue659: increase stack to 16mb
#For Linux linker stacksize ignored: we must use setrlimit 
# LFLAGS=-Wl,-z -Wl,stack-size=16777216
LFLAGS=


#Leak tests:
# https://clang.llvm.org/docs/AddressSanitizer.html
# clang++ -O1 -g -fsanitize=address -fno-omit-frame-pointer -I.  main_console.cpp nii_foreign.cpp nii_dicom.cpp jpg_0XC3.cpp ujpeg.cpp nifti1_io_core.cpp nii_ortho.cpp nii_dicom_batch.cpp base64.c cJSON.c -o dcm2niix -DmyDisableOpenJPEG

#run "ZLIB=1 make" for ZLIB build
ifeq "$(ZLIB)" "1"
	CFILES += -DmyDisableMiniZ -lz
endif

#run "make" for default build
#run "JPEGLS=1 make" for JPEGLS build
JFLAGS=
ifeq "$(JPEGLS)" "1"
	JFLAGS=-std=c++14 -DmyEnableJPEGLS  charls/jpegls.cpp charls/jpegmarkersegment.cpp charls/interface.cpp  charls/jpegstreamwriter.cpp charls/jpegstreamreader.cpp
endif

#run "JNIfTI=0 make" to disable JNIFTI build
JSFLAGS=
ifneq "$(JNIfTI)" "0"
	JSFLAGS=-DmyEnableJNIFTI base64.cpp cJSON.cpp
endif

#run "ZSTD=1 make" to enable Zstandard build
ZSTDFLAGS=
ifeq "$(ZSTD)" "1"
	ZSTDFLAGS=-DmyEnableZSTD $(shell pkg-config --cflags --libs libzstd 2>/dev/null || echo "-lzstd")
endif

all:
	g++ $(CFLAGS) -I. $(JSFLAGS) $(JFLAGS) $(ZSTDFLAGS) $(LFLAGS) $(UFILES)

sanitize:
	g++ -O1 -g -fsanitize=address -fno-omit-frame-pointer -I. $(JSFLAGS) $(LFLAGS) $(UFILES)
  #  -fstack-usage

debug:
	g++ -O0 -I. $(JSFLAGS) $(LFLAGS) $(UFILES)

turbo:
	g++ -O0 $(LFLAGS) $(UFILES) -DmyTurboJPEG -I/opt/homebrew/include -L/opt/homebrew/lib -lturbojpeg

jp2:
	g++ $(CFLAGS) $(LFLAGS) $(CFILES) $(JFLAGS) -I/opt/homebrew/Cellar/openjpeg/2.5.3/include/openjpeg-2.5/ -L/opt/homebrew/Cellar/openjpeg/2.5.3/lib/ -lopenjp2

noroi:
	g++ $(CFLAGS) -I. $(JSFLAGS) $(JFLAGS) $(LFLAGS) $(UFILES) -DmyNoRois

