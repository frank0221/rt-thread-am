#include <am.h>
#include <klib.h>
#include <rtthread.h>

rt_ubase_t FROM, TO;
bool isswitch;
static Context* ev_handler(Event e, Context *c) {
  switch (e.event) {
    case 1: /*printf("mcause:%d\n",c->mcause);*/ if(isswitch) { *(Context **)FROM = c; } c  = *(Context **)TO;break;
    default: printf("Unhandled event ID = %d\n", e.event); //assert(0);
  }
  //printf("mcause:%d\n",c->mcause);
  return c;
}

typedef struct{
  void *entry;
  void *para;
  void *exit;
}total_para;


void wraper(void * stack_para){
  void (* entry)(void *) = ((total_para *)stack_para)->entry;
  void * parameter = ((total_para *)stack_para)->para;
  void (* exit)(void) = ((total_para *)stack_para)->exit;

  entry(parameter);
  exit();

}

void __am_cte_init() {
  cte_init(ev_handler);
}

void rt_hw_context_switch_to(rt_ubase_t to) {
  TO = to;
  isswitch = 0;
  yield();
  //assert(0);
}

void rt_hw_context_switch(rt_ubase_t from, rt_ubase_t to) {
  TO = to;
  isswitch = 1;
  FROM = from;
  yield();
  //assert(0);
}

void rt_hw_context_switch_interrupt(void *context, rt_ubase_t from, rt_ubase_t to, struct rt_thread *to_thread) {
  assert(0);
}

rt_uint8_t *rt_hw_stack_init(void *tentry, void *parameter, rt_uint8_t *stack_addr, void *texit) {
  
  Area kstack = {.start = stack_addr - 4096* 8, .end = stack_addr};
  
  total_para * stack_para = (total_para *)stack_addr - 1;
  kstack.end = stack_para;
  stack_para->entry = tentry;
  stack_para->exit = texit;
  stack_para->para = parameter;
  Context * cp = kcontext(kstack, wraper, stack_para);
  //assert(0);
  return (rt_uint8_t *)cp;
}
