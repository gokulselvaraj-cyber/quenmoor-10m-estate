"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullRetrocession:
    """Hull retrocession record as loaded from the policy database."""

    retrocession_no: str
    hull_ref: str
    cargo_class: str
    expiry_date: date = None
    remarks: str
    net_amount: Decimal
    rate_pct: Decimal
    country_code: str
    gross_weight_kg: Decimal
    priority: int
    gross_amount: Decimal
    created_by: str

def is_hull_retrocession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull retrocession re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull retrocession allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull retrocession reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_retrocession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull retrocession reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull retrocession allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull retrocession allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull retrocession reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_retrocession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull retrocession extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull retrocession validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull retrocession re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull retrocession flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull retrocession extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


