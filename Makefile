CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
INCLUDES = -Isrc
SOURCES = src/main.cpp \
          src/cli/Cli.cpp \
          src/domain/Expense.cpp \
          src/services/ExpenseManager.cpp \
          src/storage/ExpenseStore.cpp \
          src/util/DateUtil.cpp \
          src/util/Format.cpp

TARGET = expense-tracker

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET) 