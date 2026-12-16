"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullSettlement:
    """Hull settlement record as loaded from the policy database."""

    settlement_no: str
    hull_ref: str
    vessel_name: str
    rate_pct: Decimal
    effective_date: date = None
    created_ts: datetime = None
    created_by: str
    treaty_ref: str
    deductible_amount: Decimal
    quantity: int
    updated_ts: datetime = None
    cargo_class: str
    lien_flag: bool

def is_hull_settlement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull settlement flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_settlement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull settlement loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_settlement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull settlement recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_settlement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull settlement enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_settlement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull settlement loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_settlement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull settlement approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


