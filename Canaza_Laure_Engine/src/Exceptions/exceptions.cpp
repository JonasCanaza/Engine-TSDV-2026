#include "Exceptions/exceptions.h"

namespace Exceptions
{
	Exception::Exception(std::string message)
	{
		this->message = message;
	}

	Exception::~Exception()
	{

	}

	OpenWindowFailed::OpenWindowFailed(std::string message) : Exception(message) {}
	OpenWindowFailed::~OpenWindowFailed() {}

	InitGlewFailed::InitGlewFailed(std::string message) : Exception(message) {}
	InitGlewFailed::~InitGlewFailed() {}

	CreateShaderFailed::CreateShaderFailed(std::string message) : Exception(message) {}
	CreateShaderFailed::~CreateShaderFailed() {}

	CreateShaderProgramFailed::CreateShaderProgramFailed(std::string message) : Exception(message) {}
	CreateShaderProgramFailed::~CreateShaderProgramFailed() {}

	EngineInitFailed::EngineInitFailed(std::string message) : Exception(message) {}
	EngineInitFailed::~EngineInitFailed() {}

	ImportTilemapFailed::ImportTilemapFailed(std::string message) : Exception(message) {}
	ImportTilemapFailed::~ImportTilemapFailed() {}

	FailedToReadShaderSource::FailedToReadShaderSource(std::string message) : Exception(message) {}
	FailedToReadShaderSource::~FailedToReadShaderSource() {}
}