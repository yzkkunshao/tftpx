/**********************************************
 * Author: ideawu(www.ideawu.net)
 * Date: 2007-04
 * File: tftpx.h
 *********************************************/

#ifndef TFTPX_H
#define TFTPX_H

// ---- C 标准库 ----
#include <stdio.h>  // 标准输入输出
#include <stdlib.h> // 标准工具函数（malloc、exit 等）
#include <string.h> // 字符串处理

// ---- POSIX 系统调用 / 多线程 ----
#include <dirent.h>   // 目录遍历（opendir、readdir）
#include <pthread.h>  // POSIX 线程
#include <sys/stat.h> // 文件状态（stat、mkdir）
#include <unistd.h>   // UNIX 标准函数（read、write、close 等）


// ---- 网络编程 ----
#include <arpa/inet.h>  // 字节序转换（htons、inet_addr 等）
#include <netinet/in.h> // IP 地址结构（sockaddr_in）
#include <sys/socket.h> // 套接字接口

#define CMD_RRQ (short)1
#define CMD_WRQ (short)2
#define CMD_DATA (short)3
#define CMD_ACK (short)4
#define CMD_ERROR (short)5
#define CMD_LIST (short)6
#define CMD_HEAD (short)7


// Without a '/' at the end.
extern char *conf_document_root;

#define SERVER_PORT 10220
// Max request datagram size
#define MAX_REQUEST_SIZE 1024
// TFTPX_DATA_SIZE
#define DATA_SIZE 512
//
#define LIST_BUF_SIZE (DATA_SIZE * 8)


// Max packet retransmission.
#define PKT_MAX_RXMT 3
// usecond
#define PKT_SND_TIMEOUT 12*1000*1000
#define PKT_RCV_TIMEOUT 3*1000*1000
// usecond
#define PKT_TIME_INTERVAL 5*1000

// 帧格式
struct tftpx_packet{
	ushort cmd;
	union{
		ushort code;
		ushort block;
		// For a RRQ and WRQ TFTP packet
		char filename[2];
	};
	char data[DATA_SIZE];
};

// A RRQ/WRQ request carries: filename\0mode\0blocksize\0
// It starts right after the 2-byte cmd field, so it overlaps the filename[]
// field and runs on through data[]. Access it through this helper instead of
// overflowing filename[2] directly.
#define REQUEST_STR(packet) ((char *)(packet) + sizeof(ushort))
#define REQUEST_STR_SIZE (sizeof(struct tftpx_packet) - sizeof(ushort))

struct tftpx_request{
	int size;
	struct sockaddr_in client;
	struct tftpx_packet packet;
};

#endif

/*
Error Codes

   Value     Meaning

   0         Not defined, see error message (if any).
   1         File not found.
   2         Access violation.
   3         Disk full or allocation exceeded.
   4         Illegal TFTP operation.
   5         Unknown transfer ID.
   6         File already exists.
   7         No such user.
*/
