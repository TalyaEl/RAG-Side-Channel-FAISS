FAISS Search Monitor - Cache Side-Channel Attack (Flush+Reload)
This project demonstrates a Flush+Reload side-channel attack targeting a RAG (Retrieval-Augmented Generation) system utilizing the FAISS vector database. By monitoring CPU cache hits at specific memory offsets, we can detect when the victim performs a search query without having direct access to the process memory.

System Specifications:
    The experiment was conducted in the following environment:
        - Virtual Machine: Oracle VirtualBox.
        - Operating System: Ubuntu 24.04.3 LTS.
        - Processor (CPU): 11th Gen Intel(R) Core(TM) i5-1135G7 @ 2.40GHz.
        - Python Environment: Python 3.12 within a virtual environment (venv).

Prerequisites & Environment Setup:
1. Installing the C Compiler (GCC) - run the following in your terminal:
    sudo apt update
    sudo apt install build-essential
2. System Dependencies  run the following in your terminal: 
    sudo apt install python3-venv python3-pip
3. Python Virtual Environment - run the following in your terminal:
    python3 -m venv venv
    source venv/bin/activate
    pip install faiss-cpu numpy

Compilation and Running:
1. Compile the Spy Program using: gcc -O3 spy.c -o spy -lrt
    The spy program (spy.c) requires the -lrt flag to link the POSIX Real-time Library, which is necessary for high-resolution timing via clock_gettime.
2. Run the Attack:
    To perform the attack, you need to run both the victim and the spy simultaneously:
    Terminal 1(The Spy): ./spy
    Terminal 2(The Victim): python3 victim.py
    In the victim, insert queries (better on the same subject).
    This will triggers cache hits detectable by the spy.

Output:
    The spy program logs detected hits into access_log.csv with timestamps and measured latency.
