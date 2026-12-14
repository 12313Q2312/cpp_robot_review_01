#include "Battery.h"
#include "Robot.h"

#include <iostream>
#include <limits>
#include <sstream>
#include <string>

namespace
{
int failures = 0;

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::cerr << "FAIL: " << #condition << " at " << __FILE__ << ':' << __LINE__ << '\n'; \
        ++failures; \
    } \
} while (false)

class CoutCapture
{
public:
    CoutCapture() : old_(std::cout.rdbuf(buffer_.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(old_); }

    std::string str() const { return buffer_.str(); }

private:
    std::ostringstream buffer_;
    std::streambuf* old_;
};

void testBatteryBoundaries()
{
    Battery battery;
    CHECK(battery.getPower() == 100);

    battery.charge(1);
    CHECK(battery.getPower() == 100);

    battery.discharge(150);
    CHECK(battery.getPower() == 0);

    battery.charge(50);
    CHECK(battery.getPower() == 50);

    battery.charge(-1);
    CHECK(battery.getPower() == 50);

    battery.charge(0);
    CHECK(battery.getPower() == 50);

    battery.discharge(-1);
    CHECK(battery.getPower() == 50);

    battery.discharge(0);
    CHECK(battery.getPower() == 50);

    battery.charge(std::numeric_limits<int>::max());
    CHECK(battery.getPower() == 100);

    battery.discharge(std::numeric_limits<int>::max());
    CHECK(battery.getPower() == 0);

    battery.charge(std::numeric_limits<int>::min());
    CHECK(battery.getPower() == 0);

    battery.discharge(std::numeric_limits<int>::min());
    CHECK(battery.getPower() == 0);

    battery.charge(40);
    CHECK(battery.getPower() == 40);

    battery.discharge(41);
    CHECK(battery.getPower() == 0);
}

void testZeroPowerBlocksEveryAction()
{
    Robot robot("test");
    robot.setSpeed(1);

    {
        CoutCapture capture;
        for (int i = 0; i < 100; ++i)
            robot.moveForward();
    }

    {
        CoutCapture capture;
        robot.turnRight();
        robot.turnLeft();
        robot.moveForward();
        robot.moveBackward();
        robot.printRobotStatus();

        const std::string output = capture.str();
        CHECK(output.find("电量不足，无法右转") != std::string::npos);
        CHECK(output.find("电量不足，无法左转") != std::string::npos);
        CHECK(output.find("电量不足，无法前进") != std::string::npos);
        CHECK(output.find("电量不足，无法后退") != std::string::npos);
        CHECK(output.find("坐标：X=0 Y=100") != std::string::npos);
        CHECK(output.find("朝向：北") != std::string::npos);
        CHECK(output.find("剩余电量：0%") != std::string::npos);
    }
}

void testOriginalFiveStepScenario()
{
    Robot robot("regression");
    robot.setSpeed(5);

    CoutCapture capture;
    robot.moveForward();
    robot.turnRight();
    robot.moveForward();
    robot.moveBackward();
    robot.turnLeft();
    robot.printRobotStatus();

    const std::string output = capture.str();
    CHECK(output.find("坐标：X=0 Y=5") != std::string::npos);
    CHECK(output.find("朝向：北") != std::string::npos);
    CHECK(output.find("剩余电量：95%") != std::string::npos);
}
}

int main()
{
    testBatteryBoundaries();
    testZeroPowerBlocksEveryAction();
    testOriginalFiveStepScenario();

    if (failures != 0)
    {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }

    std::cout << "All robot state regression checks passed.\n";
    return 0;
}
