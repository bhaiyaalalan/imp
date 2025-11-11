#include<sys/types.h>
#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
int main(void)
{
pid_t pid;
if((pid=fork())<0)
	printf("\t fork error \n");
	else
	if(pid==0)
	printf("child process id is %d \n", getpid());
	else
	{
	sleep(10);
	printf("****parent\n");
	system("ps -axj |tail");
}
exit(0);
}//zombie

#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
int main()
{ int pid=fork();
if (pid>0) {
printf("parent process id %d \n" ,getpid());
printf("child process id %d \n", pid);
}
else if (pid==0)
{sleep(10);
printf(" child process id %d \n", getpid());
printf(" parents process id %d \n",getppid());
}
return 0;
}//orphan