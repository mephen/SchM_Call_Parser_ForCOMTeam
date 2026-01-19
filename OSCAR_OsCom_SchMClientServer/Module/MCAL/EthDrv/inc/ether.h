#ifndef ETHER_H
#define ETHER_H

/*mac to network*/
void ether_aton(uint64 *ret, uint8 *mac_str);

/* host to network short*/
uint16 ether_htons(uint16 type);

#endif/*ETHER_H*/