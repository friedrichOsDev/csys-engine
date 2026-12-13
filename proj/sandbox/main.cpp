#include <csys/csys.hpp>

class Sandbox : public csys::Application {
public:
	Sandbox() {
        CSYS_TRACE("Sandbox created");
    }
	~Sandbox() {
        CSYS_TRACE("Sandbox destroyed");
    }
};

std::unique_ptr<csys::Application> csys::CreateApplication() {
    return std::make_unique<Sandbox>();
}