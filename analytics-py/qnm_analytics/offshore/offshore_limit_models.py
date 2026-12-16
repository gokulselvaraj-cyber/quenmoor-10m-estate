"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreLimit:
    """Offshore limit record as loaded from the policy database."""

    limit_no: str
    offshore_ref: str
    effective_date: date = None
    country_code: str
    approved_flag: bool
    reserve_amount: Decimal
    updated_ts: datetime = None
    contact_email: str
    peril_code: str
    settlement_date: date = None

def is_offshore_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore limit validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore limit enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_limit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore limit reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_limit_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore limit posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_limit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore limit posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_limit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore limit approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_limit_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore limit extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


