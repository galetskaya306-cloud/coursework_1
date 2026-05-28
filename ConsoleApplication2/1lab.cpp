.model tiny
.code
ORG 100h
start:
MOV AH, 9
MOV DX, OFFSET Msg
INT 21h
RET
Msg DB 'Hello, World!$'
END start
