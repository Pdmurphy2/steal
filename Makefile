PROJ=steal
FLAGS=$(shell sdl2-config --cflags) -g
LIBS=$(shell sdl2-config --libs) -lSDL2_mixer
<<<<<<< HEAD
HEADERS = Global.h Camera.hpp Math.hpp RigidBody.hpp Physics.hpp Player.hpp Timer.hpp Buffer.hpp MediaManager.hpp Sprite.hpp AnimatedSprite.hpp ArrowIndicator.hpp Collectible.hpp TinyBitmapFont.hpp MenuRenderer.hpp Game.hpp Level.hpp MovingPlatform.hpp
OBJS = Camera.o Math.o RigidBody.o Physics.o Player.o Timer.o Buffer.o MediaManager.o Sprite.o AnimatedSprite.o ArrowIndicator.o Collectible.o TinyBitmapFont.o MenuRenderer.o Game.o Level.o MovingPlatform.o
=======
HEADERS = Global.h Camera.hpp Math.hpp RigidBody.hpp Physics.hpp Player.hpp Timer.hpp Buffer.hpp MediaManager.hpp Sprite.hpp AnimatedSprite.hpp ArrowIndicator.hpp Collectible.hpp TinyBitmapFont.hpp MenuRenderer.hpp Game.hpp Level.hpp MovingPlatform.hpp
OBJS = Camera.o Math.o RigidBody.o Physics.o Player.o Timer.o Buffer.o MediaManager.o Sprite.o AnimatedSprite.o ArrowIndicator.o Collectible.o TinyBitmapFont.o MenuRenderer.o Game.o Level.o MovingPlatform.o
>>>>>>> platforms_hazards

run: ${PROJ}.exe
	./${PROJ}.exe

%.o: %.cpp $(HEADERS)
	g++ $(FLAGS) -c $< -o $@

${PROJ}.exe: ${PROJ}.cpp $(OBJS)
	g++ ${FLAGS} $^ -o $@ ${LIBS}

clean: 
	rm *.exe *.o
