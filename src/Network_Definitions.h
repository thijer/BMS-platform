#ifndef NETWORK_DEFINITIONS_H
#define NETWORK_DEFINITIONS_H
#include "Network/Network.h"
#include "IPAddress.h"

// in this header, all data regarding network connectivity are defined.

// define the network interface to be used. 
// When using the industruino or the arduino ethernet shield, use EthernetClient.
// When using wifi enabled boards, use WiFiClient
#define NETWORK_STATIC_IP IPAddress(192,168,178,4)

const uint8_t MAC_ADDRESS[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };

Network EthInterface(&Ethernet, MAC_ADDRESS, NETWORK_STATIC_IP);


// void SetupEthernet()
// {
//     pinMode(4, OUTPUT);
//     pinMode(6, OUTPUT);
//     pinMode(10, OUTPUT);
//     digitalWrite(4, HIGH);
//     digitalWrite(6, HIGH);
//     digitalWrite(10, HIGH);
// }

#endif