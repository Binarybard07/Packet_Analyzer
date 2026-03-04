// Simple single-threaded test version
#include <iostream>
#include "pcap_reader.h"
#include "packet_parser.h"
#include "types.h"

using namespace PacketAnalyzer;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <pcap_file>\n";
        return 1;
    }
    
    PcapReader reader;
    if (!reader.open(argv[1])) {
        return 1;
    }
    
    RawPacket raw;
    ParsedPacket parsed;
    int count = 0;
    
    std::cout << "Processing packets...\n";
    
    while (reader.readNextPacket(raw)) {
        count++;
        
        if (!PacketParser::parse(raw, parsed)) {
            continue;
        }
        
        if (!parsed.has_ip) continue;
        
        std::cout << "Packet " << count << ": " 
                  << parsed.src_ip << ":" << parsed.src_port
                  << " -> " << parsed.dest_ip << ":" << parsed.dest_port
                  << "\n";
    }
    
    std::cout << "\nTotal packets: " << count << "\n";
    reader.close();
    return 0;
}
