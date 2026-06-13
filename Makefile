CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra -fPIC

all: lib/libplayfair.so lib/libpolybius.so ClassicalCiphersDynamic

lib/libplayfair.so: plugins/playfair.cpp src/cipher_api.h
	$(CXX) $(CXXFLAGS) -shared plugins/playfair.cpp -o lib/libplayfair.so

lib/libpolybius.so: plugins/polybius.cpp src/cipher_api.h
	$(CXX) $(CXXFLAGS) -shared plugins/polybius.cpp -o lib/libpolybius.so

ClassicalCiphersDynamic: src/main.cpp src/cipher_api.h
	$(CXX) -std=c++17 src/main.cpp -ldl -o ClassicalCiphersDynamic

run: all
	./ClassicalCiphersDynamic

clean:
	rm -f ClassicalCiphersDynamic lib/*.so
