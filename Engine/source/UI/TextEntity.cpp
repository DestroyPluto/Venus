#include "TextEntity.h"

using namespace engine;

TextEntity::TextEntity(std::string text, FontDetails fontDetails) : UIEntity() {
    m_fontDetails = fontDetails;
    setText(text);
}

TextEntity::TextEntity(std::string text, bool monospace, bool bold, bool italic, int size) : UIEntity() {
    m_fontDetails.monospace = monospace;
    m_fontDetails.bold = bold;
    m_fontDetails.italic = italic;
    m_fontDetails.size = size;
    setText(text);
}