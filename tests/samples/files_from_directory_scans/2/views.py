def existing_one(request):
    account = getattr(request, 'account', None)
    tenant = getattr(account, 'tenant_id', None)
    with audit_scope(
        # comment tweak only
        mode=AuditMode.BACKGROUND,
        tenant_id=str(tenant) if tenant else None,
    ):
        return run_job_one()


def existing_two(request):
    account = getattr(request, 'account', None)
    tenant = getattr(account, 'tenant_id', None)
    with audit_scope(
        # comment tweak only
        mode=AuditMode.BACKGROUND,
        tenant_id=str(tenant) if tenant else None,
    ):
        return run_job_two()


def unrelated(x):
    return x + 1

def view_a(request):
    user_profile = getattr(request.user, 'profile', None)
    client_id = getattr(user_profile, 'client_id', None)

    with propmix_call_context(
        source=PropMixCallSource.INTERACTIVE,
        client_id=str(client_id) if client_id else None,
    ):
        return 1
