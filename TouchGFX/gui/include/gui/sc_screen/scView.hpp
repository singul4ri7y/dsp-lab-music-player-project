#ifndef SCVIEW_HPP
#define SCVIEW_HPP

#include <gui_generated/sc_screen/scViewBase.hpp>
#include <gui/sc_screen/scPresenter.hpp>

class scView : public scViewBase
{
public:
    scView();
    virtual ~scView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // SCVIEW_HPP
