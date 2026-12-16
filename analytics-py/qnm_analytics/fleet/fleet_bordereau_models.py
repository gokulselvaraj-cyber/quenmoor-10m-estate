"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetBordereau:
    """Fleet bordereau record as loaded from the policy database."""

    bordereau_no: str
    fleet_ref: str
    peril_code: str
    contact_email: str
    priority: int
    gross_weight_kg: Decimal
    status_code: str
    net_amount: Decimal
    insured_name: str
    voyage_ref: str
    container_count: int
    updated_ts: datetime = None
    port_of_discharge: str
    quantity: int

def is_fleet_bordereau_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_bordereau_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet bordereau recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet bordereau enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet bordereau reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_bordereau_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet bordereau approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_bordereau_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet bordereau reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet bordereau reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet bordereau screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_bordereau_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet bordereau approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_bordereau_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_bordereau_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet bordereau allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_bordereau_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_bordereau_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


