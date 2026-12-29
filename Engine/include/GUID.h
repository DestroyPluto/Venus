#pragma once
#include <cstdint>
#include <string>

namespace engine {
    class GUID {
    public:
        GUID();
        GUID(GUID& parent);
        GUID(const GUID& other);

        uint32_t getChildGuid() { return m_nextChildGuid++; }
        std::string getGUID() const;
        uint64_t getGUIDAsInt() const;
    private:
        uint32_t m_BaseGuid;
        uint32_t m_childGuid;
        uint32_t m_nextChildGuid = 0;
    };
}