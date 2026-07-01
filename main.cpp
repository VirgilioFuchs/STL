#include <QCoreApplication>
#include <QDebug>

template <typename T>
T display(T value){
    if constexpr(std::is_same<T, bool>::value){
        if(value){
            std::string str = "true";
            qDebug() << "The value is a boolean: " << str;
            return value;
        } 

        std::string str = "false";
        qDebug() << "The value is a boolean: " << str;
        return value;
    }

    if constexpr(std::is_same<T, int>::value){
        int add = value + 10;
        qDebug() << "The value is an integer: " << value;
        qDebug() << "Result to add this value + 10: " << add;
        return add;
    }

    if constexpr(std::is_same<T, double>::value){
        double add = value + 10.5;
        qDebug() << "The value is a double: " << value  ;
        qDebug() << "Result to add this value + 10.5: " << add;
        return add;
    }

    if constexpr(std::is_same<T, QString>::value){
        qDebug() << "The value is a QString: " << value;
        return value;
    }

    if constexpr(std::is_same<T, QObject*>::value){
        qDebug() << "The value is a QObject pointer: " << value;
        return value;
    }

    throw std::runtime_error("Unsupported type");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    display<bool>(false);
    display<int>(42);
    display<double>(3);
    display<QString>("Hello, World!");

    //if you want to use QObject, you need use pointer, because QObject is not copyable
    QObject obj;
    display<QObject*>(&obj);
    
    
    // Kill the application after displaying the values
    std::exit(0);

    return app.exec();
}
