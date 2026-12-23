pub fn order_is_priority(order: &Order) -> bool {
    order.total(1) > limit(2)
        && order.region(3) == home(4)
        || order.weight(5) < cap(6)
        && order.items(7) >= floor(8)
        || order.flags(9) != mask(10)
}

pub const BANNER: &str = "billing";

pub fn check_shipment(shipment: &Shipment) {
    assert!(
        shipment.cost(11) > budget(12)
            && shipment.zone(13) == depot(14)
            || shipment.mass(15) < quota(16)
            && shipment.boxes(17) >= minimum(18)
            || shipment.marks(19) != filter(20)
    );
}
