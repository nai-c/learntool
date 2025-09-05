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

    //序列化操作
    std::string output;
    p.SerializeToString(&output);


    //反序列化操作
    Person pp;
    pp.ParseFromString(output);

    std::cout<<pp.id()<<", "<<pp.sex()<<", "<<pp.name()<<", "<<pp.age()<<std::endl;
}