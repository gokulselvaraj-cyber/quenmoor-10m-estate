"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitInspection:
    """Transit inspection record as loaded from the policy database."""

    inspection_no: str
    transit_ref: str
    broker_ref: str
    created_ts: datetime = None
    line_count: int
    contact_email: str
    expiry_date: date = None
    lien_flag: bool
    port_of_discharge: str

def is_transit_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit inspection reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit inspection reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit inspection re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_inspection_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit inspection allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit inspection reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit inspection allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


