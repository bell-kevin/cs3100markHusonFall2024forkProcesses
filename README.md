<a name="readme-top"></a>

# 

Below is a complete implementation of the project you described, including the necessary C programs and a Makefile. The implementation consists of three main C programs: one for managing the forks and exec calls, one for finding the minimum and maximum values in the binary file, and one for generating the binary file.

Instructions to Compile and Run

    Save each of the C programs in separate files (hw3.c, minmax.c, gendata.c).
    Save the Makefile in the same directory.
    Open a terminal and navigate to the directory containing the files.
    Run make to compile the programs.
    Generate a binary file using ./gendata data.bin 1000000 (or any number you want).
    Run the main program with ./hw3 4 data.bin to test with 4 forks or ./hw3 1 data.bin for 1 fork.

Notes

    Ensure that you have the necessary permissions to execute the programs.
    The minmax program reads the binary file and calculates the minimum and maximum values.
    The hw3 program manages the forking and execution of the minmax program.
    The gendata program generates a binary file with random integers.


--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
