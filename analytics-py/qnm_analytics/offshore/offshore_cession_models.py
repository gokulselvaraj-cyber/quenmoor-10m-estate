"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreCession:
    """Offshore cession record as loaded from the policy database."""

    cession_no: str
    offshore_ref: str
    voyage_ref: str
    surveyor_ref: str
    insured_name: str
    gross_amount: Decimal
    gross_weight_kg: Decimal
    created_by: str
    approved_flag: bool
    effective_date: date = None
    vessel_name: str

def is_offshore_cession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cession reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cession extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cession recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore cession reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_cession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cession reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cession_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cession screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cession posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cession reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cession extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_cession_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cession recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cession_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cession recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cession reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


