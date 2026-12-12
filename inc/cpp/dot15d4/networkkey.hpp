#ifndef __INC_WHAD_DOT15D4_NETWORK_KEY_HPP
#define __INC_WHAD_DOT15D4_NETWORK_KEY_HPP

#include <string>
#include "message.hpp"
#include "common.hpp"
#include <dot15d4/base.hpp>



namespace whad::dot15d4 {

    class NetworkKey : public Dot15d4Msg
    {
        public:
            NetworkKey(Dot15d4Msg &message);
            NetworkKey(const uint8_t key[16]);

            /* Getters. */
            uint8_t *getKey(); 

            

        private:
            void pack();
            void unpack();

            uint8_t m_key[16];
            
    };

}

#endif /* __INC_WHAD_DOT15D4_NETWORK_KEY_HPP */
