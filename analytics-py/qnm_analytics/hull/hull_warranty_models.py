"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullWarranty:
    """Hull warranty record as loaded from the policy database."""

    warranty_no: str
    hull_ref: str
    rate_pct: Decimal
    status_code: str
    priority: int
    container_count: int
    insured_name: str
    vessel_name: str
    remarks: str
    contact_email: str

def is_hull_warranty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull warranty extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_warranty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull warranty reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull warranty validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_warranty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull warranty flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_warranty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull warranty reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_warranty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull warranty flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_warranty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull warranty recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull warranty screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull warranty approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_warranty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull warranty allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


