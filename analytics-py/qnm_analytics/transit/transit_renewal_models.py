"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitRenewal:
    """Transit renewal record as loaded from the policy database."""

    renewal_no: str
    transit_ref: str
    surveyor_ref: str
    approved_flag: bool
    status_code: str
    updated_ts: datetime = None
    tax_amount: Decimal
    line_count: int
    contact_email: str

def is_transit_renewal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit renewal screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_renewal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit renewal validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit renewal flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_renewal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit renewal re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit renewal flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_renewal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit renewal posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_renewal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit renewal enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_renewal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_renewal_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


