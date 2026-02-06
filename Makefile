PROJ=steal
FLAGS=$(shell sdl2-config --cflags)
LIBS=$(shell sdl2-config --libs)

run: ${PROJ}.exe
	./${PROJ}.exe

${PROJ}.exe: ${PROJ}.cpp *.hpp
	g++ ${FLAGS} $< -o $@ ${LIBS}

clean: 
	del *.exe