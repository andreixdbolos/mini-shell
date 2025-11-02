#include "../include/parser.h"
#include "../include/executor.h"
#include "../include/builtins.h"
#include <iostream>
#include <cassert>
#include <unistd.h>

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

    // Test 1: Check if 'exit' is recognized as built-in
    {
        runner.test("exit is built-in",
                    Builtins::isBuiltin("exit"));
    }

    // Test 2: Check if 'cd' is recognized as built-in
    {
        runner.test("cd is built-in",
                    Builtins::isBuiltin("cd"));
    }

    // Test 3: Check if 'help' is recognized as built-in
    {
        runner.test("help is built-in",
                    Builtins::isBuiltin("help"));
    }

    // Test 4: Check if 'pwd' is recognized as built-in
    {
        runner.test("pwd is built-in",
                    Builtins::isBuiltin("pwd"));
    }

    // Test 5: Check if unknown command is not a built-in
    {
        runner.test("unknown command is not built-in",
                    !Builtins::isBuiltin("unknowncommand"));
    }

    // Test 6: Execute help command
    {
        Command cmd;
        cmd.name = "help";
        int result = Builtins::execute(cmd);
        runner.test("help command executes successfully",
                    result == 0);
    }

    // Test 7: Execute pwd command
    {
        Command cmd;
        cmd.name = "pwd";
        int result = Builtins::execute(cmd);
        runner.test("pwd command executes successfully",
                    result == 0);
    }

    // Test 8: Execute cd to valid directory
    {
        Command cmd;
        cmd.name = "cd";
        cmd.args.push_back("/tmp");
        int result = Builtins::execute(cmd);

        // Verify the directory change actually happened
        char cwd[4096];
        getcwd(cwd, sizeof(cwd));
        bool success = (result == 0 && std::string(cwd) == "/tmp");
        runner.test("cd to /tmp succeeds",
                    success);

        // Change back to original directory
        chdir("/home/andrei/projects/mini-shell");
    }

    // Test 9: Execute cd to invalid directory
    {
        Command cmd;
        cmd.name = "cd";
        cmd.args.push_back("/nonexistent/invalid/path/12345");
        int result = Builtins::execute(cmd);
        runner.test("cd to invalid directory returns error",
                    result != 0);
    }

    // Test 10: cd with no arguments (should go to HOME)
    {
        Command cmd;
        cmd.name = "cd";
        int result = Builtins::execute(cmd);
        runner.test("cd with no arguments executes successfully",
                    result == 0);

        // Change back to original directory
        chdir("/home/andrei/projects/mini-shell");
    }

    // Test 11: Execute external command (echo)
    {
        Command cmd;
        cmd.name = "echo";
        cmd.args.push_back("test");
        int result = Executor::execute(cmd);
        runner.test("Execute external command (echo)",
                    result == 0);
    }

    // Test 12: Execute external command with options
    {
        Command cmd;
        cmd.name = "ls";
        cmd.args.push_back("-la");
        int result = Executor::execute(cmd);
        runner.test("Execute command with options (ls -la)",
                    result == 0);
    }

    // Test 13: Execute non-existent command
    {
        Command cmd;
        cmd.name = "this_command_definitely_does_not_exist_xyz123";
        int result = Executor::execute(cmd);
        runner.test("Non-existent command returns error",
                    result != 0);
    }

    // Test 14: Empty command
    {
        Command cmd;
        int result = Executor::execute(cmd);
        runner.test("Empty command execution",
                    result == 0);
    }

    // Test 15: brainrot is built-in
    {
        runner.test("brainrot is built-in",
                    Builtins::isBuiltin("brainrot"));
    }

    // Test 16: brainrot command executes
    {
        Command cmd;
        cmd.name = "brainrot";
        int result = Builtins::execute(cmd);
        runner.test("brainrot command executes successfully",
                    result == 0);
    }

    // Test 17: Environment variable expansion in arguments
    {
        std::string expanded = Parser::expandEnvVars("$HOME");
        runner.test("Environment variable expansion works",
                    !expanded.empty() && expanded != "$HOME");
    }

    // Test 18: Command with environment variable
    {
        std::string expanded = Parser::expandEnvVars("Path: $HOME/test");
        runner.test("Environment variable in string works",
                    expanded.find("$HOME") == std::string::npos);
    }

    // Test 19: Non-existent environment variable
    {
        std::string expanded = Parser::expandEnvVars("$NONEXISTENT_VAR_XYZ");
        runner.test("Non-existent environment variable preserved",
                    expanded == "$NONEXISTENT_VAR_XYZ");
    }

    // Test 20: Background flag detection
    {
        Command cmd = Parser::parse("sleep 10 &");
        runner.test("Background flag (&) is detected",
                    cmd.background == true);
    }

    // Test 21: Output redirection detection
    {
        Command cmd = Parser::parse("echo test > file.txt");
        runner.test("Output redirection (>) is detected",
                    !cmd.output_redirect.empty() && cmd.output_redirect == "file.txt");
    }

    // Test 22: Append redirection detection
    {
        Command cmd = Parser::parse("echo test >> file.txt");
        runner.test("Append redirection (>>) is detected",
                    !cmd.output_redirect.empty() && cmd.append_output == true);
    }

    // Test 23: Input redirection detection
    {
        Command cmd = Parser::parse("wc < input.txt");
        runner.test("Input redirection (<) is detected",
                    !cmd.input_redirect.empty() && cmd.input_redirect == "input.txt");
    }

    runner.summary();
    return 0;
}
