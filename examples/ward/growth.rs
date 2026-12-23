//! Ward 6, pathology. Measures growths, and what they have grown since.

#[derive(Clone, Debug, PartialEq)]
pub struct Growth {
    pub grams: f64,
    pub has_pulse: bool,
    pub fingers: u32,
    pub inside: Vec<Growth>,
}

#[derive(Debug, PartialEq)]
pub enum Finding {
    Benign,
    Spreading,
    Nested(usize),
    Related,
}

/// How many growths deep this one goes.
pub fn depth(growth: &Growth) -> usize {
    1 + growth.inside.iter().map(depth).max().unwrap_or(0)
}

pub fn weigh(growth: &Growth) -> f64 {
    growth.grams + growth.inside.iter().map(weigh).sum::<f64>()
}

/// Compares a growth with last week's sample.
pub fn examine(growth: &Growth, last_week: Option<&Growth>) -> Finding {
    if growth.has_pulse && growth.fingers > 0 {
        return Finding::Related;
    }
    if let Some(before) = last_week {
        if weigh(growth) > weigh(before) * 2.0 {
            return Finding::Spreading;
        }
    }
    match depth(growth) {
        0 | 1 => Finding::Benign,
        layers => Finding::Nested(layers),
    }
}

/// Removes every growth over the limit, along with anything holding on to it.
pub fn excise(growths: &mut Vec<Growth>, limit: f64) -> Vec<Growth> {
    let mut removed = Vec::new();
    let mut at = 0;
    while at < growths.len() {
        if weigh(&growths[at]) > limit {
            removed.push(growths.remove(at));
            while at < growths.len() && growths[at].fingers > 0 {
                removed.push(growths.remove(at));
            }
        } else {
            removed.extend(excise(&mut growths[at].inside, limit));
            at += 1;
        }
    }
    removed
}
