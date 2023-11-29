#include <light_section.h>

/**
 * Parametrized constructor for Light Section class
 * 
 * @param sdaPin SDA Pin
 * @param sclPin SCL Pin
 * @param dataPin DATA_PIN from LIGHT_PINS struct in config.h
 * @param id lampost led id
 * @param leds vector of LED lights in light section
 */
LightSection::LightSection()
{
    this->isBlinking = false;
}

/**
 * Parametrized constructor for Light Section class
 * 
 * @param sdaPin SDA Pin
 * @param sclPin SCL Pin
 * @param dataPin DATA_PIN from LIGHT_PINS struct in config.h
 * @param id lampost led id
 * @param leds vector of LED lights in light section
 */
LightSection::LightSection(int sdaPin, int sclPin, int dataPin, int id, int color, std::vector<int> leds)
{
    this->sdaPin = sdaPin;
    this->sclPin = sclPin;
    this->dataPin = dataPin;
    this->id = id;
    this->isBlinking = true;
    this->color = color;
    for (int i = 0; i < leds.size(); i++)
    {
        (this->leds).push_back(leds[i]);
    }
}

/**
 * Accessor function for sdaPin class member
 * 
 * @return SDA Pin integer
 */
int LightSection::getSDAPin()
{
    return this->sdaPin;
}

/**
 * Accessor function for sclPin class member
 * 
 * @return SCL Pin integer
 */
int LightSection::getSCLPin()
{
    return this->sclPin;
}

/**
 * Accessor function for dataPin class member
 * 
 * @return Data Pin (DATA_PIN from LIGHT_PINS in config.h) integer
 */
int LightSection::getDataPin()
{
    return this->dataPin;
}

/**
 * Accessor function for id class member
 * 
 * @return id for light section
 */
int LightSection::getID()
{
    return this->id;
}

/**
 * Accessor function for color class member
 * 
 * @return color (int from FastLED.h) for light section
 */
int LightSection::getColor()
{
    return this->color;
}

/**
 * Accessor function for isBlinking class member
 * 
 * @return boolean whether the colors are blinking or not
 */
boolean LightSection::getIsBlinking()
{
    return this->isBlinking;
}

/**
 * Accessor function for leds class member
 * 
 * @return std::vector<int> of leds
 */
std::vector<int> LightSection::getLeds()
{
    return this->leds;
}

/**
 * Modifier function for sdaPin class member
 * 
 * @param sdaPin SDA Pin to set sdaPin class member to
 */
void LightSection::setSDAPin(int sdaPin)
{
    this->sdaPin = sdaPin;
}

/**
 * Modifier function for sclPin class member
 * 
 * @param sclPin SCL Pin to set sdaPin class member to
 */
void LightSection::setSCLPin(int sclPin)
{
    this->sclPin = sclPin;
}

/**
 * Modifier function for dataPin class member
 * 
 * @param dataPin new DATA_PIN from LIGHT_PINS struct in config.h
 */
void LightSection::setDataPin(int dataPin)
{
    this->dataPin = dataPin;
}

/**
 * Modifier function for id class member
 * 
 * @param id id of light section
 */
void LightSection::setID(int id)
{
    this->id = id;
}

/**
 * Modifier function for color class member
 * 
 * @param color color (int from FastLED.h) of led lights
 */
void LightSection::setColor(int color)
{
    this->color = color;
}

/**
 * Modifier function for color class member
 * 
 * @param color color (int from FastLED.h) of led lights
 */
void LightSection::setColor(int color)
{
    this->color = color;
}