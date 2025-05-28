[!] special case:
- redirection before a name example:
-- "> ls"
-- will result in creating an empty file called "ls"


[-] Overall:
parsecmd: call 
	- parseline 
	- gettoken
	- getcmd
	- nulterminate
