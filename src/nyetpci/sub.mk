SRCS:= pci.c bar.c find.c etc.c

EXTRAS:= @libnyetpci.a
.if ${NYETPCI_PIC} == 1
EXTRAS+= @libnyetpci.so
.endif

.include "${MBDIR}/gen.mk"
.include "${MBDIR}/extras.mk"

${OBJDIR}/libnyetpci.a: ${OBJS_ALL}
	${AR} rcs $@ $>
	${RANLIB} $@

.if ${NYETPCI_PIC} == 1
${OBJDIR}/libnyetpci.so: ${OBJS_ALL}
	${LD} ${LDFLAGS} -shared -o $@ $>
.endif
