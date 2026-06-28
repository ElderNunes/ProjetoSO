CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O2 -fPIC
QT_FLAGS = $(shell pkg-config --cflags Qt6Widgets)
QT_LIBS  = $(shell pkg-config --libs Qt6Widgets)
MOC      = /usr/lib/qt6/libexec/moc

SRC_CORE = src/process.cpp src/scheduler.cpp src/memory.cpp src/engine.cpp src/reporter.cpp
SRC_GUI  = gui/mainWindow.cpp src/main.cpp
MOC_OUT  = moc_mainWindow.cpp
TARGET   = simulator

all: $(MOC_OUT) $(TARGET)

$(MOC_OUT): gui/mainWindow.h
	$(MOC) gui/mainWindow.h -o $(MOC_OUT)

$(TARGET): $(SRC_CORE) $(SRC_GUI) $(MOC_OUT)
	$(CXX) $(CXXFLAGS) $(QT_FLAGS) $(SRC_CORE) $(SRC_GUI) $(MOC_OUT) $(QT_LIBS) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(MOC_OUT)

.PHONY: all run clean
