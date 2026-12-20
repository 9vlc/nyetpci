SRCS:= pci.c bar.c find.c etc.c

EXTRAS:= @nyetpci.a
.if ${NYETPCI_PIC} == 1
EXTRAS+= @nyetpci.so
.endif

.include "${MBDIR}/gen.mk"
.include "${MBDIR}/extras.mk"

${OBJDIR}/nyetpci.a: ${OBJS_ALL}
	${AR} rcs $@ $>
	${RANLIB} $@

.if ${NYETPCI_PIC} == 1
${OBJDIR}/nyetpci.so: ${OBJS_ALL}
	${LD} ${LDFLAGS} -shared -o $@ $>
.endif
