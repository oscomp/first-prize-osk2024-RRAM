#include <NDL.h>
#include <SDL.h>

#define keyname(k) #k,

static const char *keyname[] = {
    "NONE",
    _KEYS(keyname)};

int SDL_PushEvent(SDL_Event *ev)
{
  printf("SDL_PushEvent not implemented\n");
  return 0;
}

int SDL_PollEvent(SDL_Event *ev)
{
  char buf[128];
  if (NDL_PollEvent(buf, 128) == 1)
  {
    //printf("SDL_PollEvent: %s", buf);
    if (strncmp(buf, "kd", 2) == 0)
    {
      ev->key.type = SDL_KEYDOWN;
    }
    else
    {
      ev->key.type = SDL_KEYUP;
    }

    for (unsigned i = 0; i < sizeof(keyname) / sizeof(keyname[0]); ++i)
    {
      if (strncmp(buf + 3, keyname[i], strlen(buf) - 4) == 0 && buf[3 + strlen(keyname[i])] == '\n')
      {
        //printf("keyname[%d]: %s\n", i, keyname[i]);
        ev->key.keysym.sym = i;
        break;
      }
    }
    return 1;
  }
  else
  {
    ev->key.type = SDL_USEREVENT; // avoid too many `Redirecting file open ...`
    ev->key.keysym.sym = 0;
  }
  return 0;
}

int SDL_WaitEvent(SDL_Event *event)
{
  while(SDL_PollEvent(event) == 0);
  return 1;
}

int SDL_PeepEvents(SDL_Event *ev, int numevents, int action, uint32_t mask)
{
  printf("SDL_PeepEvents not implemented\n");
  return 0;
}

static uint8_t key_state[sizeof(keyname)/sizeof(keyname[0])] = {0};//83 but not 256

uint8_t *SDL_GetKeyState(int *numkeys)
{
  SDL_Event ev;
  int ret = SDL_PollEvent(&ev);
  if (ret == 0)
  {
    memset(key_state, 0, sizeof(keyname)/sizeof(keyname[0]));
    return key_state;
  }
  if(ev.key.type == SDL_KEYDOWN)
    key_state[ev.key.keysym.sym] = 1;
  else if(ev.key.type == SDL_KEYUP)
    key_state[ev.key.keysym.sym] = 0;
  return key_state;
}
