"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitExclusion:
    """Transit exclusion record as loaded from the policy database."""

    exclusion_no: str
    transit_ref: str
    status_code: str
    quantity: int
    deductible_amount: Decimal
    created_by: str
    contact_email: str
    settlement_date: date = None
    treaty_ref: str
    priority: int
    net_amount: Decimal
    peril_code: str

def is_transit_exclusion_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit exclusion allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit exclusion re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit exclusion flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_exclusion_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit exclusion screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit exclusion loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_exclusion_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit exclusion flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit exclusion reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


