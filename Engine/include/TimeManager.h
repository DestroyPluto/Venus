#pragma once

namespace engine {
    class TimeManager {
    public:
        //return delta time in seconds.
        double getDeltaTime() { return (double)(m_deltaTime) * 0.000000001L; }
        void setDeltaTime(uint64_t deltaTime) { m_deltaTime = deltaTime; }
    private:
        uint64_t m_deltaTime;
    };

}