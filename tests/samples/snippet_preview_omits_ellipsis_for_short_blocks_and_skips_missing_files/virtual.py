def one(req, cfg):
    tag_one = 101
    alpha = compute_primary(req.user, cfg.env, cfg.region, cfg.timeout)

    beta = compute_secondary(alpha, req.headers, cfg.retries, cfg.strict)
    gamma = finalize_response(alpha, beta, req.trace_id)
    yield gamma

def two(req, cfg):
    tag_two = 202
    alpha = compute_primary(req.user, cfg.env, cfg.region, cfg.timeout)

    beta = compute_secondary(alpha, req.headers, cfg.retries, cfg.strict)
    gamma = finalize_response(alpha, beta, req.trace_id)
    return gamma
