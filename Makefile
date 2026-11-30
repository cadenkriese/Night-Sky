PROJECT = Night_Sky
SRC_FILES = camera.cpp input_helper.cpp location.cpp main.cpp renderable_star.cpp renderer.cpp star.cpp 
H_FILES = camera.h input_helper.h location.h renderable_star.h renderer.h star.h
REZ_FILES = gaiadr3.csv dependencies shaders TemperatureLUT.png README.txt
USERNAME = caden_kriese

CC = gcc
CXX = g++
CXXFLAGS_DEBUG = -g -O0
CXXFLAGS_WARN = -Wall -Wextra -Wconversion -Wdouble-promotion -Wunreachable-code -Wshadow -Wpedantic
CPPVERSION = -std=c++17

OBJECTS = $(SRC_FILES:.cpp=.o) glad.o

ARCHIVE_EXTENSION = zip

GLM_PATH = dependencies/glm
GLAD_PATH = dependencies/glad/include

LIBS = -lSDL3

ifeq ($(shell echo "Windows"), "Windows")
	TARGET = $(PROJECT).exe
	DEL = del
	ZIPPER = tar -a -c -f
	ZIP_NAME = $(PROJECT)_$(USERNAME).$(ARCHIVE_EXTENSION)
	Q =
	ISYSTEM = 
	INC_PATH = dependencies/sdl3_windows/x86_64-w64-mingw32/include/
	LIB_PATH = dependencies/sdl3_windows/x86_64-w64-mingw32/lib/
	LIBS += -lopengl32
	RPATH =
else
	TARGET = $(PROJECT)
	DEL = rm -f
	ZIPPER = tar -acf
	Q= "

	INC_PATH = "$(shell brew --prefix sdl3)/include"
	LIB_PATH = "$(shell brew --prefix sdl3)/lib"

	UNAME_S := $(shell uname -s)
	ifeq ($(UNAME_S),Linux)
		CXXFLAGS += -D LINUX
		RPATH =
		LIBS += -ludev -lX11 -lXcursor -lXrandr -lXi -lGL
		ISYSTEM = 
	endif
	ifeq ($(UNAME_S),Darwin)
		CXXFLAGS += -D OSX
		RPATH = -Wl,-rpath,/Library/Frameworks -Wl,-rpath,$(LIB_PATH)
		ISYSTEM = -isystem $(INC_PATH)
		LIBS += -framework OpenGL
	endif

	ifeq ($(shell tar --version | grep -o "GNU tar"), GNU tar)
		ARCHIVE_EXTENSION = tar.gz
	endif

	ZIP_NAME = $(PROJECT)_$(USERNAME).$(ARCHIVE_EXTENSION)
endif

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^ $(RPATH) -L$(LIB_PATH) $(LIBS)

.cpp.o:
	$(CXX) $(CPPVERSION) $(CXXFLAGS_DEBUG) $(CXXFLAGS_WARN) -o $@ -c $< -I$(INC_PATH) -I$(GLM_PATH) -I$(GLAD_PATH)

glad.o:
	$(CC) -std=c11 -I$(GLAD_PATH) -c $< -o $@

clean:
	$(DEL) $(TARGET) $(OBJECTS)

depend:
	@sed -i.bak '/^# DEPENDENCIES/,$$d' Makefile
	@$(DEL) sed*
	@echo $(Q)# DEPENDENCIES$(Q) >> Makefile
	@$(CXX) $(CPPVERSION) $(ISYSTEM) -MM $(SRC_FILES) >> Makefile

submission:
	@echo "Creating submission file $(ZIP_NAME) ..."
	@echo "...Zipping source files:   $(SRC_FILES) ..."
	@echo "...Zipping header files:   $(H_FILES) ..."
	@echo "...Zipping resource files: $(REZ_FILES)..."
	@echo "...Zipping Makefile..."
	$(ZIPPER) $(ZIP_NAME) --exclude=".DS_Store" $(SRC_FILES) $(H_FILES) $(REZ_FILES) Makefile
	@echo "...$(ZIP_NAME) done!"

.PHONY: all clean depend submission

# DEPENDENCIES
camera.o: camera.cpp camera.h
glad.o: dependencies/glad/src/gl.c $(GLAD_PATH)/glad/gl.h $(GLAD_PATH)/KHR/khrplatform.h
input_helper.o: input_helper.cpp input_helper.h location.h star.h renderable_star.h
location.o: location.cpp location.h
main.o: main.cpp camera.h input_helper.h location.h star.h renderable_star.h renderer.h
renderable_star.o: renderable_star.cpp renderable_star.h
renderer.o: renderer.cpp renderer.h camera.h renderable_star.h input_helper.h location.h star.h
star.o: star.cpp star.h location.h renderable_star.h
