PROJ=steal

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    CXX = clang++
else
    CXX = g++
endif

FLAGS=$(shell sdl2-config --cflags) -std=c++17 -g
LIBS=$(shell sdl2-config --libs) -lSDL2_mixer

HEADERS = Global.h Camera.hpp Math.hpp RigidBody.hpp Physics.hpp Player.hpp Timer.hpp Buffer.hpp MediaManager.hpp Sprite.hpp AnimatedSprite.hpp ArrowIndicator.hpp Collectible.hpp Game.hpp Level.hpp
OBJS = Camera.o Math.o RigidBody.o Physics.o Player.o Timer.o Buffer.o MediaManager.o Sprite.o AnimatedSprite.o ArrowIndicator.o Collectible.o Game.o Level.o

run: ${PROJ}.exe
	./${PROJ}.exe

%.o: %.cpp $(HEADERS)
	$(CXX) $(FLAGS) -c $< -o $@

${PROJ}.exe: ${PROJ}.cpp $(OBJS)
	$(CXX) ${FLAGS} $^ -o $@ ${LIBS}

clean: 
	rm -f *.exe *.o