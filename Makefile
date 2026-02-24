PROJ=steal
FLAGS=$(shell sdl2-config --cflags) -g
LIBS=$(shell sdl2-config --libs)
HEADERS = Camera.hpp Math.hpp RigidBody.hpp Physics.hpp Player.hpp Buffer.hpp MediaManager.hpp Sprite.hpp
OBJS = Camera.o Math.o RigidBody.o Physics.o Player.o Buffer.o MediaManager.o Sprite.o

run: ${PROJ}.exe
	./${PROJ}.exe

%.o: %.cpp $(HEADERS)
	g++ $(FLAGS) -c $< -o $@

${PROJ}.exe: ${PROJ}.cpp $(OBJS)
	g++ ${FLAGS} $^ -o $@ ${LIBS}

clean: 
	rm *.exe *.o