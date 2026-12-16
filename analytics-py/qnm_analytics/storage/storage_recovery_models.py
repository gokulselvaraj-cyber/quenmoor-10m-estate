"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageRecovery:
    """Storage recovery record as loaded from the policy database."""

    recovery_no: str
    storage_ref: str
    treaty_ref: str
    gross_amount: Decimal
    country_code: str
    port_of_discharge: str
    container_count: int
    approved_flag: bool
    effective_date: date = None
    reserve_amount: Decimal
    port_of_loading: str
    insured_name: str
    created_by: str

def is_storage_recovery_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage recovery reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_recovery_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_recovery_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_recovery_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage recovery reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_recovery_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_recovery_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_recovery_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


