PDC project - Sensor Data Analyzer (Sequential, Parallel, MPI)
==============================================================

Files (in order)
  1. phase1_seq.cpp                Sequential analyzer
  2. phase2_threads.cpp            Parallel/Multithreaded analyzer (std::thread)
  3. phase3_mpi.cpp                Distributed analyzer (MPI)
  4. analyze.py                    Runs seq + parallel for several sizes, prints a table
  5. make_csv.py                   Writes performance_results.csv
  6. speedup_efficiency_graphs.py  Draws speedup/efficiency graphs (PNG)

Requirements
  - g++ with C++17 and pthread support (Linux / WSL / macOS with Homebrew g++)
  - Python 3 with pandas and matplotlib:  pip install pandas matplotlib
  - For the MPI part: an MPI implementation (OpenMPI or MPICH) providing mpic++ and mpirun

Step 1: Compile
  g++ -O3 -pthread -std=c++17 phase1_seq.cpp -o phase1_seq
  g++ -O3 -pthread -std=c++17 phase2_threads.cpp -o phase2_threads
  mpic++ -O3 -std=c++17 phase3_mpi.cpp -o phase3_mpi

Step 2: Run the sequential and threaded programs
  ./phase1_seq 1000000 70
  ./phase2_threads 1000000 70 4

Step 3: Run the MPI program
  mpirun -np 4 ./phase3_mpi

Step 4: Benchmark, CSV, and graph
  python3 analyze.py
  python3 make_csv.py
  python3 speedup_efficiency_graphs.py

  Output: performance_results.csv and speedup_efficiency_graphs.png

 (labex) Commands
  These paths only exist on the online compiler. On a personal laptop, skip this section.

  Create the project folder and copy the source files into it:
    mkdir -p /home/labex/project/pdc_threads
    cp /home/labex/project/phase1_seq.cpp /home/labex/project/phase2_threads.cpp /home/labex/project/analyze.py /home/labex/project/pdc_threads/

  Check the working directory and list the files:
    pwd
    ls -la

  Check the generated graph file and its size:
    ls -lh /home/labex/project/pdc_threads/speedup_efficiency_graphs.png /home/labex/project/speedup_efficiency_graphs.png

  Open the graph in VS Code:
    code /home/labex/project/pdc_threads/speedup_efficiency_graphs.png

Notes
  - Timings vary between machines and runs. Run the benchmark a few times and
    compare results on the same laptop, since absolute numbers will differ from
    the original lab machine.
  - The graph script uses relative paths, so run it from the same folder as the CSV.
  - The sequential and threaded programs generate their data with a fixed seed (42),
    so the sums and counts are reproducible.
