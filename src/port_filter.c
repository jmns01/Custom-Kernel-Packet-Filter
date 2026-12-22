#include "include/port_filter.h"

// Module parameters
int block_ports[MAX_PORTS];
int num_block_ports;
module_param_array(block_ports, int, &num_block_ports, 0000);
MODULE_PARM_DESC(block_ports, "Array of port numbers to block");

// Counters
unsigned long dropped_counter = 0;
unsigned long accepted_counter = 0;
unsigned long total_counter = 0;
u64 total_ns = 0;
u64 total_cycles = 0;

struct nf_hook_ops nfho;

// Hash table for faster lookup
struct blocked_port{
    __be16 port;
    struct rhash_head node;
};

static struct rhashtable blocked_port_table;
static const struct rhashtable_params ht_params = {
    .key_len = sizeof(__be16),
    .key_offset = offsetof(struct blocked_port, port),
    .head_offset = offsetof(struct blocked_port, node),
    .automatic_shrinking = true,
};


// Netfilter hook
//
unsigned int block_port_hook(void *priv, struct sk_buff *skb, const struct nf_hook_state *state){
    struct iphdr *ip_header;
    struct tcphdr *tcp_header;
    struct udphdr *udp_header;
    ktime_t start, end;
    u64 cycle_start, cycle_end;
    struct blocked_port *entry;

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

    // Check for TCP or UDP protocol
    if (ip_header->protocol == IPPROTO_TCP) {
        tcp_header = tcp_hdr(skb);
        entry = rhashtable_lookup(&blocked_port_table, &tcp_header->dest, ht_params);
        if(entry){
            dropped_counter++;
            total_counter++;
            end = ktime_get_ns();
            cycle_end = get_cycles();
            total_ns += (end - start);
            total_cycles += (cycle_end - cycle_start);
            printk(KERN_INFO "[port_filter] Dropped TCP packet for port %d\n", ntohs(tcp_header->dest));
            return NF_DROP;
        }
    } else if (ip_header->protocol == IPPROTO_UDP) {
        udp_header = udp_hdr(skb);
        entry = rhashtable_lookup(&blocked_port_table, &udp_header->dest, ht_params);
        if(entry){
            dropped_counter++;
            total_counter++;
            end = ktime_get_ns();
            cycle_end = get_cycles();
            total_ns += (end - start);
            total_cycles += (cycle_end - cycle_start);
            printk(KERN_INFO "[port_filter] Dropped UDP packet for port %d\n", ntohs(udp_header->dest));
            return NF_DROP;
        }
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
    seq_printf(m, "Packets total:    %lu\n", total_counter);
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

//
// Init & exit
//
static int __init block_port_init(void)
{
    int i, ret;

    ret = rhashtable_init(&blocked_port_table, &ht_params);
    if(ret){
        printk(KERN_ERR "[port_filter] Failed to initialize hash table\n");
        return ret;
    }

    // Convert integer ports to network byte order
    for (i = 0; i < num_block_ports; ++i) {
        struct blocked_port *entry;
        entry = kmalloc(sizeof(*entry), GFP_KERNEL);
        if (!entry) {
            printk(KERN_ERR "[port_filter] Memory allocation failed for port: %d\n", block_ports[i]);
            return -ENOMEM;
        }
        entry->port = htons(block_ports[i]);
        rhashtable_insert_fast(&blocked_port_table, &entry->node, ht_params);
        printk(KERN_INFO "[port_filter] Inserted port %d into hash table\n", block_ports[i]);
    }

    nfho.hook = block_port_hook;
    nfho.hooknum = NF_INET_PRE_ROUTING;
    nfho.pf = PF_INET;
    nfho.priority = NF_IP_PRI_FIRST;
    nf_register_net_hook(&init_net, &nfho);

    if (!proc_create("port_filter_stats", 0444, NULL, &stats_fops)) {
        printk(KERN_ERR "[port_filter] Failed to create /proc entry\n");
        return -ENOMEM;
    }

    printk(KERN_INFO "[port_filter] Port filter module loaded\n");
    return 0;
}

static void free_blocked_port(void *ptr, void *arg)
{
    struct blocked_port *entry = ptr;
    printk(KERN_INFO "[port_filter] Freeing entry for port %d\n", ntohs(entry->port));
    kfree(entry);
}

void __exit block_port_exit(void) {
    nf_unregister_net_hook(&init_net, &nfho);
    remove_proc_entry("port_filter_stats", NULL);

    printk(KERN_INFO "[port_filter] Destroying hash table\n");
    rhashtable_free_and_destroy(&blocked_port_table, free_blocked_port, NULL);

    printk(KERN_INFO "[port_filter] Total packets dropped: %lu\n", dropped_counter);
    printk(KERN_INFO "[port_filter] Block port module unloaded\n");
}

module_init(block_port_init);
module_exit(block_port_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Juan Manuel De Santa Olalla, João Manuel Novais da Silva");
MODULE_DESCRIPTION("Packet filter kernel module to block packets to a set of ports");
