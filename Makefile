CXX = g++
CXXFLAGS = `pkg-config --cflags gtk4`
LDFLAGS = `pkg-config --libs gtk4` -lcurl
TARGET = build/admin-panel
SOURCES = src/ApiBot.cpp src/MainWindow.cpp src/main.cpp

.PHONY: all clean

all: $(TARGET)
	cp -r ui/ ./build/
	cp config.kv ./build/

$(TARGET): $(SOURCES)
	@mkdir -p $(dir $(TARGET))
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f ./build/
