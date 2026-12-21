# Overview
This repository contains sample C code that shows client-server networking as part of Module 5 of INET 3101 class. 

## File description 
Server.c shows how server binds to socket and waits for connection from client. The server exits after processing client request. 
Client.c shows how client connects to server and processes data sent by the server. 
Server2.c is updated version of server.c. The server stays up and waits for next request from client. 

## Compilation steps 

Run following commands to compile the code 
```
gcc client.c -o client
gcc server.c -o server
gcc server2.c -o server2
```
## Execution steps

Run  `./server ` or `./server2` in a terminal 

Run `./client` to run client program in second terminal 


