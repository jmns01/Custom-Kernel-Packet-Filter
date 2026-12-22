#include "include/ip_filter.h"


// Module parameters
char *block_ips[MAX_IPS];
int num_block_ips;
module_param_array(block_ips, charp, &num_block_ips, 0000);
MODULE_PARM_DESC(block_ips, "Array of IPv4 addresses to block");


// Counters
unsigned long dropped_counter = 0;
unsigned long accepted_counter = 0;
unsigned long total_counter = 0;
unsigned long cycle_counter = 0;
u64 total_ns = 0;
u64 total_cycles=0;

struct nf_hook_ops nfho;

// Hash table for faster lookup
struct blocked_ip{
    __be32 ip;
    struct rhash_head node;
};

static struct rhashtable blocked_ip_table;
static const struct rhashtable_params ht_params = {
    .key_len = sizeof(__be32),
    .key_offset = offsetof(struct blocked_ip, ip),
    .head_offset = offsetof(struct blocked_ip, node),
    .automatic_shrinking = true,
};

//
// Netfilter hook
//
unsigned int block_ip_hook(void *priv,
                           struct sk_buff *skb,
                           const struct nf_hook_state *state){
    struct iphdr *ip_header;
    ktime_t start, end;
    u64 cycle_start, cycle_end;
    struct blocked_ip *entry;    

    if (!skb)
        return NF_ACCEPT;

    ip_header = ip_hdr(skb);

    start = ktime_get_ns();
    cycle_start = get_cycles();

    if (ip_header->version != 4 || !ip_header) {
        accepted_counter++;
        total_counter++;
        end = ktime_get_ns();
        cycle_end = get_cycles();
        total_ns += (end - start);
        total_cycles += (cycle_end - cycle_start);
        return NF_ACCEPT;
    }

    // Hashtable lookup
    entry = rhashtable_lookup(&blocked_ip_table, &ip_header->saddr, ht_params);
    if(entry){
        dropped_counter++;
        total_counter++;
        end = ktime_get_ns();
        cycle_end = get_cycles();
        total_ns += (end - start);
        total_cycles += (cycle_end - cycle_start);
        printk(KERN_INFO "[ip_filter] Dropped packet from %pI4\n", &ip_header->saddr);
        return NF_DROP;
    }

    // No match found, accept the packet
    accepted_counter++;
    total_counter++;
    end = ktime_get_ns();
    cycle_end = get_cycles();
    total_ns += (end - start);
    total_cycles += (cycle_end - cycle_start);
    return NF_ACCEPT;
}

//
// /proc file support
//
static int stats_show(struct seq_file *m, void *v){
    seq_printf(m, "Packets total:   %lu\n", total_counter);
    seq_printf(m, "Packets accepted: %lu\n", accepted_counter);
    seq_printf(m, "Packets dropped:  %lu\n", dropped_counter);
    seq_printf(m, "Total Cpu cycles: %llu\n", total_cycles);

    if (total_counter > 0){
        seq_printf(m, "Avg processing time: %llu ns per packet\n", total_ns / total_counter);
        seq_printf(m, "Avg processing cycles: %llu cycles per packet\n", total_cycles / total_counter);
    } else{
        seq_puts(m, "Avg processing time: N/A\n");
    }
    return 0;
}

static int stats_open(struct inode *inode, struct file *file)
{
    return single_open(file, stats_show, NULL);
}

static const struct proc_ops stats_fops = {
    .proc_open    = stats_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

//
// Init & exit
//
int __init block_ip_init(void){
    int i, ret;

    ret = rhashtable_init(&blocked_ip_table, &ht_params);
    if(ret){
        printk(KERN_ERR "[ip_filter] Failed to initialize hash table\n");
        return ret;
    }

    for (i = 0; i < num_block_ips; ++i) {
        struct blocked_ip *entry;
        entry = kmalloc(sizeof(*entry), GFP_KERNEL);
        if (!entry) {
            printk(KERN_ERR "[ip_filter] Memory allocation failed for IP: %s\n", block_ips[i]);
            return -ENOMEM;
        }
        entry->ip = in_aton(block_ips[i]);
        rhashtable_insert_fast(&blocked_ip_table, &entry->node, ht_params);
        printk(KERN_INFO "[ip_filter] Inserted IP %s into hash table\n", block_ips[i]);
    }

    nfho.hook = block_ip_hook;
    nfho.hooknum = NF_INET_PRE_ROUTING;
    nfho.pf = PF_INET;
    nfho.priority = NF_IP_PRI_FIRST;
    nf_register_net_hook(&init_net, &nfho);

    if (!proc_create("ip_filter_stats", 0444, NULL, &stats_fops)) {
        printk(KERN_ERR "[ip_filter] Failed to create /proc entry\n");
        return -ENOMEM;
    }

    printk(KERN_INFO "[ip_filter] Block IP module loaded\n");
    return 0;
}

static void free_blocked_ip(void *ptr, void *arg)
{
    struct blocked_ip *entry = ptr;
    printk(KERN_INFO "[ip_filter] Freeing entry for IP %pI4\n", &entry->ip);
    kfree(entry);
}

void __exit block_ip_exit(void) {
    nf_unregister_net_hook(&init_net, &nfho);
    remove_proc_entry("ip_filter_stats", NULL);

    printk(KERN_INFO "[ip_filter] Destroying hash table\n");
    rhashtable_free_and_destroy(&blocked_ip_table, free_blocked_ip, NULL);

    printk(KERN_INFO "[ip_filter] Total packets dropped: %lu\n", dropped_counter);
    printk(KERN_INFO "[ip_filter] Block IP module unloaded\n");
}

module_init(block_ip_init);
module_exit(block_ip_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Juan Manuel De Santa Olalla, João Manuel Novais da Silva");
MODULE_DESCRIPTION("Packet filter kernel module to block packets from a set of IPs");
