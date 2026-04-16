#ifndef AS_WEAPON_BASE_H
#define AS_WEAPON_BASE_H

namespace asGame {
class WeaponBase: public Updateable {
public:

    virtual ~WeaponBase() { }

    virtual void startFiring();
    virtual void stopFiring();

private:

};
}

#endif
