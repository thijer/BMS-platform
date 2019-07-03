#include "Network.h"

Network::Network(  
    EthernetClass* eth,
    const uint8_t *mac_address, 
    IPAddress local_ip, 
    IPAddress dns_server, 
    IPAddress gateway, 
    IPAddress subnet
):
    mEth(eth),
    mMAC(mac_address),
    mLocalIP(local_ip),
    mDNSServer(dns_server),
    mGateway(gateway),
    mSubnet(subnet)
{
	
}

Network::Network(  
    EthernetClass* eth,
    const uint8_t *mac_address, 
    IPAddress local_ip
):
    mEth(eth),
    mLocalIP(local_ip),
    mMAC(mac_address)
{
	
}

Network::~Network()
{
	
}

void Network::Init()
{
    pinMode(4, OUTPUT);
    pinMode(6, OUTPUT);
    pinMode(10, OUTPUT);
    digitalWrite(4, HIGH);
    digitalWrite(6, HIGH);
    digitalWrite(10, LOW);
    if(!mEth->begin((uint8_t*)mMAC))
    {
        mEth->begin((uint8_t*)mMAC, mLocalIP);
    }
}

void Network::Maintain()
{
    // int LinkState = mEth->linkStatus();
    // if(LinkState == LinkOFF) mLastError = ERR_ETHERNET_DISCONNECTED;
    
    byte status = mEth->maintain();
    if(status == 1) mLastError = ERR_ETHERNET_DHCP_RENEW;
    if(status == 3) mLastError = ERR_ETHERNET_DHCP_BIND;
    else mLastError = ERR_NO_BMS_ERROR;
}

// void Network::Update()
// {

// }

BMS_ERROR Network::GetError()
{
    return mLastError;
}