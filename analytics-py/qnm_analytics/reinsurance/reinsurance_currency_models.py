"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceCurrency:
    """Reinsurance currency record as loaded from the policy database."""

    currency_no: str
    reinsurance_ref: str
    treaty_ref: str
    updated_ts: datetime = None
    settlement_date: date = None
    priority: int
    insured_name: str
    voyage_ref: str
    gross_weight_kg: Decimal
    line_count: int
    currency_code: str

def is_reinsurance_currency_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance currency reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_currency_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance currency enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_currency_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance currency enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_currency_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance currency recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_currency_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance currency posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


