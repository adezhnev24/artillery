#pragma once
#include <string>
#include <exception>

struct Exception : std::exception {
private:
    std::string error_text;
    
public:
    explicit Exception(const std::string& err) : error_text(err) {}
    const char* what() const noexcept override {return error_text.c_str();}
    const std::string& str() const noexcept {return error_text;}
};

struct Index_Out_Of_Range : Exception {
public:
    explicit Index_Out_Of_Range(const std::string& err) : Exception(err) {}
};

struct Invalid_Argument : Exception {
public:
    explicit Invalid_Argument(const std::string& err) : Exception(err) {}
};

struct Underflow_Error : Exception {
public:
    explicit Underflow_Error(const std::string& err) : Exception(err) {}
};

struct Overflow_Error : Exception {
public:
    explicit Overflow_Error(const std::string& err) : Exception(err) {}
};

struct Domain_Error : Exception {
public:
    explicit Domain_Error(const std::string& err) : Exception(err) {}
};

struct Runtime_Error : Exception {
public:
    explicit Runtime_Error(const std::string& err) : Exception(err) {}
};