def load_invoices(ctx):
    org_account = getattr(ctx.session, "account", None)
    tenant_id = getattr(org_account, "tenant_id", None)
    with billing_call_context(
        source=BillingCallSource.BACKGROUND,
        tenant_id=str(tenant_id) if tenant_id else None,
    ):
        return fetch_invoices(tenant_id)
