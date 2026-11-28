#include "LaunchPath.h"
#include <assert.h>
#include <string.h>
int main(void) {
 char dir[128], name[32];
 assert(neoLaunchPath("sd:/roms/Neo Geo/A/Alpha Mission II.neo",dir,sizeof(dir),name,sizeof(name)));
 assert(!strcmp(dir,"sd:/roms/Neo Geo/A/")); assert(!strcmp(name,"Alpha Mission II.neo"));
 assert(neoLaunchPath("sd:/game.NEO",dir,sizeof(dir),name,sizeof(name))); assert(!strcmp(dir,"sd:/"));
 assert(neoLaunchPath("/game.neo",dir,sizeof(dir),name,sizeof(name))); assert(!strcmp(dir,"/"));
 assert(neoLaunchPath("game.neo",dir,sizeof(dir),name,sizeof(name))); assert(!strcmp(dir,"."));
 assert(!neoLaunchPath(0,dir,sizeof(dir),name,sizeof(name)));
 assert(!neoLaunchPath("sd:/folder/",dir,sizeof(dir),name,sizeof(name)));
 assert(!neoLaunchPath("game.zip",dir,sizeof(dir),name,sizeof(name)));
 assert(!neoLaunchPath(".neo",dir,sizeof(dir),name,sizeof(name)));
 assert(!neoLaunchPath("sd:/game.neo",dir,3,name,sizeof(name)));
 assert(!neoLaunchPath("game.neo",dir,sizeof(dir),name,8));
 return 0;
}
