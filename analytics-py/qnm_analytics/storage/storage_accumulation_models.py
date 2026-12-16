"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageAccumulation:
    """Storage accumulation record as loaded from the policy database."""

    accumulation_no: str
    storage_ref: str
    insured_name: str
    rate_pct: Decimal
    gross_weight_kg: Decimal
    gross_amount: Decimal
    net_amount: Decimal
    peril_code: str
    country_code: str

def is_storage_accumulation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage accumulation recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_accumulation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage accumulation reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_accumulation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage accumulation reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_accumulation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage accumulation archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_accumulation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage accumulation allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_accumulation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage accumulation approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage accumulation approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_accumulation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage accumulation loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_accumulation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage accumulation flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_accumulation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage accumulation reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_accumulation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage accumulation posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_accumulation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage accumulation re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_accumulation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage accumulation loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_accumulation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage accumulation posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


