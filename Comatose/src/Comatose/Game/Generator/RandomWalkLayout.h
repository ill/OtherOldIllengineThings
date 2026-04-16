#ifndef COMA_RANDOM_WALK_LAYOUT_H_
#define COMA_RANDOM_WALK_LAYOUT_H_

#include "GeneratorLayout.h"
#include "../../../illFramework/Math/Box.h"

namespace Coma
{
class RandomWalkLayout : public GeneratorLayout {
public:
    struct RandomWalkLayoutContextInfo {
        ///the door index that was the entry into this door
        ///-1 if none
        int m_sourceDoorIndex;                  

        ///the connecting door type choice
        std::map<std::string, ObjectInfo>::iterator m_sourceDoorChoice;

        ///the length of the room branch, longer branches increase likelyhood of dead end
        size_t m_branchLength;

        ///which branch index this is
        size_t m_branchIndex;
    };

    virtual void firstRoom(GeneratorContext * currentContext);
    virtual void continueRoom(GeneratorContext * currentContext);

private:
    Box<> m_bounds;
    size_t m_numBranches;
};
}

#endif