module logger;

extern "C"
{
void quill_write(int level, std::string_view message);
void quill_initialize();
void quill_shutdown();
}

namespace logger
{

void logImpl(Level level, std::string_view message)
{
    quill_write(std::to_underlying(level), message);
}

Session::Session()
{
    quill_initialize();
    logger::info("Logger initialized");
}

Session::~Session()
{
    logger::info("Logger shutting down");
    quill_shutdown();
}

}
