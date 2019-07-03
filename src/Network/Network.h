#ifndef NETWORK_H
#define NETWORK_H
#include <IPAddress.h>
#include <SPI.h>
#include <Ethernet2.h>
#include "../Entity/Entity.h"
#include "../include/BMS_Error.h"
/* Wrapper class to use the EthernetClass 
 * within the BMS handler maintanance system.
 * */
class Network: public Entity
{
	public:
	Network(EthernetClass* eth, const uint8_t *mac_address, IPAddress local_ip);
	~Network();
	// interface specializations from entity interface
	void Init();
	void Maintain();
	// void Update();
	BMS_ERROR GetError();
	
	protected:
	
	private:
	Network(EthernetClass* eth, const uint8_t *mac_address, IPAddress local_ip, IPAddress dns_server, IPAddress gateway, IPAddress subnet);
	EthernetClass* mEth;
	IPAddress mLocalIP;
	IPAddress mGateway;
	IPAddress mDNSServer;
	IPAddress mSubnet;
	const uint8_t* mMAC;
	BMS_ERROR mLastError;
};


#endif