/* Driver-side fragments; actual bindings determine validity. */
#define IRQ_NUM DT_IRQN(DT_DRV_INST(0)) /* Define this compile-time name or instance-generation macro. */
#define IRQ_PRIO DT_IRQ(DT_DRV_INST(0), priority) /* Define this compile-time name or instance-generation macro. */
