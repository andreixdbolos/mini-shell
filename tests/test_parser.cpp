#include "../include/parser.h"
#include <iostream>
#include <cassert>

// Simple testing utility
class TestRunner {
private:
    int passed = 0;
    int failed = 0;

public:
    void test(const std::string& name, bool condition) {
        if (condition) {
            std::cout << "✓ " << name << std::endl;
            passed++;
        } else {
            std::cout << "✗ " << name << std::endl;
            failed++;
        }
    }

    void summary() {
        std::cout << "\nTest Summary: " << passed << " passed, " << failed << " failed" << std::endl;
        if (failed > 0) {
            std::cout << "Some tests failed!" << std::endl;
            exit(1);
        }
    }
};

int main() {
    TestRunner runner;

    // Test 1: Parse single command without arguments
    {
        Command cmd = Parser::parse("ls");
        runner.test("Single command without args",
                    cmd.name == "ls" && cmd.args.empty());
    }

    // Test 2: Parse command with one argument
    {
        Command cmd = Parser::parse("cd /home");
        runner.test("Command with one argument",
                    cmd.name == "cd" && cmd.args.size() == 1 && cmd.args[0] == "/home");
    }

    // Test 3: Parse command with multiple arguments
    {
        Command cmd = Parser::parse("ls -la /tmp");
        runner.test("Command with multiple arguments",
                    cmd.name == "ls" && cmd.args.size() == 2 &&
                    cmd.args[0] == "-la" && cmd.args[1] == "/tmp");
    }

    // Test 4: Parse command with many arguments
    {
        Command cmd = Parser::parse("grep -r -n pattern /path/to/search");
        runner.test("Command with many arguments",
                    cmd.name == "grep" && cmd.args.size() == 4 &&
                    cmd.args[0] == "-r" && cmd.args[1] == "-n" &&
                    cmd.args[2] == "pattern" && cmd.args[3] == "/path/to/search");
    }

    // Test 5: Parse empty input
    {
        Command cmd = Parser::parse("");
        runner.test("Empty input",
                    cmd.isEmpty());
    }

    // Test 6: Parse whitespace only
    {
        Command cmd = Parser::parse("   ");
        runner.test("Whitespace only",
                    cmd.isEmpty());
    }

    // Test 7: Parse with leading/trailing whitespace
    {
        Command cmd = Parser::parse("  echo hello  ");
        runner.test("Leading/trailing whitespace",
                    cmd.name == "echo" && cmd.args.size() == 1 && cmd.args[0] == "hello");
    }

    // Test 8: Parse with multiple spaces between tokens
    {
        Command cmd = Parser::parse("cat    file.txt");
        runner.test("Multiple spaces between tokens",
                    cmd.name == "cat" && cmd.args.size() == 1 && cmd.args[0] == "file.txt");
    }

    // Test 9: Command is not empty
    {
        Command cmd = Parser::parse("test");
        runner.test("Command is not empty",
                    !cmd.isEmpty());
    }

    // Test 10: Parse command with path
    {
        Command cmd = Parser::parse("/usr/bin/python3 script.py");
        runner.test("Command with path",
                    cmd.name == "/usr/bin/python3" && cmd.args.size() == 1 &&
                    cmd.args[0] == "script.py");
    }

    runner.summary();
    return 0;
}
