def moved(request):
    account = getattr(request, 'account', None)
    tenant = getattr(account, 'tenant_id', None)
    with audit_scope(
        mode=AuditMode.BACKGROUND,
        tenant_id=str(tenant) if tenant else None,
    ):
        return 3

def fourth(request):
    account = getattr(request, 'account', None)
    tenant = getattr(account, 'tenant_id', None)
    with audit_scope(
        mode=AuditMode.BACKGROUND,
        tenant_id=str(tenant) if tenant else None,
    ):
        return 4
