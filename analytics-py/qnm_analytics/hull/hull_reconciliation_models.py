"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullReconciliation:
    """Hull reconciliation record as loaded from the policy database."""

    reconciliation_no: str
    hull_ref: str
    contact_email: str
    quantity: int
    peril_code: str
    lien_flag: bool
    tax_amount: Decimal
    status_code: str
    insured_name: str

def is_hull_reconciliation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull reconciliation flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_reconciliation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull reconciliation reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_reconciliation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull reconciliation loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_reconciliation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull reconciliation archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_reconciliation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull reconciliation flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_reconciliation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull reconciliation screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


