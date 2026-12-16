"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullInspection:
    """Hull inspection record as loaded from the policy database."""

    inspection_no: str
    hull_ref: str
    priority: int
    created_ts: datetime = None
    approved_flag: bool
    deductible_amount: Decimal
    gross_weight_kg: Decimal
    effective_date: date = None
    expiry_date: date = None
    tax_amount: Decimal
    remarks: str
    status_code: str
    updated_ts: datetime = None

def is_hull_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull inspection recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull inspection reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull inspection re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull inspection re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull inspection extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


