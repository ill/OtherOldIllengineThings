#ifndef AS_UPDATEABLE_H_
#define AS_UPDATEABLE_H_

namespace asGame {

class Updateable {
public:
    virtual ~Updateable() {}

    /**
    Code that runs at the beginning of a world update before the physics are updated.
    */
    virtual void beginUpdate(float seconds) {}

    /**
    Code that runs during a world update.  Physics are also updated during this step.
    */
    virtual void update(float seconds) {}

    /**
    Code that runs at the end of a world update.
    This is after physics are updated and before the graphics and sound are rendered.
    */
    virtual void endUpdate(float seconds) {}
};
}

#endif
