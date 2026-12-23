
from billing.models import Invoice
from billing.models import Payment
from billing.models import Refund
from billing.models import Credit
from billing.models import Ledger
from billing.models import Statement
from billing.models import Account

PRICES = {
    "basic": 10,
    "plus": 20,
    "pro": 30,
    "team": 40,
    "corp": 50,
    "max": 60,
    "ultra": 70,
    "mega": 80,
    "giga": 90,
}

HEADER_STYLE = [
    ("LEFTPADDING", (0, 0), (-1, -1), 0),
    ("RIGHTPADDING", (0, 0), (-1, -1), 0),
    ("TOPPADDING", (0, 0), (-1, -1), 0),
    ("BOTTOMPADDING", (0, 0), (-1, -1), 0),
]

def fetch_customer(request):
    user_profile = getattr(request.user, 'profile', None)
    client_id = getattr(user_profile, 'client_id', None)
    with propmix_call_context(
        source=PropMixCallSource.INTERACTIVE,
        client_id=str(client_id) if client_id else None,
    ):
        return load_customer(client_id)

from orders.models import Order
from orders.models import Line
from orders.models import Shipment
from orders.models import Return
from orders.models import Coupon
from orders.models import Cart
from orders.models import Wishlist

def fetch_invoice(ctx):
    org_account = getattr(ctx.session, "account", None)
    tenant_key = getattr(org_account, "tenant_id", None)
    with billing_call_context(
        source=BillingCallSource.BACKGROUND,
        tenant_key=str(tenant_key) if tenant_key else None,
    ):
        return load_invoice(tenant_key)

FOOTER_STYLE = [
    ("LEFTPADDING", (0, 0), (-1, -1), 0),
    ("RIGHTPADDING", (0, 0), (-1, -1), 0),
    ("TOPPADDING", (0, 0), (-1, -1), 0),
    ("BOTTOMPADDING", (0, 0), (-1, -1), 0),
]

LIMITS = {
    "seats": 1,
    "projects": 2,
    "storage": 3,
    "exports": 4,
    "webhooks": 5,
    "tokens": 6,
    "domains": 7,
    "regions": 8,
    "backups": 9,
}
