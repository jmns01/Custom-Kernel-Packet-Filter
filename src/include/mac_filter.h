#ifndef MAC_FILTER_H
#define MAC_FILTER_H

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/inet.h>
#include <linux/ktime.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/if_ether.h>
#include <linux/etherdevice.h>
#include <linux/rhashtable.h>

#define MAX_MACS 10000

// Parameters
extern char *block_macs[MAX_MACS];
extern int num_block_macs;
extern u8 block_mac_addrs[MAX_MACS][ETH_ALEN];

// Counters
extern unsigned long dropped_counter;
extern unsigned long accepted_counter;
extern unsigned long total_counter;
extern u64 total_ns;
extern u64 total_cycles;

// Hook
extern struct nf_hook_ops nfho;

unsigned int block_mac_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state);
static int stats_show(struct seq_file *m, void *v);
static int stats_open(struct inode *inode, struct file *file);

// Module init/exit
static int block_mac_init(void);
static void block_mac_exit(void);
static void free_blocked_mac(void *ptr, void *arg);

#endif /* MAC_FILTER_H */
