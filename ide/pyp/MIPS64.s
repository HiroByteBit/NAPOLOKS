.data
a: .word 0
x: .word 0
s: .word 0
Name: .space 8
str0: .asciiz "John"
newline: .asciiz "\n"
format_int: .asciiz "%d"
format_str: .asciiz "%s"

.code
daddiu r4, r0, 1              ; 01100100_00000100_00000000_00000001 0x64040001 ; load immediate
sd r4, a(r0)                  ; 11111100_00000100_00000000_00000000 0xFC040000 ; store initialized int
daddiu r4, r0, 1              ; 01100100_00000100_00000000_00000001 0x64040001 ; load immediate
sd r4, x(r0)                  ; 11111100_00000100_00000000_00001000 0xFC040008 ; store initialized int
ld r4, a(r0)                  ; 11011100_00000100_00000000_00000000 0xDC040000 ; load variable
daddu r5, r4, r0              ; 00000000_10000000_00101000_00101101 0x0080282D ; save left result
ld r4, x(r0)                  ; 11011100_00000100_00000000_00001000 0xDC040008 ; load variable
daddu r4, r5, r4              ; 00000000_10100100_00100000_00101101 0x00A4202D ; addition
sd r4, s(r0)                  ; 11111100_00000100_00000000_00010000 0xFC040010 ; store initialized int
daddiu r4, r0, str0           ; 01100100_00000100_00000000_00100000 0x64040020 ; load string address
sd r4, Name(r0)               ; 11111100_00000100_00000000_00011000 0xFC040018 ; store string pointer
daddiu r4, r0, format_str     ; 01100100_00000100_00000000_00101010 0x6404002A ; format string for printf
ld r5, Name(r0)               ; 11011100_00000101_00000000_00011000 0xDC050018 ; load string variable address
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf string variable
daddiu r4, r0, newline        ; 01100100_00000100_00000000_00100101 0x64040025 ; newline string
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf newline
ld r4, a(r0)                  ; 11011100_00000100_00000000_00000000 0xDC040000 ; load variable
daddu r5, r4, r0              ; 00000000_10000000_00101000_00101101 0x0080282D ; save left result
ld r4, x(r0)                  ; 11011100_00000100_00000000_00001000 0xDC040008 ; load variable
daddu r4, r5, r4              ; 00000000_10100100_00100000_00101101 0x00A4202D ; addition
daddu r6, r4, r0              ; 00000000_10000000_00110000_00101101 0x0080302D ; save expression result
daddiu r4, r0, format_int     ; 01100100_00000100_00000000_00100111 0x64040027 ; format string for printf
daddu r5, r6, r0              ; 00000000_11000000_00101000_00101101 0x00C0282D ; move expression result to argument
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf expression
daddiu r4, r0, newline        ; 01100100_00000100_00000000_00100101 0x64040025 ; newline string
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf newline
daddiu r4, r0, format_int     ; 01100100_00000100_00000000_00100111 0x64040027 ; format string for printf
ld r5, s(r0)                  ; 11011100_00000101_00000000_00010000 0xDC050010 ; load int variable
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf int variable
daddiu r4, r0, newline        ; 01100100_00000100_00000000_00100101 0x64040025 ; newline string
syscall 5                     ; 00000000_00000000_00000001_01001100 0x0000014C ; printf newline
