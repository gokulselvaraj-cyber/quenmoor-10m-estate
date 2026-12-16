"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoAdjuster:
    """Cargo adjuster record as loaded from the policy database."""

    adjuster_no: str
    cargo_ref: str
    quantity: int
    contact_email: str
    cancelled_flag: bool
    lien_flag: bool
    tax_amount: Decimal
    remarks: str
    created_ts: datetime = None

def is_cargo_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo adjuster extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo adjuster flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo adjuster enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo adjuster allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo adjuster archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo adjuster loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo adjuster flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo adjuster allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo adjuster extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo adjuster extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo adjuster posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo adjuster enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


