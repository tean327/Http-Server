#ifndef IPV4_H_
#define IPV4_H_
#include <stdint.h>
 
/*-------------------Pack / get / set------------------*/
uint32_t ipv4_pack(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
uint8_t ipv4_get_octet(uint32_t ip, int index);               
void ipv4_set_octet(uint32_t *ip, int index, uint8_t value);
/*-----------------------------------------------------*/
 
/*--------------------Masks--------------------*/
uint32_t mask_from_prefix(int prefix);
int prefix_from_mask(uint32_t mask);
int is_valid_mask(uint32_t mask);
/*---------------------------------------------*/
 
/*------------------Subnets------------------*/
uint32_t network_address(uint32_t ip, uint32_t mask);
uint32_t broadcast_address(uint32_t ip, uint32_t mask);
int is_in_subnet(uint32_t ip, uint32_t network, uint32_t mask);
uint32_t host_count(int prefix);
int is_private(uint32_t ip);
/*-------------------------------------------*/
 
/*---Not really bits manipulation but wanted to train my strs---*/
void ipv4_to_string(uint32_t ip, char *buf);
/*--------------------------------------------------------------*/

uint32_t swapIpv4(uint32_t ip);

#endif