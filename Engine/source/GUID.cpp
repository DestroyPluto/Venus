#include "GUID.h"
#include <string>

using namespace engine;

GUID::GUID() {
    static uint32_t s_nextBaseGuid = 0;
    m_BaseGuid = s_nextBaseGuid++;
}

GUID::GUID(GUID& parent) {
    m_BaseGuid = parent.m_BaseGuid;
    uint32_t s_nextChildGuid = 0;
    m_childGuid = s_nextChildGuid++;
}

GUID::GUID(const GUID& other) {
    m_BaseGuid = other.m_BaseGuid;
    m_childGuid = other.m_childGuid;
    m_nextChildGuid = other.m_nextChildGuid;
}

std::string GUID::getGUID() const { 
    return std::to_string(m_BaseGuid) + "." + std::to_string(m_childGuid); 
}

uint64_t GUID::getGUIDAsInt() const {
    return (static_cast<uint64_t>(m_BaseGuid) << 32) | m_childGuid;
}