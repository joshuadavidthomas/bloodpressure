def load_workspace(request):
    user_profile = getattr(request.user, 'profile', None)
    client_id = getattr(user_profile, 'client_id', None)

    with propmix_call_context(
        source=PropMixCallSource.INTERACTIVE,
        client_id=str(client_id) if client_id else None,
    ):
        return fetch_workspace_rows(request)

def save_workspace(request, payload):
    if payload:
        # Comment inside duplicated block should be ignored.
user_profile = getattr(request.user, 'profile', None)
        client_id = getattr(user_profile, 'client_id', None)
with propmix_call_context(
source=PropMixCallSource.INTERACTIVE, client_id=str(client_id) if client_id else None,
):
persist_workspace(payload)
