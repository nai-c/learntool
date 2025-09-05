// let tmp = 55;

// enum Color{
//     red,
//     blue,
//     gree
// }

// let num = [1,2,3,4]
// let names = ["lige", "wang xu"];

// let color = Color.red;
// console.log(`hello ${num[1]} world`);

// let x = 10;
// console.log(Color.red)
// console.log(typeof Color)

// type NewNumber = number;

// let nuf: NewNumber = 3;
// console.log(typeof nuf)


// let nums = [1, 2, 3, 4, 5];

// for (let j in nums) {
//     console.log(nums[j])
// }

// interface IPerson{
//     firstname: string,
//     lastname: string,
//     sayHi: ()=>string
// }

// var customer: IPerson = {
//     firstname: "tom",
//     lastname: "hongwei",
//     sayHi:():string=>{return "Hi world"}
// }

// console.log(customer.firstname);
// console.log(customer.lastname);
// console.log(customer.sayHi());

// 类 面向对象
// class Car {
//     engine: string;
//     constructor(engine: string) {
//         this.engine = engine;
//     }

//     disp(): void {
//         console.log("engine: " + this.engine);
//     }
// }


// var aodi = new Car("mali24");

// console.log("型号: ", aodi.engine);

// aodi.disp();

// class Shape {
//     Area: number;
//     constructor(a: number) {
//         this.Area = a;
//     }
// }

// class Circle extends Shape {
//     disp(): void {
//         console.log("circle area :" + this.Area);
//     }
// }

// var obj = new Circle(24);
// obj.disp();

// class Person { }
// var obj1 = new Person()
// var isPerson = obj1 instanceof Person;
// console.log("obj 对象是 Person 类实例化来的吗？ " + isPerson);




//泛型

function log<T>(log: T): T {
    console.log(log);
    console.log(typeof log)
    return log
}

var result = log<string>("hello")
console.log(result);
