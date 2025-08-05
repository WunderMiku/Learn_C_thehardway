	.file	"ex18.cpp"
# GNU C++17 (Ubuntu 13.3.0-6ubuntu2~24.04) version 13.3.0 (x86_64-linux-gnu)
#	compiled by GNU C version 13.3.0, GMP version 6.3.0, MPFR version 4.2.1, MPC version 1.3.1, isl version isl-0.26-GMP

# GGC heuristics: --param ggc-min-expand=100 --param ggc-min-heapsize=131072
# options passed: -mtune=generic -march=x86-64 -fasynchronous-unwind-tables -fstack-protector-strong -fstack-clash-protection -fcf-protection
	.text
	.section	.rodata
.LC0:
	.string	"ERROR: %s\n"
	.text
	.globl	_Z3diePKc
	.type	_Z3diePKc, @function
_Z3diePKc:
.LFB17:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	subq	$16, %rsp	#,
	movq	%rdi, -8(%rbp)	# message, message
# ex18.cpp:9:     if(errno) {
	call	__errno_location@PLT	#
# ex18.cpp:9:     if(errno) {
	movl	(%rax), %eax	# *_1, _2
# ex18.cpp:9:     if(errno) {
	testl	%eax, %eax	# _2
	je	.L2	#,
# ex18.cpp:10:         perror(message);
	movq	-8(%rbp), %rax	# message, tmp84
	movq	%rax, %rdi	# tmp84,
	call	perror@PLT	#
	jmp	.L3	#
.L2:
# ex18.cpp:12:         printf("ERROR: %s\n", message);
	movq	-8(%rbp), %rax	# message, tmp85
	movq	%rax, %rsi	# tmp85,
	leaq	.LC0(%rip), %rax	#, tmp86
	movq	%rax, %rdi	# tmp86,
	movl	$0, %eax	#,
	call	printf@PLT	#
.L3:
# ex18.cpp:15:     exit(1);
	movl	$1, %edi	#,
	call	exit@PLT	#
	.cfi_endproc
.LFE17:
	.size	_Z3diePKc, .-_Z3diePKc
	.section	.rodata
.LC1:
	.string	"Memory error."
	.text
	.globl	_Z11bubble_sortPiiPFiiiE
	.type	_Z11bubble_sortPiiPFiiiE, @function
_Z11bubble_sortPiiPFiiiE:
.LFB18:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	subq	$64, %rsp	#,
	movq	%rdi, -40(%rbp)	# numbers, numbers
	movl	%esi, -44(%rbp)	# count, count
	movq	%rdx, -56(%rbp)	# cmp, cmp
# ex18.cpp:28:     int temp = 0;
	movl	$0, -12(%rbp)	#, temp
# ex18.cpp:29:     int i = 0;
	movl	$0, -20(%rbp)	#, i
# ex18.cpp:30:     int j = 0;
	movl	$0, -16(%rbp)	#, j
# ex18.cpp:31:     int *target = (int *)malloc(count * sizeof(int));
	movl	-44(%rbp), %eax	# count, tmp116
	cltq
# ex18.cpp:31:     int *target = (int *)malloc(count * sizeof(int));
	salq	$2, %rax	#, _2
	movq	%rax, %rdi	# _2,
	call	malloc@PLT	#
	movq	%rax, -8(%rbp)	# tmp117, target
# ex18.cpp:33:     if(!target) die("Memory error.");
	cmpq	$0, -8(%rbp)	#, target
	jne	.L5	#,
# ex18.cpp:33:     if(!target) die("Memory error.");
	leaq	.LC1(%rip), %rax	#, tmp118
	movq	%rax, %rdi	# tmp118,
	call	_Z3diePKc	#
.L5:
# ex18.cpp:35:     memcpy(target, numbers, count * sizeof(int));
	movl	-44(%rbp), %eax	# count, tmp119
	cltq
# ex18.cpp:35:     memcpy(target, numbers, count * sizeof(int));
	leaq	0(,%rax,4), %rdx	#, _4
	movq	-40(%rbp), %rcx	# numbers, tmp120
	movq	-8(%rbp), %rax	# target, tmp121
	movq	%rcx, %rsi	# tmp120,
	movq	%rax, %rdi	# tmp121,
	call	memcpy@PLT	#
# ex18.cpp:37:     for(i = 0; i < count; i++) {
	movl	$0, -20(%rbp)	#, i
# ex18.cpp:37:     for(i = 0; i < count; i++) {
	jmp	.L6	#
.L10:
# ex18.cpp:38:         for(j = 0; j < count - 1; j++) {
	movl	$0, -16(%rbp)	#, j
# ex18.cpp:38:         for(j = 0; j < count - 1; j++) {
	jmp	.L7	#
.L9:
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	movq	-56(%rbp), %rcx	# cmp, cmp.1_5
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	movl	-16(%rbp), %eax	# j, tmp122
	cltq
	addq	$1, %rax	#, _7
	leaq	0(,%rax,4), %rdx	#, _8
	movq	-8(%rbp), %rax	# target, tmp123
	addq	%rdx, %rax	# _8, _9
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	movl	(%rax), %edx	# *_9, _10
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	movl	-16(%rbp), %eax	# j, tmp124
	cltq
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	leaq	0(,%rax,4), %rsi	#, _12
	movq	-8(%rbp), %rax	# target, tmp125
	addq	%rsi, %rax	# _12, _13
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	movl	(%rax), %eax	# *_13, _14
	movl	%edx, %esi	# _10,
	movl	%eax, %edi	# _14,
	call	*%rcx	# cmp.1_5
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	testl	%eax, %eax	# _15
	setg	%al	#, retval.0_55
# ex18.cpp:39:             if(cmp(target[j], target[j+1]) > 0) {
	testb	%al, %al	# retval.0_55
	je	.L8	#,
# ex18.cpp:40:                 temp = target[j+1];
	movl	-16(%rbp), %eax	# j, tmp126
	cltq
	addq	$1, %rax	#, _17
	leaq	0(,%rax,4), %rdx	#, _18
	movq	-8(%rbp), %rax	# target, tmp127
	addq	%rdx, %rax	# _18, _19
# ex18.cpp:40:                 temp = target[j+1];
	movl	(%rax), %eax	# *_19, tmp128
	movl	%eax, -12(%rbp)	# tmp128, temp
# ex18.cpp:41:                 target[j+1] = target[j];
	movl	-16(%rbp), %eax	# j, tmp129
	cltq
# ex18.cpp:41:                 target[j+1] = target[j];
	leaq	0(,%rax,4), %rdx	#, _21
	movq	-8(%rbp), %rax	# target, tmp130
	addq	%rdx, %rax	# _21, _22
# ex18.cpp:41:                 target[j+1] = target[j];
	movl	-16(%rbp), %edx	# j, tmp131
	movslq	%edx, %rdx	# tmp131, _23
	addq	$1, %rdx	#, _24
	leaq	0(,%rdx,4), %rcx	#, _25
	movq	-8(%rbp), %rdx	# target, tmp132
	addq	%rcx, %rdx	# _25, _26
# ex18.cpp:41:                 target[j+1] = target[j];
	movl	(%rax), %eax	# *_22, _27
# ex18.cpp:41:                 target[j+1] = target[j];
	movl	%eax, (%rdx)	# _27, *_26
# ex18.cpp:42:                 target[j] = temp;
	movl	-16(%rbp), %eax	# j, tmp133
	cltq
# ex18.cpp:42:                 target[j] = temp;
	leaq	0(,%rax,4), %rdx	#, _29
	movq	-8(%rbp), %rax	# target, tmp134
	addq	%rax, %rdx	# tmp134, _30
# ex18.cpp:42:                 target[j] = temp;
	movl	-12(%rbp), %eax	# temp, tmp135
	movl	%eax, (%rdx)	# tmp135, *_30
.L8:
# ex18.cpp:38:         for(j = 0; j < count - 1; j++) {
	addl	$1, -16(%rbp)	#, j
.L7:
# ex18.cpp:38:         for(j = 0; j < count - 1; j++) {
	movl	-44(%rbp), %eax	# count, tmp136
	subl	$1, %eax	#, _31
# ex18.cpp:38:         for(j = 0; j < count - 1; j++) {
	cmpl	%eax, -16(%rbp)	# _31, j
	jl	.L9	#,
# ex18.cpp:37:     for(i = 0; i < count; i++) {
	addl	$1, -20(%rbp)	#, i
.L6:
# ex18.cpp:37:     for(i = 0; i < count; i++) {
	movl	-20(%rbp), %eax	# i, tmp137
	cmpl	-44(%rbp), %eax	# count, tmp137
	jl	.L10	#,
# ex18.cpp:47:     return target;
	movq	-8(%rbp), %rax	# target, _49
# ex18.cpp:48: }
	leave	
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE18:
	.size	_Z11bubble_sortPiiPFiiiE, .-_Z11bubble_sortPiiPFiiiE
	.globl	_Z12sorted_orderii
	.type	_Z12sorted_orderii, @function
_Z12sorted_orderii:
.LFB19:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	movl	%edi, -4(%rbp)	# a, a
	movl	%esi, -8(%rbp)	# b, b
# ex18.cpp:52:     return a - b;
	movl	-4(%rbp), %eax	# a, tmp84
	subl	-8(%rbp), %eax	# b, _3
# ex18.cpp:53: }
	popq	%rbp	#
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE19:
	.size	_Z12sorted_orderii, .-_Z12sorted_orderii
	.globl	_Z13reverse_orderii
	.type	_Z13reverse_orderii, @function
_Z13reverse_orderii:
.LFB20:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	movl	%edi, -4(%rbp)	# a, a
	movl	%esi, -8(%rbp)	# b, b
# ex18.cpp:57:     return b - a;
	movl	-8(%rbp), %eax	# b, tmp84
	subl	-4(%rbp), %eax	# a, _3
# ex18.cpp:58: }
	popq	%rbp	#
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE20:
	.size	_Z13reverse_orderii, .-_Z13reverse_orderii
	.globl	_Z13strange_orderii
	.type	_Z13strange_orderii, @function
_Z13strange_orderii:
.LFB21:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	movl	%edi, -4(%rbp)	# a, a
	movl	%esi, -8(%rbp)	# b, b
# ex18.cpp:62:     if(a == 0 || b == 0) {
	cmpl	$0, -4(%rbp)	#, a
	je	.L17	#,
# ex18.cpp:62:     if(a == 0 || b == 0) {
	cmpl	$0, -8(%rbp)	#, b
	jne	.L18	#,
.L17:
# ex18.cpp:63:         return 0;
	movl	$0, %eax	#, _1
	jmp	.L19	#
.L18:
# ex18.cpp:65:         return a % b;
	movl	-4(%rbp), %eax	# a, tmp84
	cltd
	idivl	-8(%rbp)	# b
	movl	%edx, %eax	# tmp85, _1
.L19:
# ex18.cpp:67: }
	popq	%rbp	#
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE21:
	.size	_Z13strange_orderii, .-_Z13strange_orderii
	.section	.rodata
.LC2:
	.string	"Failed to sort as requested."
.LC3:
	.string	"%d "
.LC4:
	.string	"%02x:"
	.text
	.globl	_Z12test_sortingPiiPFiiiE
	.type	_Z12test_sortingPiiPFiiiE, @function
_Z12test_sortingPiiPFiiiE:
.LFB22:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	subq	$64, %rsp	#,
	movq	%rdi, -40(%rbp)	# numbers, numbers
	movl	%esi, -44(%rbp)	# count, count
	movq	%rdx, -56(%rbp)	# cmp, cmp
# ex18.cpp:75:     int i = 0;
	movl	$0, -20(%rbp)	#, i
# ex18.cpp:76:     int *sorted = bubble_sort(numbers, count, cmp);
	movq	-56(%rbp), %rdx	# cmp, tmp91
	movl	-44(%rbp), %ecx	# count, tmp92
	movq	-40(%rbp), %rax	# numbers, tmp93
	movl	%ecx, %esi	# tmp92,
	movq	%rax, %rdi	# tmp93,
	call	_Z11bubble_sortPiiPFiiiE	#
# ex18.cpp:76:     int *sorted = bubble_sort(numbers, count, cmp);
	movq	%rax, -16(%rbp)	# _20, sorted
# ex18.cpp:78:     if(!sorted) die("Failed to sort as requested.");
	cmpq	$0, -16(%rbp)	#, sorted
	jne	.L21	#,
# ex18.cpp:78:     if(!sorted) die("Failed to sort as requested.");
	leaq	.LC2(%rip), %rax	#, tmp94
	movq	%rax, %rdi	# tmp94,
	call	_Z3diePKc	#
.L21:
# ex18.cpp:80:     for(i = 0; i < count; i++) {
	movl	$0, -20(%rbp)	#, i
# ex18.cpp:80:     for(i = 0; i < count; i++) {
	jmp	.L22	#
.L23:
# ex18.cpp:81:         printf("%d ", sorted[i]);
	movl	-20(%rbp), %eax	# i, tmp95
	cltq
# ex18.cpp:81:         printf("%d ", sorted[i]);
	leaq	0(,%rax,4), %rdx	#, _2
	movq	-16(%rbp), %rax	# sorted, tmp96
	addq	%rdx, %rax	# _2, _3
# ex18.cpp:81:         printf("%d ", sorted[i]);
	movl	(%rax), %eax	# *_3, _4
	movl	%eax, %esi	# _4,
	leaq	.LC3(%rip), %rax	#, tmp97
	movq	%rax, %rdi	# tmp97,
	movl	$0, %eax	#,
	call	printf@PLT	#
# ex18.cpp:80:     for(i = 0; i < count; i++) {
	addl	$1, -20(%rbp)	#, i
.L22:
# ex18.cpp:80:     for(i = 0; i < count; i++) {
	movl	-20(%rbp), %eax	# i, tmp98
	cmpl	-44(%rbp), %eax	# count, tmp98
	jl	.L23	#,
# ex18.cpp:83:     printf("\n");
	movl	$10, %edi	#,
	call	putchar@PLT	#
# ex18.cpp:85:     free(sorted);
	movq	-16(%rbp), %rax	# sorted, tmp99
	movq	%rax, %rdi	# tmp99,
	call	free@PLT	#
# ex18.cpp:87: 	unsigned char *data = (unsigned char *)cmp;
	movq	-56(%rbp), %rax	# cmp, tmp100
	movq	%rax, -8(%rbp)	# tmp100, data
# ex18.cpp:89: 	for(i = 0; i < 25; i++) {
	movl	$0, -20(%rbp)	#, i
# ex18.cpp:89: 	for(i = 0; i < 25; i++) {
	jmp	.L24	#
.L25:
# ex18.cpp:90: 		printf("%02x:", data[i]);
	movl	-20(%rbp), %eax	# i, tmp101
	movslq	%eax, %rdx	# tmp101, _5
# ex18.cpp:90: 		printf("%02x:", data[i]);
	movq	-8(%rbp), %rax	# data, tmp102
	addq	%rdx, %rax	# _5, _6
	movzbl	(%rax), %eax	# *_6, _7
# ex18.cpp:90: 		printf("%02x:", data[i]);
	movzbl	%al, %eax	# _7, _8
	movl	%eax, %esi	# _8,
	leaq	.LC4(%rip), %rax	#, tmp103
	movq	%rax, %rdi	# tmp103,
	movl	$0, %eax	#,
	call	printf@PLT	#
# ex18.cpp:89: 	for(i = 0; i < 25; i++) {
	addl	$1, -20(%rbp)	#, i
.L24:
# ex18.cpp:89: 	for(i = 0; i < 25; i++) {
	cmpl	$24, -20(%rbp)	#, i
	jle	.L25	#,
# ex18.cpp:93: 	printf("\n");
	movl	$10, %edi	#,
	call	putchar@PLT	#
# ex18.cpp:95: }
	nop	
	leave	
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE22:
	.size	_Z12test_sortingPiiPFiiiE, .-_Z12test_sortingPiiPFiiiE
	.section	.rodata
.LC5:
	.string	"USAGE: ex18 4 3 1 5 6"
	.text
	.globl	main
	.type	main, @function
main:
.LFB23:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
	pushq	%rbx	#
	subq	$56, %rsp	#,
	.cfi_offset 3, -24
	movl	%edi, -52(%rbp)	# argc, argc
	movq	%rsi, -64(%rbp)	# argv, argv
# ex18.cpp:100:     if(argc < 2) die("USAGE: ex18 4 3 1 5 6");
	cmpl	$1, -52(%rbp)	#, argc
	jg	.L27	#,
# ex18.cpp:100:     if(argc < 2) die("USAGE: ex18 4 3 1 5 6");
	leaq	.LC5(%rip), %rax	#, tmp94
	movq	%rax, %rdi	# tmp94,
	call	_Z3diePKc	#
.L27:
# ex18.cpp:102:     int count = argc - 1;
	movl	-52(%rbp), %eax	# argc, tmp98
	subl	$1, %eax	#, tmp97
	movl	%eax, -36(%rbp)	# tmp97, count
# ex18.cpp:103:     int i = 0;
	movl	$0, -40(%rbp)	#, i
# ex18.cpp:104:     char **inputs = argv + 1;
	movq	-64(%rbp), %rax	# argv, tmp102
	addq	$8, %rax	#, tmp101
	movq	%rax, -32(%rbp)	# tmp101, inputs
# ex18.cpp:106:     int *numbers = (int *)malloc(count * sizeof(int));
	movl	-36(%rbp), %eax	# count, tmp103
	cltq
# ex18.cpp:106:     int *numbers = (int *)malloc(count * sizeof(int));
	salq	$2, %rax	#, _2
	movq	%rax, %rdi	# _2,
	call	malloc@PLT	#
	movq	%rax, -24(%rbp)	# tmp104, numbers
# ex18.cpp:107:     if(!numbers) die("Memory error.");
	cmpq	$0, -24(%rbp)	#, numbers
	jne	.L28	#,
# ex18.cpp:107:     if(!numbers) die("Memory error.");
	leaq	.LC1(%rip), %rax	#, tmp105
	movq	%rax, %rdi	# tmp105,
	call	_Z3diePKc	#
.L28:
# ex18.cpp:109:     for(i = 0; i < count; i++) {
	movl	$0, -40(%rbp)	#, i
# ex18.cpp:109:     for(i = 0; i < count; i++) {
	jmp	.L29	#
.L30:
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	movl	-40(%rbp), %eax	# i, tmp106
	cltq
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	leaq	0(,%rax,8), %rdx	#, _4
	movq	-32(%rbp), %rax	# inputs, tmp107
	addq	%rdx, %rax	# _4, _5
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	movq	(%rax), %rax	# *_5, _6
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	movl	-40(%rbp), %edx	# i, tmp108
	movslq	%edx, %rdx	# tmp108, _7
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	leaq	0(,%rdx,4), %rcx	#, _8
	movq	-24(%rbp), %rdx	# numbers, tmp109
	leaq	(%rcx,%rdx), %rbx	#, _9
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	movq	%rax, %rdi	# _6,
	call	atoi@PLT	#
# ex18.cpp:110:         numbers[i] = atoi(inputs[i]);
	movl	%eax, (%rbx)	# _10, *_9
# ex18.cpp:109:     for(i = 0; i < count; i++) {
	addl	$1, -40(%rbp)	#, i
.L29:
# ex18.cpp:109:     for(i = 0; i < count; i++) {
	movl	-40(%rbp), %eax	# i, tmp110
	cmpl	-36(%rbp), %eax	# count, tmp110
	jl	.L30	#,
# ex18.cpp:113:     test_sorting(numbers, count, sorted_order);
	movl	-36(%rbp), %ecx	# count, tmp111
	movq	-24(%rbp), %rax	# numbers, tmp112
	leaq	_Z12sorted_orderii(%rip), %rdx	#, tmp113
	movl	%ecx, %esi	# tmp111,
	movq	%rax, %rdi	# tmp112,
	call	_Z12test_sortingPiiPFiiiE	#
# ex18.cpp:114:     test_sorting(numbers, count, reverse_order);
	movl	-36(%rbp), %ecx	# count, tmp114
	movq	-24(%rbp), %rax	# numbers, tmp115
	leaq	_Z13reverse_orderii(%rip), %rdx	#, tmp116
	movl	%ecx, %esi	# tmp114,
	movq	%rax, %rdi	# tmp115,
	call	_Z12test_sortingPiiPFiiiE	#
# ex18.cpp:115:     test_sorting(numbers, count, strange_order);
	movl	-36(%rbp), %ecx	# count, tmp117
	movq	-24(%rbp), %rax	# numbers, tmp118
	leaq	_Z13strange_orderii(%rip), %rdx	#, tmp119
	movl	%ecx, %esi	# tmp117,
	movq	%rax, %rdi	# tmp118,
	call	_Z12test_sortingPiiPFiiiE	#
# ex18.cpp:118:     free(numbers);
	movq	-24(%rbp), %rax	# numbers, tmp120
	movq	%rax, %rdi	# tmp120,
	call	free@PLT	#
# ex18.cpp:120:     return 0;
	movl	$0, %eax	#, _30
# ex18.cpp:121: }
	movq	-8(%rbp), %rbx	#,
	leave	
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE23:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
