
def fetch_customer(request):
    user_profile = getattr(request.user, 'profile', None)
    client_id = getattr(user_profile, 'client_id', None)
    timeout_ms = 500
    with propmix_call_context(
        source=PropMixCallSource.INTERACTIVE,
        client_id=str(client_id) if client_id else None,
        timeout=timeout_ms,
    ):
        return load_customer(client_id)

def fetch_invoice(ctx):
    org_account = getattr(ctx.session, "account", None)
    tenant_key = getattr(org_account, "tenant_id", None)
    deadline_ms = 1200
    with billing_call_context(
        source=BillingCallSource.BACKGROUND,
        tenant_key=str(tenant_key) if tenant_key else None,
        deadline=deadline_ms,
    ):
        return load_invoice(tenant_key)
