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

csys::Scope<csys::Application> csys::CreateApplication() {
    return CreateScope<Sandbox>();
}