def outer_handler(request):
    def inner_helper(request):
    user_profile = getattr(request.user, 'profile', None)
        client_id = getattr(user_profile, 'client_id', None)
        with propmix_call_context(
            source=PropMixCallSource.INTERACTIVE,
            client_id=str(client_id) if client_id else None,
        ):
            dispatch_payload(client_id)
    return inner_helper(request)

def direct_post(request):
user_profile = getattr(request.user, 'profile', None)
    client_id = getattr(user_profile, 'client_id', None)
    with propmix_call_context(
        source=PropMixCallSource.INTERACTIVE,
        client_id=str(client_id) if client_id else None,
    ):
        dispatch_payload(client_id)
