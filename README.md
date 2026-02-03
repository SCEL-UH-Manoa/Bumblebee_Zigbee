# Zigbee Communications

## Coordinators: 
- Twilight Sparkle - 0x0013A200,0x425F19E3
- Bee-CHINA - 0x0013A200,0x425F0370
- Roof Xbee - 0x0013A200,0x406CB708

## Routers:
- Plan B - 0x0013A200,0x425F268C
- Bee-G DK 
- Bee-Rawl Stars - 
- BeeBeeC - 13A200 425F08D6
- Bee-Rack Obama
- Bumble Claaaatt

## Changing XBEE gateway network to add coordinator and routers

### On the relay node (G-pro) -set as router
- Changed XBEE to in channel verification enabled (1)
- In code set, set destination address to (0,0)
### On receiver (C-pro)
- Changed to coordinator
- Changed destination address low to ffff
ffff is the broadcast address 
