#include"ipv4.h"
#include <string.h>
 


/// @brief Pack 4 bytes into 32bits that represent an ipv4 address 
/// @param a byte n°1
/// @param b byte n°2
/// @param c byte n°3
/// @param d byte n°4
/// @return the full ipv4
uint32_t ipv4_pack(uint8_t a, uint8_t b, uint8_t c, uint8_t d)
{
    return  ((uint32_t)a << 24) | ((uint32_t)b << 16)  | ((uint32_t) c << 8) | d;
}

/// @brief Returns an octet from an ipv4 based on an index (0 the left octet, 3 the right one);
/// @param ip the ipv4
/// @param index the index (from 0 to 3)
/// @return the octet
uint8_t  ipv4_get_octet(uint32_t ip, int index)
{
    return (ip >> (24 - 8*index)) & 0xFF;
}

/// @brief Set an octet based on an index (0 the left one, 3 the right one)
/// @param ip the ipv4
/// @param index the index (from 0 to 3)
/// @param value the value that you want to put as new octet
void ipv4_set_octet(uint32_t *ip, int index, uint8_t value)
{
    int shift = 24 - index * 8;
    *ip = *ip & ~(0xFFu << shift) | (uint32_t)value << shift;
}


/// @brief Create a mask ip address from a prefix
/// @param prefix the prefix (should be between 0 and 32)
/// @return the ipv4 address
uint32_t mask_from_prefix(int prefix)
{
    return (prefix != 0) ? ~0u << (32-prefix) : 0;/*evite debordement quand prefix == 0*/
}

/// @brief Get the prefix from a mask ip address
/// @param mask the mask ip address
/// @return the prefix
int prefix_from_mask(uint32_t mask)
{
    int count = 0;
    /*Check if the most left bit of a sequence is a 1*/
    while (((mask>>31) & 0x1) == 0x1)
    {
        /*
            While it is true we need to increment the count because a mask look like this
            1111111110000000
            so to have the prefix we need the number of consecutive 1 inside the mask
        */
        count++;
        /*We shift the mask one bit to the left to check the next bit in the conditional*/
        mask <<= 1;
    }
    return count;
}

/// @brief Check if an ip addres is a valid mask (to be it should be n 1 next to each other and k 0 next to each other)
/// @param mask the ip address
/// @return 0 if not valid 1 if valid
int is_valid_mask(uint32_t mask)
{
    int count = 0;
    while (((mask>>31) & 0x1) == 0x1)
    {
        count++;
        mask <<= 1;
    }

    return mask == 0;
}

/// @brief Returns the address of the subnet that ip belongs to based on a mask
/// @param ip the ipv4 address
/// @param mask the mask
/// @return the network address
uint32_t network_address(uint32_t ip, uint32_t mask)
{
    return ip & mask;
}


/// @brief Get the broadcast address of a subnet using a certain mask
/// @param ip an ip that is inside the subnet
/// @param mask the mask
/// @return the broadcast address
uint32_t broadcast_address(uint32_t ip, uint32_t mask)
{
    return ip | ~mask;
}


/// @brief Check if an ip address is inside the subnet of a network with a certain mask
/// @param ip the ip address
/// @param network the network
/// @param mask the mask
/// @return 1 if it's in the subnet 0 if not
int is_in_subnet(uint32_t ip, uint32_t network, uint32_t mask)
{
    return network_address(ip, mask) == network_address(network, mask);
}

/// @brief Get the number of ip address we can use in a subnet
/// @param prefix the prefix
/// @return the number of usable ip address
uint32_t host_count(int prefix)
{
    return (1u<<(32-prefix))-2; //1u<<(32-prefix) is the same as 2^(32-prefix)
}

/// @brief Check if an ip is private
/// @param ip the ip
/// @return 0 is public 1 if private
int is_private(uint32_t ip)
{
    uint32_t mask16 = mask_from_prefix(16);

    /*if an ip is between 172.16.0.0 and 172.31.255.255*/
    int isMoreThan17216 = 0;
    for(int i = 16; i <= 31; i++)
    {
        if(is_in_subnet(ip, ipv4_pack(172, i, 255, 255),mask16))
            isMoreThan17216 = 1;
    }
    return is_in_subnet(ip, ipv4_pack(10,255,255,255),mask_from_prefix(8)) 
        || is_in_subnet(ip, ipv4_pack(192, 168, 255, 255),mask16) 
        || isMoreThan17216;
}

/// @brief Stock the string version of an ip into a buffer
/// @param ip the ipv4 address
/// @param buf the buffer (must be at least of length 16)
void ipv4_to_string(uint32_t ip, char *buf)
{
    int index = 0;
    int written = 0;/*Set a verifier si un octet a déjà ete ecrit comme ca si c'est le cas on sait qu'on doit quand meme ecrire les nb mm si 0*/
    for(int i = 1; i < 16; i++)
    {
        if((i) % 4 == 0)
        {
            buf[index++] = '.';
            written = 0; /*On commence un nouvel octet donc un remet written a false*/
        }
        else
        {
            uint8_t octet = ipv4_get_octet(ip, (i/4));
            for(int j = 1; j < 4-(i%4); j++)
                octet /= 10;
            int nb = octet % 10;
            if(nb != 0 || written || i % 4 == 3/*si c'est le chiffre des unités, si on a par exemple octet = 000 on veut quand mm marqué un 0*/)
            {
               buf[index++] = '0' + nb;
               written = 1;
            }
        }
    }
    buf[index] = '\0';

    //version snprintf
    //snprintf(buf, 16, "%d.%d.%d.%d",
    //          ipv4_get_octet(ip, 0), ipv4_get_octet(ip, 1),
    //          ipv4_get_octet(ip, 2), ipv4_get_octet(ip, 3));
}


uint32_t swapIpv4(uint32_t ip)
{
    return ipv4_pack((ip & 0xFF), (ip >> 8) & 0xFF,
                     (ip >> 16) & 0xFF, (ip >> 24) & 0xFF);
}