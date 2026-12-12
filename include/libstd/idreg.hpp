#pragma once
#include <algorithm>
#include <libstd/vector.hpp>

namespace STDLib {
    template<typename T, T invalidID>
    class IDRegistry {
    public:
        T allocate() {
            T id = invalidID;

            if (freeIDs.size()) {
                id = freeIDs.back();
                freeIDs.pop_back();
            }

            else if (nextID != invalidID) id = nextID++;

            return id;
        }

        void free(T id) {
            if (id == invalidID) return;
            
            if (std::find(freeIDs.begin(), freeIDs.end(), id) == freeIDs.end()) freeIDs.push_back(id);
        }

    private:
        STDLib::Vector<T> freeIDs;
        T nextID = 0;
    };
}