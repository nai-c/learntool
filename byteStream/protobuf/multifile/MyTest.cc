#include "MyTest.h"
#include "Person.pb.h"

void MyTest::test()
{
    //序列化
    Person p;
    p.set_id(10);
    p.set_age(32);
    p.set_sex("man");
    p.set_name("lucy");
    p.mutable_addr()->set_addr("上海市陆家嘴");
    p.mutable_addr()->set_num(1001);
    p.set_color(Color::Blue);

    //序列化操作
    std::string output;
    p.SerializeToString(&output);


    //反序列化操作
    Person pp;
    pp.ParseFromString(output);

    std::cout<<pp.id()<<", "<<pp.sex()<<", "<<pp.name()<<", "<<pp.age()<<", "<<pp.addr().addr()<<", "<<pp.addr().num()<<std::endl;

    std::cout<<pp.color()<<std::endl;
}