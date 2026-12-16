"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandAdjuster:
    """Inland adjuster record as loaded from the policy database."""

    adjuster_no: str
    inland_ref: str
    tax_amount: Decimal
    treaty_ref: str
    insured_name: str
    created_ts: datetime = None
    line_count: int
    priority: int
    remarks: str
    expiry_date: date = None
    quantity: int
    cargo_class: str

def is_inland_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland adjuster validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland adjuster enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland adjuster enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland adjuster reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


