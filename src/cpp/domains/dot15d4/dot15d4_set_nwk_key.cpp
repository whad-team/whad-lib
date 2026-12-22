#include <cstring>
#include <dot15d4/networkkey.hpp>

using namespace whad::dot15d4;

/**
 * @brief   Parse a message as a NetworkKey message.
 */
NetworkKey::NetworkKey(Dot15d4Msg &message) : Dot15d4Msg(message)
{
    this->unpack();
}

/**
 * @brief       NetworkKey message constructor.
 * @param[in]   key   16-byte network key to provision
 **/
NetworkKey::NetworkKey(const uint8_t key[16]) : Dot15d4Msg()
{
    memcpy(m_key, key, 16);          
}

/**
 * @brief   Pack parameters into a Dot15d4Msg object
 */
void NetworkKey::pack()
{
    whad_dot15d4_set_network_key(
        this->getMessage(),
        m_key
    );
}

/**
 * @brief   Extract parameters from a Dot15d4Msg
 */
void NetworkKey::unpack()
{
    whad_result_t result;
    uint8_t key[16];

    result = whad_dot15d4_set_network_key_parse(
        this->getMessage(),
        key
    );

    if (result == WHAD_ERROR)
    {
        throw WhadMessageParsingError();
    }
    else
    {
        memcpy(m_key, key, 16);
    }
}

/**
 * @brief   Retrieve the network key
 * @retval  Pointer to the 16-byte key
 */
uint8_t *NetworkKey::getKey()
{
    return m_key;
}