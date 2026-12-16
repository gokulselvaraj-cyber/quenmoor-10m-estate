"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitAdjuster:
    """Transit adjuster record as loaded from the policy database."""

    adjuster_no: str
    transit_ref: str
    reserve_amount: Decimal
    surveyor_ref: str
    cargo_class: str
    updated_ts: datetime = None
    deductible_amount: Decimal
    lien_flag: bool
    gross_amount: Decimal
    expiry_date: date = None

def is_transit_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit adjuster reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit adjuster flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit adjuster extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit adjuster extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit adjuster loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit adjuster reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_adjuster_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit adjuster re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_adjuster_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit adjuster validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


