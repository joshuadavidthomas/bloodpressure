CONFIG_A = build_registry(
    source=PropMixCallSource.INTERACTIVE,
    timeout=30,
    retries=3,
    backoff=1.5,
    strict=True,
)

CONFIG_B = build_registry(
    source=PropMixCallSource.INTERACTIVE,
    timeout=30,
    retries=3,
    backoff=1.5,
    strict=True,
)
