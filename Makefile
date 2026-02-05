build:
	g++ simple.cpp -o app.exe $(pkg-config --cflags --libs sdl2)