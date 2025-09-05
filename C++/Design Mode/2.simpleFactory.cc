#include <iostream>
using namespace std;
//* 产品类的父类- 人造恶魔果实
const string green = "\033[33m";
const string yellow = "\033[34m";
const string color = "\033[35m";
class AbstractSmile
{
public:
    virtual void transform() = 0;
    virtual void ability() = 0;
    virtual ~AbstractSmile() {}
};

class SheepSmile : public AbstractSmile
{
public:
    void transform()
    {
        cout << green << "变成人兽 -- 山羊人形态..." << endl;
    }
    void ability()
    {

        cout << green << "将手臂变成绵羊角的招式" << endl;
    }
};
class LionSmile : public AbstractSmile
{
public:
    void transform()
    {
        cout << yellow << "变成人兽 -- 狮子人形态..." << endl;
    }
    void ability()
    {
        cout << yellow << "将头变成狮子头的招式" << endl;
    }
};
class BatSmile : public AbstractSmile
{
public:
    void transform()
    {
        cout << color << "变成人兽 -- 蝙蝠人形态..." << endl;
    }
    void ability()
    {
        cout << color << "万剑归宗......" << endl;
    }
};

// 定义工厂类
enum class Type : char
{
    Sheep,
    Lion,
    Bat
};
class SmileFactory
{
public:
    AbstractSmile *createSmile(Type type)
    {
        AbstractSmile *ptr = nullptr;
        switch (type)
        {
        case Type::Sheep:
            ptr = new SheepSmile;
            break;
        case Type::Lion:
            ptr = new LionSmile;
            break;
        case Type::Bat:
            ptr = new BatSmile;
            break;
        default:
            break;
        }
        return ptr;
    }
};
int main()
{
    SmileFactory* factory = new SmileFactory;
    AbstractSmile* obj = factory->createSmile(Type::Lion);
    obj->transform();
    obj->ability();
    return 0;
}