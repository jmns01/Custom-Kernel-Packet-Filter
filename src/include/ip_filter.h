#ifndef IP_FILTER_H
#define IP_FILTER_H

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/inet.h>
#include <linux/ktime.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/rhashtable.h>


#define MAX_IPS 10000

// Parameters
extern char *block_ips[MAX_IPS];
extern int num_block_ips;
extern __be32 block_ip_addrs[MAX_IPS];

// Counters
extern unsigned long dropped_counter;
extern unsigned long accepted_counter;
extern unsigned long total_counter;
extern u64 total_ns;
extern u64 total_cycles;

// Hook
extern struct nf_hook_ops nfho;

// Hook function
unsigned int block_ip_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state);
static int stats_show(struct seq_file *m, void *v);
static int stats_open(struct inode *inode, struct file *file);

// Module init/exit
int block_ip_init(void);
void block_ip_exit(void);
static void free_blocked_ip(void *ptr, void *arg);

#endif /* IP_FILTER_H */
