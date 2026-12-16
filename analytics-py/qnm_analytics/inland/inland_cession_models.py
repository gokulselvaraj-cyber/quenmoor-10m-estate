"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandCession:
    """Inland cession record as loaded from the policy database."""

    cession_no: str
    inland_ref: str
    port_of_discharge: str
    status_code: str
    effective_date: date = None
    cancelled_flag: bool
    created_by: str
    treaty_ref: str
    rate_pct: Decimal
    insured_name: str
    updated_ts: datetime = None

def is_inland_cession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cession archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cession loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_cession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cession loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_cession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland cession validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland cession re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cession reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


