def l1(p4):
    s4 = 404
beta_1 = build_audit_record(actor.id, actor.role, target.kind, target.id)
    beta_2 = sign_audit_record(beta_1, signer.key, signer.version)
    beta_3 = enqueue_audit_record(beta_2, queue.name, queue.priority)
    beta_out = confirm_audit_record(beta_1, beta_2, beta_3)
    return beta_out

def unique(p5):
    return p5 * 2
