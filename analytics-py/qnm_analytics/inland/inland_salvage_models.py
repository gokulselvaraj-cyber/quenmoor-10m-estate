"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandSalvage:
    """Inland salvage record as loaded from the policy database."""

    salvage_no: str
    inland_ref: str
    status_code: str
    gross_weight_kg: Decimal
    insured_name: str
    approved_flag: bool
    gross_amount: Decimal
    treaty_ref: str
    line_count: int
    settlement_date: date = None
    cancelled_flag: bool
    cargo_class: str
    tax_amount: Decimal

def is_inland_salvage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland salvage posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_salvage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland salvage allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_salvage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland salvage re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_salvage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland salvage reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_salvage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland salvage reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_salvage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland salvage archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


