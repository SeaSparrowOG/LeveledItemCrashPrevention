#include "Validation.hpp"

namespace Validation
{
    void Historian::RecordTransaction(RE::FormID targetListID, RE::FormID addition) {
        (void)targetListID;
        (void)addition;
    }

    bool Historian::Save(SKSE::SerializationInterface *intfc) {
        (void)intfc;
        return true;
    }
    bool Historian::Revert(SKSE::SerializationInterface *intfc) {
        (void)intfc;
        return true;
    }
    bool Historian::Load(SKSE::SerializationInterface *intfc) {
        (void)intfc;
        return true;
    }
}