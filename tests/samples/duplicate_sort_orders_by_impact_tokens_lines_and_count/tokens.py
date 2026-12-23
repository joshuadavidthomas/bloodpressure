def tok_fn_0():
tok_a = call_alpha(p1, p2, p3, p4, p5, p6, p7, p8)
    tok_b = call_beta(tok_a, q1, q2, q3, q4, q5, q6, q7)
    tok_c = call_gamma(tok_a, tok_b, r1, r2, r3, r4, r5)
    tok_d = call_delta(tok_b, tok_c, s1, s2, s3, s4)
    return combine_tokens_winner(tok_a, tok_b, tok_c, tok_d)

def tok_fn_1():
tok_a = call_alpha(p1, p2, p3, p4, p5, p6, p7, p8)
    tok_b = call_beta(tok_a, q1, q2, q3, q4, q5, q6, q7)
    tok_c = call_gamma(tok_a, tok_b, r1, r2, r3, r4, r5)
    tok_d = call_delta(tok_b, tok_c, s1, s2, s3, s4)
    return combine_tokens_winner(tok_a, tok_b, tok_c, tok_d)

