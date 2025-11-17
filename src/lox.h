#ifndef LOX_H
#define LOX_H

class Lox {
    public:
        inline static bool s_hadError;
        static void error(int line, std::string_view message);
        int main(int argc, char* argv[]);

    private:
        void run(std::string_view source);
        void runPrompt();
        void runFile(std::string_view path);
        static void report(int line, std::string_view where, std::string_view message);
};

#endif