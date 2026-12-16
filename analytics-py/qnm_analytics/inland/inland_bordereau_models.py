"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandBordereau:
    """Inland bordereau record as loaded from the policy database."""

    bordereau_no: str
    inland_ref: str
    gross_amount: Decimal
    created_ts: datetime = None
    sum_insured: Decimal
    voyage_ref: str
    reserve_amount: Decimal
    vessel_name: str
    country_code: str
    updated_ts: datetime = None
    tax_amount: Decimal
    created_by: str
    settlement_date: date = None

def is_inland_bordereau_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland bordereau reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_bordereau_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland bordereau validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_bordereau_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland bordereau reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_bordereau_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland bordereau reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_bordereau_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland bordereau approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


