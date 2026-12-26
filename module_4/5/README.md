PC1> show ip

NAME        : PC1[1]
IP/MASK     : 10.10.141.10/24
GATEWAY     : 10.10.141.4
DNS         : 
MAC         : 00:50:79:66:68:00
LPORT       : 28820
RHOST:PORT  : 127.0.0.1:28821
MTU         : 1500

PC2> show ip

NAME        : PC2[1]
IP/MASK     : 10.10.152.10/24
GATEWAY     : 10.10.152.5
DNS         : 
MAC         : 00:50:79:66:68:01
LPORT       : 28822
RHOST:PORT  : 127.0.0.1:28823
MTU         : 1500

PC3> show ip

NAME        : PC3[1]
IP/MASK     : 10.30.163.10/24
GATEWAY     : 10.30.163.6
DNS         : 
MAC         : 00:50:79:66:68:02
LPORT       : 28824
RHOST:PORT  : 127.0.0.1:28825
MTU         : 1500

PC4> show ip

NAME        : PC4[1]
IP/MASK     : 10.30.174.10/24
GATEWAY     : 10.30.174.7
DNS         : 
MAC         : 00:50:79:66:68:03
LPORT       : 28826
RHOST:PORT  : 127.0.0.1:28827
MTU         : 1500

PC5> show ip

NAME        : PC5[1]
IP/MASK     : 10.40.185.10/24
GATEWAY     : 10.40.185.8
DNS         : 
MAC         : 00:50:79:66:68:04
LPORT       : 28828
RHOST:PORT  : 127.0.0.1:28829
MTU         : 1500

R1#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R5               Fas 0/0            166        R S I      3640      Fas 2/0
R1#
R1#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.10.15.1      YES NVRAM  up                    up      
FastEthernet1/0            unassigned      YES NVRAM  up                    up      
FastEthernet1/0.12         10.20.12.1      YES NVRAM  up                    up      
FastEthernet1/0.13         10.20.13.1      YES NVRAM  up                    up      
R1#show ip route          
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 6 subnets
C       10.10.15.0 is directly connected, FastEthernet0/0
C       10.20.12.0 is directly connected, FastEthernet1/0.12
C       10.20.13.0 is directly connected, FastEthernet1/0.13
R       10.10.45.0 [120/1] via 10.10.15.5, 00:00:09, FastEthernet0/0
R       10.10.141.0 [120/2] via 10.10.15.5, 00:00:09, FastEthernet0/0
R       10.10.152.0 [120/1] via 10.10.15.5, 00:00:09, FastEthernet0/0
R1#
R1#show ip ospf
 Routing Process "ospf 1" with ID 1.1.1.1
 Start time: 00:00:05.728, Time elapsed: 00:01:50.120
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 It is an autonomous system boundary router
 Redistributing External Routes from,
    rip with metric mapped to 100, includes subnets in redistribution
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 4. Checksum Sum 0x018DEF
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 1. 1 normal 0 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area BACKBONE(0) (Inactive)
        Number of interfaces in this area is 2
        Area has no authentication
        SPF algorithm last executed 00:01:54.176 ago
        SPF algorithm executed 1 times
        Area ranges are
        Number of LSA 1. Checksum Sum 0x00EBD5
        Number of opaque link LSA 0. Checksum Sum 0x000000
        Number of DCbitless LSA 0
        Number of indication LSA 0
        Number of DoNotAge LSA 0
        Flood list length 0
 

R2#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
Layer2Switch-1   Fas 0/0            138        R S I      IOSv      Gig 0/1
R6               Fas 1/0            143        R S I      3640      Fas 0/0
R2#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            unassigned      YES NVRAM  up                    up      
FastEthernet0/0.12         10.20.12.2      YES NVRAM  up                    up      
FastEthernet0/0.23         10.20.23.2      YES NVRAM  up                    up      
FastEthernet1/0            10.30.26.2      YES NVRAM  up                    up      
R2#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
O IA    10.40.38.0 [110/2] via 10.20.23.3, 00:02:15, FastEthernet0/0.23
C       10.20.23.0 is directly connected, FastEthernet0/0.23
C       10.30.26.0 is directly connected, FastEthernet1/0
O E2    10.10.15.0 [110/100] via 10.20.12.1, 00:02:15, FastEthernet0/0.12
C       10.20.12.0 is directly connected, FastEthernet0/0.12
O       10.20.13.0 [110/2] via 10.20.23.3, 00:02:15, FastEthernet0/0.23
                   [110/2] via 10.20.12.1, 00:02:15, FastEthernet0/0.12
O E2    10.10.45.0 [110/100] via 10.20.12.1, 00:02:15, FastEthernet0/0.12
O       10.30.37.0 [110/3] via 10.30.26.6, 00:04:44, FastEthernet1/0
O       10.30.67.0 [110/2] via 10.30.26.6, 00:04:44, FastEthernet1/0
O E2    10.10.141.0 [110/100] via 10.20.12.1, 00:02:17, FastEthernet0/0.12
O E2    10.10.152.0 [110/100] via 10.20.12.1, 00:02:17, FastEthernet0/0.12
          
R2#how ip ospf
    ^
% Invalid input detected at '^' marker.

R2#show ip ospf
 Routing Process "ospf 1" with ID 2.2.2.2
 Start time: 00:00:04.636, Time elapsed: 00:05:56.360
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 It is an area border router
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 4. Checksum Sum 0x018DEF
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 2. 2 normal 0 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area BACKBONE(0)
        Number of interfaces in this area is 2
        Area has no authentication
        SPF algorithm last executed 00:02:47.792 ago
        SPF algorithm executed 4 times
        Area ranges are
        Number of LSA 18. Checksum Sum 0x0A0671
        Number of opaque link LSA 0. Checksum Sum 0x000000
        Number of DCbitless LSA 0
        Number of indication LSA 0
        Number of DoNotAge LSA 0
        Flood list length 0
    Area 2
        Number of interfaces in this area is 1
        Area has no authentication
        SPF algorithm last executed 00:05:18.168 ago
        SPF algorithm executed 4 times
        Area ranges are
        Number of LSA 19. Checksum Sum 0x0AA2EF
        Number of opaque link LSA 0. Checksum Sum 0x000000
        Number of DCbitless LSA 0
        Number of indication LSA 0
        Number of DoNotAge LSA 0
        Flood list length 0

R3#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
Layer2Switch-1   Fas 0/0            147        R S I      IOSv      Gig 0/2
R7               Fas 1/0            163        R S I      3640      Fas 0/0
R8               Fas 2/0            165        R S I      3640      Fas 0/0
R3#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            unassigned      YES NVRAM  up                    up      
FastEthernet0/0.13         10.20.13.3      YES NVRAM  up                    up      
FastEthernet0/0.23         10.20.23.3      YES NVRAM  up                    up      
FastEthernet1/0            10.30.37.3      YES NVRAM  up                    up      
FastEthernet2/0            10.40.38.3      YES NVRAM  up                    up      
R3#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
C       10.40.38.0 is directly connected, FastEthernet2/0
C       10.20.23.0 is directly connected, FastEthernet0/0.23
O       10.30.26.0 [110/3] via 10.30.37.7, 00:07:35, FastEthernet1/0
O E2    10.10.15.0 [110/100] via 10.20.13.1, 00:04:51, FastEthernet0/0.13
O       10.20.12.0 [110/2] via 10.20.23.2, 00:05:06, FastEthernet0/0.23
                   [110/2] via 10.20.13.1, 00:05:06, FastEthernet0/0.13
C       10.20.13.0 is directly connected, FastEthernet0/0.13
O E2    10.10.45.0 [110/100] via 10.20.13.1, 00:04:53, FastEthernet0/0.13
C       10.30.37.0 is directly connected, FastEthernet1/0
O       10.30.67.0 [110/2] via 10.30.37.7, 00:07:37, FastEthernet1/0
O E2    10.10.141.0 [110/100] via 10.20.13.1, 00:04:53, FastEthernet0/0.13
O E2    10.10.152.0 [110/100] via 10.20.13.1, 00:04:53, FastEthernet0/0.13
O       10.40.185.0 [110/2] via 10.40.38.8, 00:07:37, FastEthernet2/0
O       10.30.163.0 [110/3] via 10.30.37.7, 00:07:37, FastEthernet1/0
O       10.30.174.0 [110/2] via 10.30.37.7, 00:07:37, FastEthernet1/0
R3#show ip ospf
 Routing Process "ospf 1" with ID 3.3.3.3
 Start time: 00:00:05.256, Time elapsed: 00:08:23.996
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 It is an area border router
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 4. Checksum Sum 0x018DEF
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 3. 2 normal 1 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area BACKBONE(0)
	Number of interfaces in this area is 2
	Area has no authentication
	SPF algorithm last executed 00:05:10.064 ago
	SPF algorithm executed 3 times
	Area ranges are
	Number of LSA 18. Checksum Sum 0x0A0671
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0
    Area 1
	Number of interfaces in this area is 1
	It is a stub area, no summary LSA in this area
	  generates stub default route with cost 1
	Area has no authentication
	SPF algorithm last executed 00:07:40.764 ago
	SPF algorithm executed 3 times
	Area ranges are
	Number of LSA 4. Checksum Sum 0x015303
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0
    Area 2
	Number of interfaces in this area is 1
	Area has no authentication
	SPF algorithm last executed 00:07:40.768 ago
	SPF algorithm executed 3 times
	Area ranges are
	Number of LSA 19. Checksum Sum 0x0AA2EF
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0

R6#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R2               Fas 0/0            133        R S I      3640      Fas 1/0
R7               Fas 2/0            135        R S I      3640      Fas 2/0
R6#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.30.26.6      YES NVRAM  up                    up      
FastEthernet1/0            10.30.163.6     YES NVRAM  up                    up      
FastEthernet2/0            10.30.67.6      YES NVRAM  up                    up      
R6#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
O IA    10.40.38.0 [110/3] via 10.30.67.7, 00:06:34, FastEthernet2/0
                   [110/3] via 10.30.26.2, 00:06:34, FastEthernet0/0
O IA    10.20.23.0 [110/2] via 10.30.26.2, 00:08:53, FastEthernet0/0
C       10.30.26.0 is directly connected, FastEthernet0/0
O E2    10.10.15.0 [110/100] via 10.30.26.2, 00:06:19, FastEthernet0/0
O IA    10.20.12.0 [110/2] via 10.30.26.2, 00:06:34, FastEthernet0/0
O IA    10.20.13.0 [110/3] via 10.30.67.7, 00:06:34, FastEthernet2/0
                   [110/3] via 10.30.26.2, 00:06:34, FastEthernet0/0
O E2    10.10.45.0 [110/100] via 10.30.26.2, 00:06:19, FastEthernet0/0
O       10.30.37.0 [110/2] via 10.30.67.7, 00:08:53, FastEthernet2/0
C       10.30.67.0 is directly connected, FastEthernet2/0
O E2    10.10.141.0 [110/100] via 10.30.26.2, 00:06:21, FastEthernet0/0
O E2    10.10.152.0 [110/100] via 10.30.26.2, 00:06:21, FastEthernet0/0
O IA    10.40.185.0 [110/4] via 10.30.67.7, 00:06:36, FastEthernet2/0
                    [110/4] via 10.30.26.2, 00:06:36, FastEthernet0/0
C       10.30.163.0 is directly connected, FastEthernet1/0
O       10.30.174.0 [110/2] via 10.30.67.7, 00:08:55, FastEthernet2/0
R6#show ip ospf
 Routing Process "ospf 1" with ID 6.6.6.6
 Start time: 00:00:05.388, Time elapsed: 00:09:51.500
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 4. Checksum Sum 0x018DEF
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 1. 1 normal 0 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area 2
	Number of interfaces in this area is 3
	Area has no authentication
	SPF algorithm last executed 00:08:57.436 ago
	SPF algorithm executed 3 times
	Area ranges are
	Number of LSA 19. Checksum Sum 0x0AA2EF
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0


R7#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R3               Fas 0/0            123        R S I      3640      Fas 1/0
R6               Fas 2/0            123        R S I      3640      Fas 2/0
R7#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.30.37.7      YES NVRAM  up                    up      
FastEthernet1/0            10.30.174.7     YES NVRAM  up                    up      
FastEthernet2/0            10.30.67.7      YES NVRAM  up                    up      
R7#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
O IA    10.40.38.0 [110/2] via 10.30.37.3, 00:07:45, FastEthernet0/0
O IA    10.20.23.0 [110/2] via 10.30.37.3, 00:10:14, FastEthernet0/0
O       10.30.26.0 [110/2] via 10.30.67.6, 00:10:14, FastEthernet2/0
O E2    10.10.15.0 [110/100] via 10.30.37.3, 00:07:30, FastEthernet0/0
O IA    10.20.12.0 [110/3] via 10.30.67.6, 00:07:45, FastEthernet2/0
                   [110/3] via 10.30.37.3, 00:07:45, FastEthernet0/0
O IA    10.20.13.0 [110/2] via 10.30.37.3, 00:07:45, FastEthernet0/0
O E2    10.10.45.0 [110/100] via 10.30.37.3, 00:07:30, FastEthernet0/0
C       10.30.37.0 is directly connected, FastEthernet0/0
C       10.30.67.0 is directly connected, FastEthernet2/0
O E2    10.10.141.0 [110/100] via 10.30.37.3, 00:07:32, FastEthernet0/0
O E2    10.10.152.0 [110/100] via 10.30.37.3, 00:07:32, FastEthernet0/0
O IA    10.40.185.0 [110/3] via 10.30.37.3, 00:07:47, FastEthernet0/0
O       10.30.163.0 [110/2] via 10.30.67.6, 00:10:16, FastEthernet2/0
C       10.30.174.0 is directly connected, FastEthernet1/0
R7#show ip ospf
 Routing Process "ospf 1" with ID 7.7.7.7
 Start time: 00:00:05.732, Time elapsed: 00:11:01.636
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 4. Checksum Sum 0x018DEF
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 1. 1 normal 0 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area 2
	Number of interfaces in this area is 3
	Area has no authentication
	SPF algorithm last executed 00:10:17.904 ago
	SPF algorithm executed 2 times
	Area ranges are
	Number of LSA 19. Checksum Sum 0x0AA2EF
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0


R8#terminal length 0
R8#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R3               Fas 0/0            176        R S I      3640      Fas 2/0
R8#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.40.38.8      YES NVRAM  up                    up      
FastEthernet1/0            10.40.185.8     YES NVRAM  up                    up      
R8#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is 10.40.38.3 to network 0.0.0.0

     10.0.0.0/24 is subnetted, 2 subnets
C       10.40.38.0 is directly connected, FastEthernet0/0
C       10.40.185.0 is directly connected, FastEthernet1/0
O*IA 0.0.0.0/0 [110/2] via 10.40.38.3, 00:11:19, FastEthernet0/0
R8#show ip ospf
 Routing Process "ospf 1" with ID 8.8.8.8
 Start time: 00:00:07.268, Time elapsed: 00:12:05.336
 Supports only single TOS(TOS0) routes
 Supports opaque LSA
 Supports Link-local Signaling (LLS)
 Supports area transit capability
 Router is not originating router-LSAs with maximum metric
 Initial SPF schedule delay 5000 msecs
 Minimum hold time between two consecutive SPFs 10000 msecs
 Maximum wait time between two consecutive SPFs 10000 msecs
 Incremental-SPF disabled
 Minimum LSA interval 5 secs
 Minimum LSA arrival 1000 msecs
 LSA group pacing timer 240 secs
 Interface flood pacing timer 33 msecs
 Retransmission pacing timer 66 msecs
 Number of external LSA 0. Checksum Sum 0x000000
 Number of opaque AS LSA 0. Checksum Sum 0x000000
 Number of DCbitless external and opaque AS LSA 0
 Number of DoNotAge external and opaque AS LSA 0
 Number of areas in this router is 1. 0 normal 1 stub 0 nssa
 Number of areas transit capable is 0
 External flood list length 0
    Area 1
	Number of interfaces in this area is 2
	It is a stub area
	Area has no authentication
	SPF algorithm last executed 00:11:21.548 ago
	SPF algorithm executed 3 times
	Area ranges are
	Number of LSA 4. Checksum Sum 0x015303
	Number of opaque link LSA 0. Checksum Sum 0x000000
	Number of DCbitless LSA 0
	Number of indication LSA 0
	Number of DoNotAge LSA 0
	Flood list length 0


R4#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R5               Fas 1/0            162        R S I      3640      Fas 1/0
R4#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.10.141.4     YES NVRAM  up                    up      
FastEthernet1/0            10.10.45.4      YES NVRAM  up                    up      
FastEthernet2/0            unassigned      YES NVRAM  administratively down down    
R4#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
R       10.40.38.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.20.23.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.30.26.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.10.15.0 [120/1] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.20.12.0 [120/2] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.20.13.0 [120/2] via 10.10.45.5, 00:00:18, FastEthernet1/0
C       10.10.45.0 is directly connected, FastEthernet1/0
R       10.30.37.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.30.67.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
C       10.10.141.0 is directly connected, FastEthernet0/0
R       10.10.152.0 [120/1] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.40.185.0 [120/4] via 10.10.45.5, 00:00:18, FastEthernet1/0
R       10.30.163.0 [120/4] via 10.10.45.5, 00:00:20, FastEthernet1/0
R       10.30.174.0 [120/4] via 10.10.45.5, 00:00:20, FastEthernet1/0

R5#show cdp neighbors
Capability Codes: R - Router, T - Trans Bridge, B - Source Route Bridge
                  S - Switch, H - Host, I - IGMP, r - Repeater

Device ID        Local Intrfce     Holdtme    Capability  Platform  Port ID
R1               Fas 2/0            172        R S I      3640      Fas 0/0
R4               Fas 1/0            163        R S I      3640      Fas 1/0
R5#show ip interface brief
Interface                  IP-Address      OK? Method Status                Protocol
FastEthernet0/0            10.10.152.5     YES NVRAM  up                    up      
FastEthernet1/0            10.10.45.5      YES NVRAM  up                    up      
FastEthernet2/0            10.10.15.5      YES NVRAM  up                    up      
R5#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
R       10.40.38.0 [120/3] via 10.10.15.1, 00:00:00, FastEthernet2/0
R       10.20.23.0 [120/3] via 10.10.15.1, 00:00:00, FastEthernet2/0
R       10.30.26.0 [120/3] via 10.10.15.1, 00:00:00, FastEthernet2/0
C       10.10.15.0 is directly connected, FastEthernet2/0
R       10.20.12.0 [120/1] via 10.10.15.1, 00:00:00, FastEthernet2/0
R       10.20.13.0 [120/1] via 10.10.15.1, 00:00:00, FastEthernet2/0
C       10.10.45.0 is directly connected, FastEthernet1/0
R       10.30.37.0 [120/3] via 10.10.15.1, 00:00:00, FastEthernet2/0
R       10.30.67.0 [120/3] via 10.10.15.1, 00:00:00, FastEthernet2/0
R       10.10.141.0 [120/1] via 10.10.45.4, 00:00:06, FastEthernet1/0
C       10.10.152.0 is directly connected, FastEthernet0/0
R       10.40.185.0 [120/3] via 10.10.15.1, 00:00:02, FastEthernet2/0
R       10.30.163.0 [120/3] via 10.10.15.1, 00:00:02, FastEthernet2/0
R       10.30.174.0 [120/3] via 10.10.15.1, 00:00:02, FastEthernet2/0



R1#terminal length 0
R1#show ip protocols
Routing Protocol is "ospf 1"
  Outgoing update filter list for all interfaces is not set
  Incoming update filter list for all interfaces is not set
  Router ID 1.1.1.1
  It is an autonomous system boundary router
  Redistributing External Routes from,
    rip with metric mapped to 100, includes subnets in redistribution
  Number of areas in this router is 1. 1 normal 0 stub 0 nssa
  Maximum path: 4
  Routing for Networks:
  Routing on Interfaces Configured Explicitly (Area 0):
    FastEthernet1/0.13
    FastEthernet1/0.12
 Reference bandwidth unit is 100 mbps
  Routing Information Sources:
    Gateway         Distance      Last Update
    2.2.2.2              110      00:30:29
    3.3.3.3              110      00:30:29
  Distance: (default is 110)

Routing Protocol is "rip"
  Outgoing update filter list for all interfaces is not set
  Incoming update filter list for all interfaces is not set
  Sending updates every 30 seconds, next due in 5 seconds
  Invalid after 180 seconds, hold down 180, flushed after 240
  Redistributing: ospf 1, rip
  Default version control: send version 2, receive version 2
    Interface             Send  Recv  Triggered RIP  Key-chain
    FastEthernet0/0       2     2                                    
  Automatic network summarization is not in effect
  Maximum path: 4
  Routing for Networks:
    10.0.0.0
  Passive Interface(s):
    FastEthernet1/0
    FastEthernet1/0.12
    FastEthernet1/0.13
  Routing Information Sources:
    Gateway         Distance      Last Update
    10.10.15.5           120      00:00:00
  Distance: (default is 120)


R5#show ip protocols
Routing Protocol is "rip"
  Outgoing update filter list for all interfaces is not set
  Incoming update filter list for all interfaces is not set
  Sending updates every 30 seconds, next due in 21 seconds
  Invalid after 180 seconds, hold down 180, flushed after 240
  Redistributing: rip
  Default version control: send version 2, receive version 2
    Interface             Send  Recv  Triggered RIP  Key-chain
    FastEthernet1/0       2     2                                    
    FastEthernet2/0       2     2                                    
  Automatic network summarization is not in effect
  Maximum path: 4
  Routing for Networks:
    10.0.0.0
  Passive Interface(s):
    FastEthernet0/0
  Routing Information Sources:
    Gateway         Distance      Last Update
    10.10.15.1           120      00:00:10
    10.10.45.4           120      00:00:59
  Distance: (default is 120)


R4#show ip protocols
Routing Protocol is "rip"
  Outgoing update filter list for all interfaces is not set
  Incoming update filter list for all interfaces is not set
  Sending updates every 30 seconds, next due in 17 seconds
  Invalid after 180 seconds, hold down 180, flushed after 240
  Redistributing: rip
  Default version control: send version 2, receive version 2
    Interface             Send  Recv  Triggered RIP  Key-chain
    FastEthernet1/0       2     2                                    
  Automatic network summarization is not in effect
  Maximum path: 4
  Routing for Networks:
    10.0.0.0
  Passive Interface(s):
    FastEthernet0/0
  Routing Information Sources:
    Gateway         Distance      Last Update
    10.10.45.5           120      00:00:35
  Distance: (default is 120)

R2#terminal length 0
R2#show ip route
Codes: C - connected, S - static, R - RIP, M - mobile, B - BGP
       D - EIGRP, EX - EIGRP external, O - OSPF, IA - OSPF inter area 
       N1 - OSPF NSSA external type 1, N2 - OSPF NSSA external type 2
       E1 - OSPF external type 1, E2 - OSPF external type 2
       i - IS-IS, su - IS-IS summary, L1 - IS-IS level-1, L2 - IS-IS level-2
       ia - IS-IS inter area, * - candidate default, U - per-user static route
       o - ODR, P - periodic downloaded static route

Gateway of last resort is not set

     10.0.0.0/24 is subnetted, 14 subnets
O IA    10.40.38.0 [110/2] via 10.20.23.3, 00:04:25, FastEthernet0/0.23
C       10.20.23.0 is directly connected, FastEthernet0/0.23
C       10.30.26.0 is directly connected, FastEthernet1/0
O E2    10.10.15.0 [110/100] via 10.20.12.1, 00:04:25, FastEthernet0/0.12
C       10.20.12.0 is directly connected, FastEthernet0/0.12
O       10.20.13.0 [110/2] via 10.20.23.3, 00:04:25, FastEthernet0/0.23
                   [110/2] via 10.20.12.1, 00:04:25, FastEthernet0/0.12
O E2    10.10.45.0 [110/100] via 10.20.12.1, 00:04:26, FastEthernet0/0.12
O       10.30.37.0 [110/3] via 10.30.26.6, 00:06:42, FastEthernet1/0
O       10.30.67.0 [110/2] via 10.30.26.6, 00:06:42, FastEthernet1/0
O E2    10.10.141.0 [110/100] via 10.20.12.1, 00:04:26, FastEthernet0/0.12
O E2    10.10.152.0 [110/100] via 10.20.12.1, 00:04:26, FastEthernet0/0.12
O IA    10.40.185.0 [110/3] via 10.20.23.3, 00:04:26, FastEthernet0/0.23
O       10.30.163.0 [110/2] via 10.30.26.6, 00:06:42, FastEthernet1/0
O       10.30.174.0 [110/3] via 10.30.26.6, 00:06:42, FastEthernet1/0

PC1> ping 10.10.152.10

84 bytes from 10.10.152.10 icmp_seq=1 ttl=62 time=120.910 ms
84 bytes from 10.10.152.10 icmp_seq=2 ttl=62 time=120.213 ms
84 bytes from 10.10.152.10 icmp_seq=3 ttl=62 time=93.203 ms
84 bytes from 10.10.152.10 icmp_seq=4 ttl=62 time=75.075 ms
84 bytes from 10.10.152.10 icmp_seq=5 ttl=62 time=92.831 ms

PC1> ping 10.30.174.10

84 bytes from 10.30.174.10 icmp_seq=1 ttl=59 time=237.868 ms
84 bytes from 10.30.174.10 icmp_seq=2 ttl=59 time=211.853 ms
84 bytes from 10.30.174.10 icmp_seq=3 ttl=59 time=185.232 ms
84 bytes from 10.30.174.10 icmp_seq=4 ttl=59 time=143.979 ms
84 bytes from 10.30.174.10 icmp_seq=5 ttl=59 time=234.990 ms

PC1> ping 10.40.185.10

84 bytes from 10.40.185.10 icmp_seq=1 ttl=59 time=273.197 ms
84 bytes from 10.40.185.10 icmp_seq=2 ttl=59 time=170.200 ms
84 bytes from 10.40.185.10 icmp_seq=3 ttl=59 time=161.144 ms
84 bytes from 10.40.185.10 icmp_seq=4 ttl=59 time=242.394 ms
84 bytes from 10.40.185.10 icmp_seq=5 ttl=59 time=233.744 ms

PC1> ping 10.30.163.10

84 bytes from 10.30.163.10 icmp_seq=1 ttl=59 time=218.939 ms
84 bytes from 10.30.163.10 icmp_seq=2 ttl=59 time=184.567 ms
84 bytes from 10.30.163.10 icmp_seq=3 ttl=59 time=215.399 ms
84 bytes from 10.30.163.10 icmp_seq=4 ttl=59 time=208.417 ms
84 bytes from 10.30.163.10 icmp_seq=5 ttl=59 time=205.754 ms



PC2> ping 10.10.141.10

84 bytes from 10.10.141.10 icmp_seq=1 ttl=62 time=90.398 ms
84 bytes from 10.10.141.10 icmp_seq=2 ttl=62 time=83.274 ms
84 bytes from 10.10.141.10 icmp_seq=3 ttl=62 time=73.012 ms
84 bytes from 10.10.141.10 icmp_seq=4 ttl=62 time=106.526 ms
84 bytes from 10.10.141.10 icmp_seq=5 ttl=62 time=75.242 ms

PC2> ping 10.30.163.10

84 bytes from 10.30.163.10 icmp_seq=1 ttl=60 time=191.347 ms
84 bytes from 10.30.163.10 icmp_seq=2 ttl=60 time=128.891 ms
84 bytes from 10.30.163.10 icmp_seq=3 ttl=60 time=115.029 ms
84 bytes from 10.30.163.10 icmp_seq=4 ttl=60 time=153.843 ms
84 bytes from 10.30.163.10 icmp_seq=5 ttl=60 time=203.541 ms

PC2> ping 10.30.174.10

84 bytes from 10.30.174.10 icmp_seq=1 ttl=60 time=187.393 ms
84 bytes from 10.30.174.10 icmp_seq=2 ttl=60 time=213.995 ms
84 bytes from 10.30.174.10 icmp_seq=3 ttl=60 time=142.909 ms
84 bytes from 10.30.174.10 icmp_seq=4 ttl=60 time=135.411 ms
84 bytes from 10.30.174.10 icmp_seq=5 ttl=60 time=157.712 ms

PC2> ping 10.40.185.10

84 bytes from 10.40.185.10 icmp_seq=1 ttl=60 time=138.896 ms
84 bytes from 10.40.185.10 icmp_seq=2 ttl=60 time=182.832 ms
84 bytes from 10.40.185.10 icmp_seq=3 ttl=60 time=133.001 ms
84 bytes from 10.40.185.10 icmp_seq=4 ttl=60 time=139.966 ms
84 bytes from 10.40.185.10 icmp_seq=5 ttl=60 time=183.288 ms

PC3> ping 10.10.141.10

84 bytes from 10.10.141.10 icmp_seq=1 ttl=59 time=321.943 ms
84 bytes from 10.10.141.10 icmp_seq=2 ttl=59 time=206.859 ms
84 bytes from 10.10.141.10 icmp_seq=3 ttl=59 time=224.894 ms
84 bytes from 10.10.141.10 icmp_seq=4 ttl=59 time=173.905 ms
84 bytes from 10.10.141.10 icmp_seq=5 ttl=59 time=195.831 ms

PC3> ping 10.10.152.10

84 bytes from 10.10.152.10 icmp_seq=1 ttl=60 time=194.843 ms
84 bytes from 10.10.152.10 icmp_seq=2 ttl=60 time=151.064 ms
84 bytes from 10.10.152.10 icmp_seq=3 ttl=60 time=144.606 ms
84 bytes from 10.10.152.10 icmp_seq=4 ttl=60 time=173.541 ms
84 bytes from 10.10.152.10 icmp_seq=5 ttl=60 time=184.066 ms

PC3> ping 10.30.174.10

84 bytes from 10.30.174.10 icmp_seq=1 ttl=62 time=133.293 ms
84 bytes from 10.30.174.10 icmp_seq=2 ttl=62 time=60.899 ms
84 bytes from 10.30.174.10 icmp_seq=3 ttl=62 time=134.087 ms
84 bytes from 10.30.174.10 icmp_seq=4 ttl=62 time=104.741 ms
84 bytes from 10.30.174.10 icmp_seq=5 ttl=62 time=40.719 ms

PC3> ping 10.40.185.10

84 bytes from 10.40.185.10 icmp_seq=1 ttl=60 time=145.132 ms
84 bytes from 10.40.185.10 icmp_seq=2 ttl=60 time=145.081 ms
84 bytes from 10.40.185.10 icmp_seq=3 ttl=60 time=163.989 ms
84 bytes from 10.40.185.10 icmp_seq=4 ttl=60 time=233.739 ms
84 bytes from 10.40.185.10 icmp_seq=5 ttl=60 time=174.186 ms


PC4> ping 10.10.141.10

84 bytes from 10.10.141.10 icmp_seq=1 ttl=59 time=232.097 ms
84 bytes from 10.10.141.10 icmp_seq=2 ttl=59 time=198.032 ms
84 bytes from 10.10.141.10 icmp_seq=3 ttl=59 time=225.986 ms
84 bytes from 10.10.141.10 icmp_seq=4 ttl=59 time=199.979 ms
84 bytes from 10.10.141.10 icmp_seq=5 ttl=59 time=233.801 ms

PC4> ping 10.10.152.10

84 bytes from 10.10.152.10 icmp_seq=1 ttl=60 time=168.996 ms
84 bytes from 10.10.152.10 icmp_seq=2 ttl=60 time=227.306 ms
84 bytes from 10.10.152.10 icmp_seq=3 ttl=60 time=173.354 ms
84 bytes from 10.10.152.10 icmp_seq=4 ttl=60 time=143.534 ms
84 bytes from 10.10.152.10 icmp_seq=5 ttl=60 time=175.988 ms

PC4> ping 10.30.163.10

84 bytes from 10.30.163.10 icmp_seq=1 ttl=62 time=107.579 ms
84 bytes from 10.30.163.10 icmp_seq=2 ttl=62 time=114.933 ms
84 bytes from 10.30.163.10 icmp_seq=3 ttl=62 time=94.079 ms
84 bytes from 10.30.163.10 icmp_seq=4 ttl=62 time=110.916 ms
84 bytes from 10.30.163.10 icmp_seq=5 ttl=62 time=82.992 ms

PC4> ping 10.40.185.10

84 bytes from 10.40.185.10 icmp_seq=1 ttl=61 time=88.030 ms
84 bytes from 10.40.185.10 icmp_seq=2 ttl=61 time=114.636 ms
84 bytes from 10.40.185.10 icmp_seq=3 ttl=61 time=116.125 ms
84 bytes from 10.40.185.10 icmp_seq=4 ttl=61 time=125.926 ms
84 bytes from 10.40.185.10 icmp_seq=5 ttl=61 time=122.450 ms

PC5> ping 10.10.141.10

84 bytes from 10.10.141.10 icmp_seq=1 ttl=59 time=207.416 ms
84 bytes from 10.10.141.10 icmp_seq=2 ttl=59 time=282.385 ms
84 bytes from 10.10.141.10 icmp_seq=3 ttl=59 time=202.540 ms
84 bytes from 10.10.141.10 icmp_seq=4 ttl=59 time=213.508 ms
84 bytes from 10.10.141.10 icmp_seq=5 ttl=59 time=213.843 ms

PC5> ping 10.10.152.10

84 bytes from 10.10.152.10 icmp_seq=1 ttl=60 time=204.700 ms
84 bytes from 10.10.152.10 icmp_seq=2 ttl=60 time=175.906 ms
84 bytes from 10.10.152.10 icmp_seq=3 ttl=60 time=193.591 ms
84 bytes from 10.10.152.10 icmp_seq=4 ttl=60 time=192.000 ms
84 bytes from 10.10.152.10 icmp_seq=5 ttl=60 time=165.776 ms

PC5> ping 10.30.163.10

84 bytes from 10.30.163.10 icmp_seq=1 ttl=60 time=135.304 ms

84 bytes from 10.30.163.10 icmp_seq=2 ttl=60 time=186.499 ms
84 bytes from 10.30.163.10 icmp_seq=3 ttl=60 time=170.848 ms
84 bytes from 10.30.163.10 icmp_seq=4 ttl=60 time=172.086 ms
84 bytes from 10.30.163.10 icmp_seq=5 ttl=60 time=191.328 ms

PC5> 
PC5> ping 10.30.174.10

84 bytes from 10.30.174.10 icmp_seq=1 ttl=61 time=120.429 ms
84 bytes from 10.30.174.10 icmp_seq=2 ttl=61 time=102.841 ms
84 bytes from 10.30.174.10 icmp_seq=3 ttl=61 time=105.985 ms
84 bytes from 10.30.174.10 icmp_seq=4 ttl=61 time=112.352 ms
84 bytes from 10.30.174.10 icmp_seq=5 ttl=61 time=136.020 ms


