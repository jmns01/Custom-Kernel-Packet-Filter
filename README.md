# Packet-Filter

A packet filter tool that blocks malicious network traffic at the OS level. Implemented using a custom Netfilter module on Linux to drop suspicious packets.

## ❓ About

Custom Packet Filter for OS-Level Traffic Inspection is a research-driven initiative aimed at enhancing network security through low-level traffic analysis and control. The project focuses on the development of a custom packet filtering mechanism at the operating system level using the Linux Netfilter framework. By leveraging technologies such as C, Netfilter hooks, iptables, and nftables, this tool inspects incoming and outgoing packets and drops those deemed malicious or suspicious based on defined criteria.

## 💻 Setup

- Navigate to the `\src` directory
- Execute the setup script: `sudo \lib\setup.sh`
- You may need to manualy install linux headers
- Compile with: `gcc main.c`
- Run with sudo: `sudo ./a.out`

## 👷 Authors

**Packet-Filter** Team members:

- João Manuel Novais da Silva 
- Juan Manuel De Santa Olalla Gómez


## 🔗 Resources

- N. B. Jan Engelhardt, Writing netfilter modules, http://inai.de/documents/Netfilter_Modules.pdf, 2012.
- Z. Wu, M. Xie, and H. Wang, “Design and implementation of a fast dynamic packet filter”, IEEE/ACM Transactions on Networking, vol. 19, no. 5, pp. 1405–1419, 2011, ISSN: 1063-6692, [link](https://doi.org/10.1109/tnet.2011.2111381).
- L. Schiff and S. Schmid, “PRI: Privacy preserving inspection of encrypted network traffic”, 2016 IEEE Security and Privacy Workshops (SPW), pp. 296–303, 2016 [link](https://doi.org/10.1109/spw.2016.34).
- Q. Xu, M. D. Wong, T. Wagle, S. Narayana, and A. Sivaraman, “Synthesizing safe and efficient kernel extensions for packet processing”, Proceedings of the 2021 ACM SIGCOMM 2021 Conference, pp. 50–64, 2021 [link](https://doi.org/10.1145/3452296.3472929).

## License

![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)

This project is licensed under the MIT License – see the [LICENSE](LICENSE) file for details.