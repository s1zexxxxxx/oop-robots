#ifndef STATUS_HPP
#define STATUS_HPP

class Robot;

class Status{
public:
    virtual void apply(Robot& target) const = 0;
    virtual ~Status() = 0;
};


#endif
