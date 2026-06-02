#include "higherMath.hpp"
#include <iostream>
#include <ostream>
#include <utility>
#include <vector>
#include <numeric>


namespace hmp{
    enum class Error_Code {
        Success,
        Matrix_NoSolution,
        Matrix_NormalSolution,
    };
    using Result=Error_Code;
    class Fraction {
    public:
        Fraction():numerator(0),denominator(1) {}
        Fraction(int const& num,int const& den):numerator(num) {
            if (den==0) {
                std::cout<<"denominator can't be zero"<<std::endl;
                numerator=0;
                denominator=1;
                return;
            }else if (den<0) {
                numerator=-num;
                denominator=-den;
                Simplify();
                return;
            }
            denominator=den;
            Simplify();
        }
        explicit Fraction(int const& num):numerator(num),denominator(1) {}
        Fraction (Fraction const &fra) {
            this->numerator=fra.numerator;
            this->denominator=fra.denominator;
        }//重载
        bool operator!=(Fraction const& fra) const {
            return !(numerator==fra.numerator&&denominator==fra.denominator);
        }
        bool operator==(Fraction const& fra) const {
            return numerator==fra.numerator&&denominator==fra.denominator;
        }
        bool operator==(int const &num) const {
            return numerator==num&&denominator==1;
        }
        Fraction& operator=(Fraction const& fra)=default;
        Fraction& operator=(int const & num) {
            this->numerator=num;
            this->denominator=1;
            return *this;
        };
        Fraction& operator/=(int const&num) {
            this->denominator*=num;
            Simplify();
            return *this;
        }
        Fraction& operator/=(Fraction const &fra) {
            this->numerator*=fra.denominator;
            this->denominator*=fra.numerator;
            Simplify();
            return *this;
        }
        Fraction& operator*=(int const&num) {
            this->numerator*=num;
            Simplify();
            return *this;
        }
        Fraction& operator*=(Fraction const &fra) {
            this->denominator*=fra.denominator;
            this->numerator*=fra.numerator;
            Simplify();
            return *this;
        }
        Fraction& operator-=(int const &num) {
            numerator-= num * denominator;
            Simplify();
            return *this;
        }
        Fraction& operator-=(Fraction fra) {
            int const lcm = std::lcm(denominator,fra.denominator);
            complexify(lcm);
            fra.complexify(lcm);
            numerator -= fra.numerator;
            Simplify();
            return *this;
        }
        Fraction& operator+=(int const &num) {
            numerator+= num * denominator;
            Simplify();
            return *this;
        }
        Fraction& operator+=(Fraction fra) {
            int const lcm = std::lcm(denominator,fra.denominator);
            complexify(lcm);
            fra.complexify(lcm);
            numerator += fra.numerator;
            Simplify();
            return *this;
        }
        Fraction operator+(int const& num) const { // 添加了const
            Fraction result(*this);
            result.numerator += num * result.denominator;
            result.Simplify();
            return result;
        }
        Fraction operator+(Fraction fra) const { // 添加了const
            Fraction result(*this);
            int const lcm = std::lcm(result.denominator, fra.denominator);
            result.complexify(lcm);
            fra.complexify(lcm);
            result.numerator += fra.numerator;
            result.Simplify();
            return result;
        }
        Fraction operator-(int const& num) const { // 添加了const
            Fraction result(*this);
            result.numerator -= num * result.denominator;
            result.Simplify();
            return result;
        }
        Fraction operator-(Fraction fra) const { // 添加了const
            Fraction result(*this);
            int const lcm = std::lcm(result.denominator, fra.denominator);
            result.complexify(lcm);
            fra.complexify(lcm);
            result.numerator -= fra.numerator;
            result.Simplify();
            return result;
        }
        Fraction operator/(int const& num) const { // 添加了const
            Fraction result(*this);
            result.denominator *= num;
            result.Simplify();
            return result;
        }
        Fraction operator/(Fraction const& fra) const { // 添加了const
            Fraction result(*this);
            result.numerator *= fra.denominator;
            result.denominator *= fra.numerator;
            result.Simplify();
            return result;
        }
        Fraction operator*(int const& num) const { // 添加了const
            Fraction result(*this);
            result.numerator *= num;
            result.Simplify();
            return result;
        }
        Fraction operator*(Fraction const& fra) const { // 添加了const
            Fraction result(*this);
            result.numerator *= fra.numerator;
            result.denominator *= fra.denominator;
            result.Simplify();
            return result;
        }
        [[nodiscard]] Fraction Inverted()const  {
            Fraction result(denominator,numerator);
            return result;
        }
        [[nodiscard]] int Translate() const{
            if (denominator!=1) {
                std::cout<<"Translate wrong,cant be int"<<std::endl;
                return 0;
            }
            return numerator;
        }
        [[nodiscard]] int GetDen()const {
            return denominator;
        }
    private:
        void Simplify() {
            if (numerator%denominator==0||denominator%numerator==0) {
                return;
            }
            int const factor=std::gcd(numerator,denominator);
            numerator/=factor;
            denominator/=factor;
        }
        void complexify(int const&factor) {
            numerator*=factor;
            denominator*=factor;
        }
        int numerator;
        int denominator;
    };
    class Expectation final :public std::exception {
    public:
        Expectation(const Error_Code& code,std::string& msg):code(code),msg(std::move(msg)){};
    private:
        Error_Code code;
        std::string  msg;
    };
    class Matrix {
    private:
        void swap (int const line_one,int const line_two) {
            std::swap(matrix[line_one],matrix[line_two]);
        }
        void Div(int const changing_line,int const data_line,int const line) {
            Fraction const times=matrix[changing_line][line]/matrix[data_line][line];
            std::vector<Fraction> plus_template;
            for (Fraction const&val:matrix[data_line]) {
                plus_template.push_back(val*times);
            }
            for (int i=0;i<matrix[0].size();i++) {
                matrix[changing_line][i]-=plus_template[i];
            }
        }
        void Plus(int const line,Fraction const& times) {
            for (int i=0;i<matrix[0].size();i++) {
                matrix[line][i]*=times;
            }
        }
        std::vector<std::vector<Fraction>>matrix;
        std::vector<int>final_Result;
    public:
        explicit Matrix(std::vector<std::vector<int>>const&Primary_Matrix) {
            for (std::vector<int>const&i:Primary_Matrix) {
                std::vector<Fraction>temp_template;
                for (int j:i) {
                    Fraction temp(j);
                    temp_template.push_back(temp);
                }
                matrix.push_back(temp_template);
            }
        }
        explicit Matrix(std::vector<std::vector<Fraction>> const &Primary_Matrix):matrix(Primary_Matrix){}
        Result Matrix_Calculate() {
            for (int time=0;time<matrix.size();time++) {  //这里表示的是列，因为主元的数量要和矩阵秩的数量一致，应为正方形
                for (int i=time;i<matrix.size();i++) {    //这里的逻辑比较难难以理解，主要在于time既可以表示行也可以表示列
                    if (matrix[i][time]==1) {             //由于主元行的行和列是一样的数字，所以这里就牺牲了一些可读性换取了性能
                        swap(i,time);
                        break;
                    }else if (matrix[i][time]!=1&&matrix[i][time]!=0) {   //这个循环会寻找第time列的主元行
                        Plus(i,matrix[i][time].Inverted());
                        swap(i,time);
                        break;
                    }
                }
                for (int i=0;i<matrix.size();i++) {
                    if (matrix[i][time]!=0) {
                        Div(i,time,time);
                    }
                }
            }
            for (int i=0;i<matrix.size();i++) {
                bool is_dead_line=true;
                for (Fraction const&fra:matrix[i]) {
                    if (fra!=0) {
                        is_dead_line=false;
                    }
                }
                if (is_dead_line) {
                    matrix.erase(matrix.begin()+i);
                }
            }
            if (matrix.size()>matrix[0].size()) {
                return Error_Code::Matrix_NoSolution;
            }else if (matrix.size()==matrix[0].size()) {
                return Error_Code::Matrix_NormalSolution;
            }
            std::vector<Fraction>Primary_Result;
            for (auto const&val:matrix) {
                Fraction summerize;
                for (size_t i=matrix.size();i<val.size();i++) {
                    summerize-=val[i];
                }
                Primary_Result.push_back(summerize);
            }
            int lcm=1;
            for (Fraction const&fra:Primary_Result) {
                lcm=std::lcm(lcm,fra.GetDen());
            }
            for (Fraction& fra:Primary_Result) {
                fra*=lcm;
                final_Result.push_back(fra.Translate());
            }
            return Error_Code::Success;
        }
        void ShowResult()const {
            for (int const number:final_Result) {
                std::cout<<number<<" ";
            }
        }
        [[nodiscard]] auto GetResult()const {
            return final_Result;
        }
    };
}
