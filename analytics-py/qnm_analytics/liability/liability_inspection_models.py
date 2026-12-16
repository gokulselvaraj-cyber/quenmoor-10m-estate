"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityInspection:
    """Liability inspection record as loaded from the policy database."""

    inspection_no: str
    liability_ref: str
    net_amount: Decimal
    country_code: str
    currency_code: str
    updated_ts: datetime = None
    approved_flag: bool
    cargo_class: str
    surveyor_ref: str
    reserve_amount: Decimal

def is_liability_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability inspection recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability inspection reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability inspection extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability inspection screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability inspection loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability inspection recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_inspection_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability inspection archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability inspection enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability inspection loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability inspection approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_inspection_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_inspection_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


