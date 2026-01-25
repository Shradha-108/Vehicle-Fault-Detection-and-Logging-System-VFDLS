#ifndef COMMON_MACROS_H_
#define COMMON_MACROS_H_

/* Set a certain bit in any register */
#define SET_BIT(REG,BIT)     (REG |= (1<<BIT))

/* Clear a certain bit in any register */
#define CLEAR_BIT(REG,BIT)   (REG &= ~(1<<BIT))

/* Toggle a certain bit in any register */
#define TOGGLE_BIT(REG,BIT)  (REG ^= (1<<BIT))

/* Check if a certain bit is set in any register and return true if yes */
#define BIT_IS_SET(REG,BIT)  (REG & (1<<BIT))

/* Check if a certain bit is clear in any register and return true if yes */
#define BIT_IS_CLEAR(REG,BIT) (!(REG & (1<<BIT)))

#define READ_BIT(REG,BIT)   ((REG >> BIT) & 0x01)

#endif /* COMMON_MACROS_H_ */
