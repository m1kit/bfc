	.file	"brainfuck"
	.text
	.globl	main                            # -- Begin function main
	.p2align	4
	.type	main,@function
main:                                   # @main
	.cfi_startproc
# %bb.0:                                # %entry
	pushq	%rax
	.cfi_def_cfa_offset 16
	callq	bf_create_tape@PLT
	movq	data_ptr@GOTPCREL(%rip), %rcx
	movq	%rax, (%rcx)
	movl	$.Ltmp0, %edi
	callq	bf_body
	callq	bf_wait_for_threads@PLT
	xorl	%eax, %eax
	popq	%rcx
	.cfi_def_cfa_offset 8
	retq
.Lfunc_end0:
	.size	main, .Lfunc_end0-main
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function ptr_inc
	.type	ptr_inc,@function
ptr_inc:                                # @ptr_inc
	.cfi_startproc
# %bb.0:                                # %entry
	movq	data_ptr@GOTPCREL(%rip), %rax
	incq	(%rax)
	retq
.Lfunc_end1:
	.size	ptr_inc, .Lfunc_end1-ptr_inc
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function ptr_dec
	.type	ptr_dec,@function
ptr_dec:                                # @ptr_dec
	.cfi_startproc
# %bb.0:                                # %entry
	movq	data_ptr@GOTPCREL(%rip), %rax
	decq	(%rax)
	retq
.Lfunc_end2:
	.size	ptr_dec, .Lfunc_end2-ptr_dec
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function val_inc
	.type	val_inc,@function
val_inc:                                # @val_inc
	.cfi_startproc
# %bb.0:                                # %entry
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	incb	(%rax)
	retq
.Lfunc_end3:
	.size	val_inc, .Lfunc_end3-val_inc
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function val_dec
	.type	val_dec,@function
val_dec:                                # @val_dec
	.cfi_startproc
# %bb.0:                                # %entry
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	decb	(%rax)
	retq
.Lfunc_end4:
	.size	val_dec, .Lfunc_end4-val_dec
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function output
	.type	output,@function
output:                                 # @output
	.cfi_startproc
# %bb.0:                                # %entry
	pushq	%rax
	.cfi_def_cfa_offset 16
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	movzbl	(%rax), %edi
	callq	bf_putchar@PLT
	popq	%rax
	.cfi_def_cfa_offset 8
	retq
.Lfunc_end5:
	.size	output, .Lfunc_end5-output
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function input
	.type	input,@function
input:                                  # @input
	.cfi_startproc
# %bb.0:                                # %entry
	pushq	%rax
	.cfi_def_cfa_offset 16
	callq	bf_getc@PLT
	movq	data_ptr@GOTPCREL(%rip), %rcx
	movq	(%rcx), %rcx
	movb	%al, (%rcx)
	popq	%rax
	.cfi_def_cfa_offset 8
	retq
.Lfunc_end6:
	.size	input, .Lfunc_end6-input
	.cfi_endproc
                                        # -- End function
	.p2align	4                               # -- Begin function bf_body
	.type	bf_body,@function
bf_body:                                # @bf_body
	.cfi_startproc
# %bb.0:                                # %entry
	pushq	%rbx
	.cfi_def_cfa_offset 16
	.cfi_offset %rbx, -16
	jmpq	*%rdi
.Ltmp0:                                 # Block address taken
.LBB7_1:                                # %inst_0
	callq	val_inc
.LBB7_2:                                # %inst_1
	callq	val_inc
.LBB7_3:                                # %inst_2
	callq	val_inc
.LBB7_4:                                # %inst_3
	callq	val_inc
.LBB7_5:                                # %inst_4
	callq	val_inc
.LBB7_6:                                # %inst_5
	callq	val_inc
.LBB7_7:                                # %inst_6
	callq	val_inc
.LBB7_8:                                # %inst_7
	callq	val_inc
.LBB7_9:                                # %inst_8
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	cmpb	$0, (%rax)
	je	.LBB7_21
.LBB7_10:                               # %inst_9
	callq	ptr_inc
.LBB7_11:                               # %inst_10
	callq	val_inc
.LBB7_12:                               # %inst_11
	callq	val_inc
.LBB7_13:                               # %inst_12
	callq	val_inc
.LBB7_14:                               # %inst_13
	callq	val_inc
.LBB7_15:                               # %inst_14
	callq	val_inc
.LBB7_16:                               # %inst_15
	callq	val_inc
.LBB7_17:                               # %inst_16
	callq	val_inc
.LBB7_18:                               # %inst_17
	callq	val_inc
.LBB7_19:                               # %inst_18
	callq	ptr_dec
.LBB7_20:                               # %inst_19
	callq	val_dec
	jmp	.LBB7_9
.LBB7_21:                               # %inst_21
	callq	ptr_inc
.LBB7_22:                               # %inst_22
	callq	val_inc
.LBB7_23:                               # %inst_23
	callq	val_inc
.LBB7_24:                               # %inst_24
	callq	output
.LBB7_25:                               # %inst_25
	movq	data_ptr@GOTPCREL(%rip), %rdx
	movq	(%rdx), %rbx
	movl	$bf_body, %edi
	movl	$.Ltmp1, %esi
	callq	bf_fork@PLT
	movb	$0, (%rbx)
.Ltmp1:                                 # Block address taken
.LBB7_26:                               # %inst_26
	callq	val_inc
.LBB7_27:                               # %inst_27
	callq	val_inc
.LBB7_28:                               # %inst_28
	callq	val_inc
.LBB7_29:                               # %inst_29
	callq	val_inc
.LBB7_30:                               # %inst_30
	callq	val_inc
.LBB7_31:                               # %inst_31
	callq	val_inc
.LBB7_32:                               # %inst_32
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	cmpb	$0, (%rax)
	je	.LBB7_44
.LBB7_33:                               # %inst_33
	callq	ptr_inc
.LBB7_34:                               # %inst_34
	callq	val_inc
.LBB7_35:                               # %inst_35
	callq	val_inc
.LBB7_36:                               # %inst_36
	callq	val_inc
.LBB7_37:                               # %inst_37
	callq	val_inc
.LBB7_38:                               # %inst_38
	callq	val_inc
.LBB7_39:                               # %inst_39
	callq	val_inc
.LBB7_40:                               # %inst_40
	callq	val_inc
.LBB7_41:                               # %inst_41
	callq	val_inc
.LBB7_42:                               # %inst_42
	callq	ptr_dec
.LBB7_43:                               # %inst_43
	callq	val_dec
	jmp	.LBB7_32
.LBB7_44:                               # %inst_45
	callq	ptr_inc
.LBB7_45:                               # %inst_46
	callq	output
.LBB7_46:                               # %inst_47
	movq	data_ptr@GOTPCREL(%rip), %rdx
	movq	(%rdx), %rbx
	movl	$bf_body, %edi
	movl	$.Ltmp2, %esi
	callq	bf_fork@PLT
	movb	$0, (%rbx)
.Ltmp2:                                 # Block address taken
.LBB7_47:                               # %inst_48
	callq	val_inc
.LBB7_48:                               # %inst_49
	callq	val_inc
.LBB7_49:                               # %inst_50
	callq	val_inc
.LBB7_50:                               # %inst_51
	callq	val_inc
.LBB7_51:                               # %inst_52
	callq	val_inc
.LBB7_52:                               # %inst_53
	callq	val_inc
.LBB7_53:                               # %inst_54
	movq	data_ptr@GOTPCREL(%rip), %rax
	movq	(%rax), %rax
	cmpb	$0, (%rax)
	je	.LBB7_65
.LBB7_54:                               # %inst_55
	callq	ptr_inc
.LBB7_55:                               # %inst_56
	callq	val_inc
.LBB7_56:                               # %inst_57
	callq	val_inc
.LBB7_57:                               # %inst_58
	callq	val_inc
.LBB7_58:                               # %inst_59
	callq	val_inc
.LBB7_59:                               # %inst_60
	callq	val_inc
.LBB7_60:                               # %inst_61
	callq	val_inc
.LBB7_61:                               # %inst_62
	callq	val_inc
.LBB7_62:                               # %inst_63
	callq	val_inc
.LBB7_63:                               # %inst_64
	callq	ptr_dec
.LBB7_64:                               # %inst_65
	callq	val_dec
	jmp	.LBB7_53
.LBB7_65:                               # %inst_67
	callq	ptr_inc
.LBB7_66:                               # %inst_68
	callq	output
	popq	%rbx
	.cfi_def_cfa_offset 8
	retq
.Lfunc_end7:
	.size	bf_body, .Lfunc_end7-bf_body
	.cfi_endproc
                                        # -- End function
	.type	data_ptr,@object                # @data_ptr
	.bss
	.globl	data_ptr
	.p2align	3, 0x0
data_ptr:
	.quad	0
	.size	data_ptr, 8

	.section	".note.GNU-stack","",@progbits
