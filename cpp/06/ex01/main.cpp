#include "Data.hpp"
#include "Serializer.hpp"

#include <iostream>

int main() {
	Data data;
	data.id = 42;
	data.name = "example";
	data.value = 3.14159;

	Data *original = &data;
	uintptr_t raw = Serializer::serialize(original);
	Data *restored = Serializer::deserialize(raw);

	std::cout << "Original pointer:  " << original << std::endl;
	std::cout << "Serialized value: " << raw << std::endl;
	std::cout << "Restored pointer:  " << restored << std::endl;

	if (restored == original) {
		std::cout << "OK: pointers match" << std::endl;
	} else {
		std::cout << "ERROR: pointers differ" << std::endl;
	}

	std::cout << "Data contents: id=" << restored->id
			  << ", name=" << restored->name
			  << ", value=" << restored->value << std::endl;
	return 0;
}
