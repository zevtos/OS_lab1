#include <errno.h>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
using namespace std;

enum class State { Noraml, IN_SQ, IN_DQ, Special };

inline bool isdq(char c)
{
    return c == '\"';
}

inline bool issq(char c)
{
    return c == '\'';
}

inline bool isbslash(char c)
{
    return c == '\\';
}

inline void token_push(string& token, char c, bool escape)
{
    if (escape)
    {
    }
    else
    {
        token.push_back(c);
    }
}

inline void close_buf(string& token, vector<string>& tokens)
{
    if (token.empty())
    {
        return;
    }
    tokens.emplace_back(token);
    token.clear();
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long path_max = pathconf(".", _PC_PATH_MAX);
    size_t path_size;
    char* path_buf = nullptr;
    char* path_ptr = nullptr;

    // path_size initializing
    if (path_max == -1)
        path_size = 1024;
    else if (path_max > 10240)
        path_size = 10240;
    else
        path_size = path_max;

    string line;
    bool escape = false;
    while (true)
    {
        for (path_buf = path_ptr = nullptr; path_ptr == nullptr; path_size *= 2)
        {
            if ((path_buf = static_cast<char*>(realloc(path_buf, path_size))) ==
                NULL)
            {
                cerr << "Error, buf = NULL";
            }
            path_ptr = getcwd(path_buf, path_size);
            if (path_ptr == nullptr && errno != ERANGE)
            {
                cerr << "Error, ptr = NULL";
                free(path_buf);
                return EXIT_FAILURE;
            }
        }
        cout << path_buf << " > " << flush;
        if (!getline(cin, line))
            break;
        if (line == "exit")
            break;

        cout << "Вы ввели: " << line << flush << "\n";

        vector<string> tokens;
        State cur_state = State::Noraml;
        string cur_token;
        do
        {
            for (char cur_char : line)
            {
                switch (cur_state)
                {
                case State::Noraml:
                    if (isspace(cur_char))
                    {
                        if (!cur_token.empty())
                        {
                            close_buf(cur_token, tokens);
                        }
                    }
                    else if (isbslash(cur_char))
                        escape = true;
                    else if (issq(cur_char))
                        cur_state = State::IN_SQ;
                    else if (isdq(cur_char))
                        cur_state = State::IN_DQ;
                    else
                    {
                        token_push(cur_token, cur_char, escape);
                    }
                    break;
                case State::IN_SQ:
                    if (issq(cur_char))
                        cur_state = State::Noraml;
                    else token_push(cur_token, cur_char, escape);
                    break;
                case State::IN_DQ:
                    if (isdq(cur_char))
                        cur_state = State::Noraml;
                    else if (isbslash(cur_char))
                        escape = true;
                    else token_push(cur_token, cur_char, escape);
                    break;
                case State::Special:
                    break;
                }
            }
            if (cur_state != State::Noraml)
            {
                if (escape)
                {
                    close_buf(cur_token, tokens);
                }
                else
                {
                    token_push(cur_token, '\n', escape);
                }
                switch (cur_state)
                {
                case State::IN_SQ:
                    cout << "quote> " << flush;
                case State::IN_DQ:
                    cout << "dquote> " << flush;
                case State::Special:
                    break;
                default:
                    break;

                }
                if (cur_token == State::IN_SQ)
                {
                    cout << "quote> " << flush;
                }
                else if (cur_token == State::IN_DQ)
                {
                }
                cout << "qute> " << flush;
                if (!getline(cin, line))
                    break;
                if (line == "exit")
                    break;
            }
            else
            {
                break;
            }
        }
        while (true);
        close_buf(cur_token, tokens);


        // need to try it with raw output
        for (auto& token : tokens)
        {
            cout << token << "\n";
        }
    }
    free(path_buf);

    return 0;
}
