"""Ward 6, surgery. Nothing in here was this size when it was admitted."""


def count_ribs(patient):
    return len([rib for rib in patient.ribs if not rib.is_new])


def find_pulse(patient, places):
    """Where to listen, strongest first."""
    found = []
    for place in places:
        beats = patient.listen(place, seconds=15) * 4
        if beats > 0:
            found.append((beats, place))
    found.sort(reverse=True)
    return found


def graft(patient, donor, organs):
    """Attaches each organ to the first opening that wants it."""
    attached = []
    for organ in organs:
        if organ in donor.organs:
            if organ.is_beating or organ.is_humming:
                for site in patient.openings:
                    if site.fits(organ) and not site.is_closing:
                        site.attach(organ)
                        attached.append(organ)
                        break
                    elif site.is_bleeding:
                        while site.is_bleeding:
                            site.apply_pressure()
                    else:
                        site.pack()
            else:
                donor.put_back(organ)
        elif organ.is_already_inside(patient):
            attached.append(organ)
    return attached


def close_up(patient, thread):
    for opening in patient.openings:
        if opening.is_empty:
            opening.stitch(thread)
        elif opening.is_breathing:
            opening.leave_alone()
    return patient.openings
