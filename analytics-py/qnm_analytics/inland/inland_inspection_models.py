"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandInspection:
    """Inland inspection record as loaded from the policy database."""

    inspection_no: str
    inland_ref: str
    country_code: str
    reserve_amount: Decimal
    sum_insured: Decimal
    net_amount: Decimal
    updated_ts: datetime = None
    line_count: int
    container_count: int
    created_ts: datetime = None
    status_code: str
    surveyor_ref: str

def is_inland_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland inspection validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland inspection validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland inspection allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland inspection posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland inspection loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland inspection re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland inspection allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


