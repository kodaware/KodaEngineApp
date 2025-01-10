#include <iostream>
#include "./Game/Game.h"
#include <sol/sol.hpp>

//int nativeCppCubeFunction(int n) {
//	return (n * n * n);
//}

//void TestLua() {
//	sol::state lua;
//	lua.open_libraries(sol::lib::base);
//
//	// This is how we expose and bind a native C++ function to be used by the Lua script
//	lua["cube"] = nativeCppCubeFunction;
//
//	lua.script_file("./assets/scripts/myscript.lua");
//	
//	int someVariableInsideCpp = lua["some_variable"];
//	std::cout << "The value of some_variable in C++ is " << someVariableInsideCpp << std::endl;
//
//	// Get the values from the Lua table
//	bool isFullScreen = lua["config"]["fullscreen"];
//	sol::table config = lua["config"];
//	int width = config["resolution"]["width"];
//	int height = config["resolution"]["height"];
//	std::cout << "The read the value fullscreen:" << isFullScreen << ", width:" << width << ", height: " << height << std::endl;
//
//	// This is how we invoke a Lua function from inside C++
//	sol::function functionFactorial = lua["factorial"];
//	int functionResult = functionFactorial(5);
//	std::cout << "The Lua script calculated 5! as " << functionResult << std::endl;
//}

int main(int argc, char* argv[]) {
	Game game;			// Creates a new game object on the Stack

	game.Initialize();
	game.Run();
	game.Destroy();

	//TestLua();

    return 0;
}