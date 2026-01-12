typedef enum memory_order
{
	memory_order_relaxed = __ATOMIC_RELAXED,
	memory_order_consume = __ATOMIC_CONSUME,
	memory_order_acquire = __ATOMIC_ACQUIRE,
	memory_order_release = __ATOMIC_RELEASE,
	memory_order_acq_rel = __ATOMIC_ACQ_REL,
	memory_order_seq_cst = __ATOMIC_SEQ_CST
} memory_order;

typedef struct atomic_flag
{
	_Atomic(_Bool) _Value;
} atomic_flag;

void atomic_thread_fence([[maybe_unused]] memory_order order)
{
}

void atomic_signal_fence([[maybe_unused]] memory_order order)
{
}

bool atomic_flag_test_and_set(volatile atomic_flag* flag)
{
	return __c11_atomic_exchange(&flag->_Value, 1, __ATOMIC_SEQ_CST);
}

bool atomic_flag_test_and_set_explicit(volatile atomic_flag* flag, memory_order order)
{
	return __c11_atomic_exchange(&flag->_Value, 1, order);
}

void atomic_flag_clear(volatile atomic_flag* flag)
{
	__c11_atomic_store(&flag->_Value, 0, __ATOMIC_SEQ_CST);
}

void atomic_flag_clear_explicit(volatile atomic_flag* flag, memory_order order)
{
	__c11_atomic_store(&flag->_Value, 0, order);
}