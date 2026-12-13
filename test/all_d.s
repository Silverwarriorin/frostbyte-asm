
# Test all low
LDI G0, 0b00000000
LDI G0, 0x00
LDI G0, 0d0
LDI G0, 0o0

# Test all high
LDI G0, 0d255
LDI g0, 0xFF
ldi g0, 0b11111111
LDI G0, 0o377

# Test random
LDI g0, 0d53
LDI g0, 0x51
LDI g0, 0b10101010
ldi g0, 0o24

# test variation
ldi g0, d5

# test out of range, none of these should pass
ldi g0, 0d256
ldi g0, 0h100
ldi g0, 0b100000000
ldi g0, 0o400
