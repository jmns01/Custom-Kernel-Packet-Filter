#include "include/mac_filter.h"

// Module parameters
char *block_macs[MAX_MACS];
int num_block_macs;
module_param_array(block_macs, charp, &num_block_macs, 0000);
MODULE_PARM_DESC(block_macs, "Array of MAC addresses to block");

// Counters
unsigned long dropped_counter = 0;
unsigned long accepted_counter = 0;
unsigned long total_counter = 0;
u64 total_ns = 0;
u64 total_cycles = 0;

struct nf_hook_ops nfho;

//Hash table for faster lookup
struct blocked_mac
{
    u8 mac[ETH_ALEN];
    struct rhash_head node;
};

static struct rhashtable blocked_mac_table;
static const struct rhashtable_params ht_params = {
    .key_len = sizeof(u8[ETH_ALEN]),
    .key_offset = offsetof(struct blocked_mac, mac),
    .head_offset = offsetof(struct blocked_mac, node),
    .automatic_shrinking = true,
};


//
// Netfilter hook
//
unsigned int block_mac_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state){
    struct ethhdr *eth;
    ktime_t start, end;
    u64 cycle_start, cycle_end;
    struct blocked_mac *entry;
    

    if (!skb)
        return NF_ACCEPT;

    eth = eth_hdr(skb);
    if (!eth)
        return NF_ACCEPT;

    start = ktime_get_ns();
    cycle_start = get_cycles();

    entry = rhashtable_lookup(&blocked_mac_table, eth->h_source, ht_params);
    if(entry){
        dropped_counter++;
        total_counter++;
        end = ktime_get_ns();
        cycle_end = get_cycles();
        total_ns += (end - start);
        total_cycles += (cycle_end - cycle_start);
        printk(KERN_INFO "[mac_filter] Dropped packet from %pM\n", eth->h_source);
        return NF_DROP;
    }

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
static int stats_show(struct seq_file *m, void *v)
{
    seq_printf(m, "Packets total:   %lu\n", total_counter);
    seq_printf(m, "Packets accepted: %lu\n", accepted_counter);
    seq_printf(m, "Packets dropped:  %lu\n", dropped_counter);
    seq_printf(m, "Total Cpu cycles: %llu\n", total_cycles);

    if (total_counter > 0){
        seq_printf(m, "Avg processing time: %llu ns per packet\n", total_ns / total_counter);
        seq_printf(m, "Avg processing cycles: %llu cycles per packet\n", total_cycles / total_counter);
    }else{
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

static int parse_mac_address(const char *mac_str, u8 *mac_bin){
    int values[ETH_ALEN];
    int i;

    if(sscanf(mac_str, "%x:%x:%x:%x:%x:%x", &values[0], &values[1], &values[2], &values[3], &values[4], &values[5]) != ETH_ALEN){
        return -EINVAL;
    }

    for(i=0; i<ETH_ALEN; i++){
        mac_bin[i] = (u8)values[i];
    }
    return 0;
}

//
// Init & exit
//
static int __init block_mac_init(void)
{
    int i, ret;

    ret = rhashtable_init(&blocked_mac_table, &ht_params);
    if(ret){
        printk(KERN_ERR "[mac_filter] Failed to initialize hash table\n");
        return ret;
    }

    // Convert string MACs to binary
    for (i = 0; i < num_block_macs; ++i) {
        struct blocked_mac *entry;
        u8 mac[ETH_ALEN];

        if(parse_mac_address(block_macs[i], mac) != 0){
            printk(KERN_ERR "[mac_filter] Invalid MAC address format: %s\n", block_macs[i]);
            continue;
        }

        entry = kmalloc(sizeof(*entry), GFP_KERNEL);
        if (!entry) {
            printk(KERN_ERR "[mac_filter] Memory allocation failed for MAC: %s\n", block_macs[i]);
            return -ENOMEM;
        }

        memcpy(entry->mac, mac, ETH_ALEN);
        rhashtable_insert_fast(&blocked_mac_table, &entry->node, ht_params);
        printk(KERN_INFO "[mac_filter] Inserted MAC %s into hash table\n", block_macs[i]);
    }

    nfho.hook = block_mac_hook;
    nfho.hooknum = NF_INET_PRE_ROUTING;
    nfho.pf = PF_INET;
    nfho.priority = NF_IP_PRI_FIRST;
    nf_register_net_hook(&init_net, &nfho);

    if (!proc_create("mac_filter_stats", 0444, NULL, &stats_fops)) {
        printk(KERN_ERR "[mac_filter] Failed to create /proc entry\n");
        return -ENOMEM;
    }

    printk(KERN_INFO "[mac_filter] MAC filter module loaded\n");
    return 0;
}

static void free_blocked_mac(void *ptr, void *arg)
{
    struct blocked_mac *entry = ptr;
    printk(KERN_INFO "[mac_filter] Freeing entry for MAC %pM\n", entry->mac);
    kfree(entry);
}

void __exit block_mac_exit(void) {
    nf_unregister_net_hook(&init_net, &nfho);
    remove_proc_entry("mac_filter_stats", NULL);

    printk(KERN_INFO "[mac_filter] Destroying hash table\n");
    rhashtable_free_and_destroy(&blocked_mac_table, free_blocked_mac, NULL);

    printk(KERN_INFO "[mac_filter] Total packets dropped: %lu\n", dropped_counter);
    printk(KERN_INFO "[mac_filter] Block MAC module unloaded\n");
}

module_init(block_mac_init);
module_exit(block_mac_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Juan Manuel De Santa Olalla, João Manuel Novais da Silva");
MODULE_DESCRIPTION("Packet filter kernel module to block packets from a set of MAC addresses");
