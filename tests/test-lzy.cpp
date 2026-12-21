#include "MenuStateMachine.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cerr;
using std::cout;
using std::endl;

#define CHECK(cond)                                                               \
    do                                                                            \
    {                                                                             \
        if (!(cond))                                                              \
        {                                                                         \
            cerr << "断言失败: " << #cond << " (" << __FILE__ << ":" << __LINE__  \
                 << ")" << endl;                                                  \
            std::exit(1);                                                         \
        }                                                                         \
    } while (false)

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "===== lzy 状态机集成冒烟测试 =====" << endl;

    // 脚本流程：选银行 a -> 查询全部 (A -> 4) -> 利息计算 (I -> 032049823 -> xiaohuihui123 -> 20241001)
    //          -> 退出银行 a (J) -> 退出程序 (0)
    std::istringstream in("a\nA\n4\nI\n032049823\nxiaohuihui123\n20241001\nJ\n0\n");
    std::ostringstream out;
    BankApp app(in, out);
    app.run();

    const std::string output = out.str();
    CHECK(output.find("成功进入银行 a") != std::string::npos);
    CHECK(output.find("小灰灰") != std::string::npos);
    CHECK(output.find("利息计算结果") != std::string::npos);
    CHECK(output.find("已退出当前银行") != std::string::npos);
    CHECK(output.find("再见") != std::string::npos);

    // 验证无效操作码与无效银行码不会导致崩溃
    {
        std::istringstream badIn("z\na\nX\nJ\n0\n");
        std::ostringstream badOut;
        BankApp badApp(badIn, badOut);
        badApp.run();
        CHECK(badOut.str().find("正确的银行编号") != std::string::npos);
        CHECK(badOut.str().find("正确的操作代号") != std::string::npos);
    }

    cout << "===== lzy 全部测试通过！ =====" << endl;
    return 0;
}
