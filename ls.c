#include<stdio.h>
#include<unistd.h>
#include<dirent.h>
#include<pwd.h>
#include<grp.h>
#include<time.h>
#include<sys/stat.h>

#ifdef _WIN32
 #define _POSIX_C_SOURCE 150
#else
 #define _POSIX_C_SOURCE 200809L
#endif

char show_all=0;
char long_format=0;

void mode_string(mode_t mode,char* str);
void print_long(const char* dir,const char* name);

int main(int arg_c,char* arg_v[])
{
 int i=1;
 int path_index=-1;

 while(i < arg_c)
 {
  if(arg_v[i][0] == '-' && arg_v[i][1] != '\0')
  {
   int j=1;

   while(arg_v[i][j] != '\0')
   {
    if(arg_v[i][j] == 'a')
    {
     show_all=1;
    }
    else if(arg_v[i][j] == 'l')
    {
     long_format=1;
    }
    else
    {
     fprintf(stderr,"Usage: %s [-al] [path]\n",arg_v[0]);
     return 1; 
    }
    ++j;
   }
   ++i;
   continue;
  }
  path_index=i;
  break;
 }

 char* path=NULL;

 if(path_index != -1)
 {
  path=arg_v[path_index];
 }
 else
 {
  path=".";
 }

 DIR* dir=opendir(path);

 if(!dir)
 {
  perror("opendir");
  return 1;
 }

 struct dirent* entry;

 while((entry=readdir(dir)) != NULL)
 {
  if(!show_all && entry->d_name[0] == '.')
  {
   continue;
  }
  if(long_format)
  {
   print_long(path,entry->d_name);
  }
  else
  {
   printf("%s\n",entry->d_name);
  }
 }

 closedir(dir);

 return 0;
}

void mode_string(mode_t mode,char* str)
{
 if(S_ISDIR(mode))
 {
  str[0]='d';
 }
 else if(S_ISLNK(mode))
 {
  str[0]='l';
 }
 else if(S_ISCHR(mode))
 {
  str[0]='c';
 }
 else if(S_ISBLK(mode))
 {
  str[0]='b';
 }
 else if(S_ISFIFO(mode))
 {
  str[0]='p';
 }
 else if(S_ISSOCK(mode))
 {
  str[0]='s';
 }
 else
 {
  str[0]='-';
 }

 if(mode & S_IRUSR)
 {
  str[1]='r';
 }
 else
 {
  str[1]='-';
 }

 if(mode & S_IWUSR)
 {
  str[2]='w';
 }
 else
 {
  str[2]='-';
 }

 if(mode & S_IXUSR)
 {
  str[3]='x';
 }
 else
 {
  str[3]='-';
 }

 if(mode & S_IRGRP)
 {
  str[4]='r';
 }
 else
 {
  str[4]='-';
 }

 if(mode & S_IWGRP)
 {
  str[5]='w';
 }
 else
 {
  str[5]='-';
 }

 if(mode & S_IXGRP)
 {
  str[6]='x';
 }
 else
 {
  str[6]='-';
 }

 if(mode & S_IROTH)
 {
  str[7]='r';
 }
 else
 {
  str[7]='-';
 }

 if(mode & S_IWOTH)
 {
  str[8]='w';
 }
 else
 {
  str[8]='-';
 }

 if(mode & S_IXOTH)
 {
  str[9]='x';
 }
 else
 {
  str[9]='-';
 }

 str[10]='\0';
}

void print_long(const char* dir,const char* name)
{
 char full_path[4096];
 
 snprintf(full_path,sizeof(full_path),"%s/%s",dir,name);

 struct stat st;
 if(lstat(full_path,&st) < 0)
 {
  perror(name);
  return;
 }

 char modes[16];

 mode_string(st.st_mode,modes);

 struct passwd *pw=getpwuid(st.st_uid);
 struct group *gr=getgrgid(st.st_gid);

 char* user="?";
 char* group="?";

 if(pw)
 {
  user=pw->pw_name;
 }
 else
 {
  user="?";
 }

 if(gr)
 {
  group=gr->gr_name;
 }
 else
 {
  group="?";
 }

 char time_buffer[64];

 struct tm* time=localtime(&st.st_mtim.tv_sec);

 strftime(time_buffer,sizeof(time_buffer),"%e %b %H:%M",time);

 printf("%s %lu %s %s %ld %s %s\n",modes,(unsigned long)st.st_nlink,user,group,(long)st.st_size,time_buffer,name);
}
