"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageHold:
    """Storage hold record as loaded from the policy database."""

    hold_no: str
    storage_ref: str
    net_amount: Decimal
    contact_email: str
    treaty_ref: str
    approved_flag: bool
    deductible_amount: Decimal
    insured_name: str
    cancelled_flag: bool
    currency_code: str
    line_count: int

def is_storage_hold_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage hold flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_hold_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage hold loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_hold_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage hold reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_hold_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage hold reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_hold_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage hold loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_hold_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage hold screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_hold_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage hold enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_hold_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage hold archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_hold_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage hold screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_hold_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage hold validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


