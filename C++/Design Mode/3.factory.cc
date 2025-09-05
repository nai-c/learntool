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

// 定义工厂类-父类

class AbstractFactory
{
public:
    virtual AbstractSmile *createSmile() = 0;
    virtual ~AbstractFactory() {}
};
// sheep smile factory class
class SheepFactory : public AbstractFactory
{
public:
    AbstractSmile *createSmile()
    {
        return new SheepSmile;
    }
    ~SheepFactory()
    {
        cout << "SheepFactory destory..." << endl;
    }
};
// lion smile factory class
class LionFactory : public AbstractFactory
{
public:
    AbstractSmile *createSmile()
    {
        return new LionSmile;
    }
    ~LionFactory()
    {
        cout << "LionFactory destory..." << endl;
    }
};
// bat smile factory class
class BatFactory : public AbstractFactory
{
public:
    AbstractSmile *createSmile()
    {
        return new BatSmile;
    }
    ~BatFactory()
    {
        cout << "BatFactory destory..." << endl;
    }
};

int main()
{
    AbstractFactory *factory = new LionFactory;
    AbstractSmile *obj = factory->createSmile();
    obj->transform();
    obj->ability();
    delete obj;
    delete factory;
    return 0;
}