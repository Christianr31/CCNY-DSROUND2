#include <iostream>
#include <array>

#include algorithm

int main()
{
    //arrays suffer from the problem that you need to know the size of them before them
    std::array<int, 10> b;

    for (int i=0;i<10; i++ ){
        b[i]= something();
    }

    for (int i=0; i< b.size();i++){
        b[i]=something();
    }

    // for (std::array<int, 10>::iterator i= b.begin();i != b.end();++i)
    // {
    //     *i = something();
    // }

    //modern c++
    for (auto i=b.begin();i != b.end(); ++i){
        *i = something();
    }

    for (auto& i:b){
        i = something();
    }


    std::fill(b.begin(),b.end(),something());

    b={1,2,3,4,5,6,7,8,9,0};

    return 0;
}