-- This is a Lua global variable
some_variable = 7 * 5
user_name = "Phugazi"

print("Hello "..user_name)

if some_variable == 35 then
	print("The answer to the ultimate question of life, the universe and everything is " ..some_variable)
else
	print("The answer to the ultimate question of life, the universe and everything is not " ..some_variable)
end

-- This is a Lua table that contains values for the initialization of our game engine
config = {
	title = "Tiger Heli 2",
	fullscreen = false,
	resolution = {
		width = 800,
		height = 600
	}
}

-- This is a Lua function that calulates the factorial of a given number
function factorial(n)
	if n == 1 then
		return 1
	end
	return n * factorial(n - 1)
end
-- print("Factorial of 5 is "..factorial(5))

-- Execute a function that is defined in C++
print("The cube of the number 3 is equal to "..cube(3))