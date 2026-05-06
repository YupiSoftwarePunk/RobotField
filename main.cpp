#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <string_view>
#include <cctype>

class LogicParser 
{
public:
    static bool evaluate(std::string_view expr, const std::vector<bool>& registers) 
    {
        size_t pos = 0;
        return parseOr(expr, pos, registers);
    }

private:
    static void skipSpaces(std::string_view expr, size_t& pos) 
    {
        while (pos < expr.size() && std::isspace(static_cast<unsigned char>(expr[pos]))) 
        {
            pos++;
        }
    }

    static bool parseOr(std::string_view expr, size_t& pos, const std::vector<bool>& regs) 
    {
        bool left = parseAnd(expr, pos, regs);
        skipSpaces(expr, pos);
        while (pos + 1 < expr.size() && expr.substr(pos, 2) == "OR") 
        {
            pos += 2;
            left = left || parseAnd(expr, pos, regs);
            skipSpaces(expr, pos);
        }
        return left;
    }

    static bool parseAnd(std::string_view expr, size_t& pos, const std::vector<bool>& regs) 
    {
        bool left = parseNot(expr, pos, regs);
        skipSpaces(expr, pos);
        while (pos + 2 < expr.size() && expr.substr(pos, 3) == "AND") 
        {
            pos += 3;
            left = left && parseNot(expr, pos, regs);
            skipSpaces(expr, pos);
        }
        return left;
    }

    static bool parseNot(std::string_view expr, size_t& pos, const std::vector<bool>& regs) 
    {
        skipSpaces(expr, pos);
        if (pos + 2 < expr.size() && expr.substr(pos, 3) == "NOT") 
        {
            pos += 3;
            return !parseNot(expr, pos, regs);
        }
        return parsePrimary(expr, pos, regs);
    }

    static bool parsePrimary(std::string_view expr, size_t& pos, const std::vector<bool>& regs) {
        skipSpaces(expr, pos);
        if (pos >= expr.size()) return false;

        if (expr[pos] == '(') 
        {
            pos++;
            bool result = parseOr(expr, pos, regs);
            skipSpaces(expr, pos);
            if (pos < expr.size() && expr[pos] == ')') pos++;
            return result;
        }

        if (pos + 3 < expr.size() && expr.substr(pos, 4) == "TRUE") 
        {
            pos += 4; return true;
        }
        if (pos + 4 < expr.size() && expr.substr(pos, 5) == "FALSE") 
        {
            pos += 5; return false;
        }

        if (std::isupper(static_cast<unsigned char>(expr[pos]))) 
        {
            bool val = regs[expr[pos] - 'A'];
            pos++;
            return val;
        }
        return false;
    }
};

int main() 
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string logTask;
    if (!std::getline(std::cin, logTask)) return 0;

    int N, M, K;
    if (!(std::cin >> N >> M >> K)) return 0;

    std::set<std::pair<int, int>> forks;
    for (int i = 0; i < M; ++i) 
    {
        int x, y;
        std::cin >> x >> y;
        forks.insert({ x, y });
    }

    std::map<std::pair<int, int>, char> inversions;
    for (int i = 0; i < K; ++i) 
    {
        int x, y;
        char regName;
        std::cin >> x >> y >> regName;
        inversions[{x, y}] = regName;
    }

    int x = 0, y = 0;
    int dx = 1, dy = 0;
    std::vector<bool> registers(26, false);

    while (x >= -N && x <= N && y >= -N && y <= N) 
    {
        std::cout << x << " " << y << "\n";

        if (inversions.count({ x, y })) {
            char reg = inversions[{x, y}];
            registers[reg - 'A'] = !registers[reg - 'A'];
        }

        if (forks.count({ x, y })) 
        {
            bool result = LogicParser::evaluate(logTask, registers);
            int old_dx = dx;
            if (result) 
            {
                dx = dy;
                dy = -old_dx;
            }
            else 
            {
                dx = -dy;
                dy = old_dx;
            }
        }
        x += dx;
        y += dy;
    }

    return 0;
}