"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitTreaty:
    """Transit treaty record as loaded from the policy database."""

    treaty_no: str
    transit_ref: str
    voyage_ref: str
    port_of_discharge: str
    country_code: str
    priority: int
    treaty_ref: str
    created_by: str
    container_count: int
    gross_weight_kg: Decimal
    gross_amount: Decimal

def is_transit_treaty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_treaty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_treaty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit treaty validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit treaty reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit treaty flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit treaty archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_treaty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit treaty archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit treaty extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_treaty_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_treaty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


