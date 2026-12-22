#ifndef PORT_FILTER_H
#define PORT_FILTER_H

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/inet.h>
#include <linux/ktime.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/rhashtable.h>

#define MAX_PORTS 1000

// Parameters
extern int block_ports[MAX_PORTS];
extern int num_block_ports;
extern __be16 block_port_addrs[MAX_PORTS];

// Counters
extern unsigned long dropped_counter;
extern unsigned long accepted_counter;
extern unsigned long total_counter;
extern u64 total_ns;
extern u64 total_cycles;

// Hook
extern struct nf_hook_ops nfho;

// Hook function
unsigned int block_port_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state);
static int stats_show(struct seq_file *m, void *v);
static int stats_open(struct inode *inode, struct file *file);

// Module init/exit
static int block_port_init(void);
static void block_port_exit(void);
static void free_blocked_port(void *ptr, void *arg);

#endif /* PORT_FILTER_H */
