#include <pspdebug.h>
#include <pspkernel.h>

// Identidad del módulo
PSP_MODULE_INFO("PSP HTTPD", PSP_MODULE_USER, 0, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

// Salir con el botón HOMEq

static int exit_callback(int arg1, int arg2, void *common) {
  (void)arg1;
  (void)arg2;
  (void)common;
  sceKernelExitGame();
  return 0;
}

static int callback_thread(SceSize args, void *argp) {
  (void)args;
  (void)argp;
  int cbid = sceKernelCreateCallback("exit_cb", exit_callback, NULL);
  if (cbid < 0) {
    return cbid;
  }
  sceKernelRegisterExitCallback(cbid);
  sceKernelSleepThreadCB();
  return 0;
}

static void setup_callbacks(void) {
  int thid =
      sceKernelCreateThread("cb_thread", callback_thread, 0x11, 0xFA0, 0, NULL);

  if (thid >= 0) {
    sceKernelStartThread(thid, 0, NULL);
  }
}

// Programa principal

int main(void) {
  setup_callbacks();
  pspDebugScreenInit();
  pspDebugScreenPrintf("Hola desde PSP HTTPD\n");
  pspDebugScreenPrintf("Pulsa HOME para salir\n");

  sceKernelSleepThread();
  return 0;
}
