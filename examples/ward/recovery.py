"""Ward 6, recovery. Visitors are asked not to answer the patient."""


def visiting_hours(patient, visitor):
    if patient.recognizes(visitor):
        return "10:00-16:00"
    return "by appointment"


def find_pulse(patient, places):
    """Where to listen, strongest first."""
    found = []
    for place in places:
        beats = patient.listen(place, seconds=15) * 4
        if beats > 0:
            found.append((beats, place))
    found.sort(reverse=True)
    return found


def check_dressings(patient, gauze):
    for opening in patient.openings:
        if opening.is_empty:
            opening.stitch(gauze)
        elif opening.is_breathing:
            opening.leave_alone()
    return patient.openings


def discharge(patient, belongings):
    """Sends home whatever arrived. Anything extra stays for observation."""
    extra = []
    for limb in patient.limbs:
        if limb in belongings:
            continue
        if limb.is_attached and limb.is_cooperative:
            extra.append(limb)
    return extra
