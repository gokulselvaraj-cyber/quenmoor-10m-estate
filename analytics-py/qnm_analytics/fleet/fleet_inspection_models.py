"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetInspection:
    """Fleet inspection record as loaded from the policy database."""

    inspection_no: str
    fleet_ref: str
    container_count: int
    rate_pct: Decimal
    voyage_ref: str
    net_amount: Decimal
    port_of_loading: str
    contact_email: str
    sum_insured: Decimal
    gross_weight_kg: Decimal
    gross_amount: Decimal
    peril_code: str
    status_code: str
    reserve_amount: Decimal

def is_fleet_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet inspection validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet inspection reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet inspection recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet inspection flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet inspection screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_inspection_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet inspection allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


