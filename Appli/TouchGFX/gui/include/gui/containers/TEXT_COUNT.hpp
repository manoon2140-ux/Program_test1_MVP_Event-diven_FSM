#ifndef TEXT_COUNT_HPP
#define TEXT_COUNT_HPP

#include <gui_generated/containers/TEXT_COUNTBase.hpp>

class TEXT_COUNT : public TEXT_COUNTBase
{
public:
    TEXT_COUNT();
    virtual ~TEXT_COUNT() {}

    virtual void initialize();
    virtual void SettextCount(int value);
protected:
};

#endif // TEXT_COUNT_HPP
