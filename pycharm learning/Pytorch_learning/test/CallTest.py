class Person:
    def __call__(self, name):
        print("__call__"+"Hello"+name)

    def hello(self,name):
        print("Hello"+name)


person = Person()
person("zhangsan") #不需要.hello
person.hello("lisi")
